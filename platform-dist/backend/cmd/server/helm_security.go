package main

import (
	"fmt"
	corev1 "k8s.io/api/core/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime"
	"k8s.io/apimachinery/pkg/util/validation"
	"strings"
)

// ValidateHelmObjects validates the exact objects to be submitted, not the chart source.
// Admission policies and a restricted deployment identity remain mandatory.
func ValidateHelmObjects(objects []*unstructured.Unstructured, namespace string) error {
	if len(validation.IsDNS1123Label(namespace)) != 0 || len(objects) == 0 || len(objects) > 500 {
		return fmt.Errorf("invalid namespace or manifest count")
	}
	seen := map[string]bool{}
	for _, obj := range objects {
		if obj == nil {
			return fmt.Errorf("nil manifest")
		}
		if err := validateHelmObject(obj, namespace); err != nil {
			return fmt.Errorf("%s %q: %w", obj.GetKind(), obj.GetName(), err)
		}
		key := obj.GetAPIVersion() + "/" + obj.GetKind() + "/" + obj.GetName()
		if seen[key] {
			return fmt.Errorf("duplicate resource %s", key)
		}
		seen[key] = true
	}
	return nil
}

func validateHelmObject(o *unstructured.Unstructured, ns string) error {
	if o.GetNamespace() != ns || o.GetName() == "" || o.GetGenerateName() != "" {
		return fmt.Errorf("explicit client namespace and name required")
	}
	if len(o.GetOwnerReferences()) > 0 || len(o.GetFinalizers()) > 0 || o.GetUID() != "" || o.GetResourceVersion() != "" {
		return fmt.Errorf("server metadata forbidden")
	}
	if _, ok := o.Object["status"]; ok {
		return fmt.Errorf("status forbidden")
	}
	if strings.HasPrefix(o.GetName(), "platform-") || o.GetName() == "default" {
		return fmt.Errorf("reserved name")
	}
	for k := range o.GetAnnotations() {
		if strings.HasPrefix(k, "helm.sh/") || strings.HasPrefix(k, "kubernetes.io/") || strings.HasPrefix(k, "service.beta.kubernetes.io/") {
			return fmt.Errorf("forbidden annotation %s", k)
		}
	}
	switch o.GetAPIVersion() + "/" + o.GetKind() {
	case "v1/ConfigMap":
		return nil
	case "v1/Secret":
		t, _, err := unstructured.NestedString(o.Object, "type")
		if err != nil {
			return err
		}
		if t != "" && t != "Opaque" && t != "kubernetes.io/dockerconfigjson" {
			return fmt.Errorf("secret type forbidden")
		}
		return nil
	case "v1/Service":
		t, _, err := unstructured.NestedString(o.Object, "spec", "type")
		if err != nil {
			return err
		}
		if t != "" && t != "ClusterIP" {
			return fmt.Errorf("only ClusterIP allowed")
		}
		for _, k := range []string{"externalIPs", "externalName", "loadBalancerIP", "loadBalancerClass", "healthCheckNodePort"} {
			if _, ok, _ := unstructured.NestedFieldNoCopy(o.Object, "spec", k); ok {
				return fmt.Errorf("service field %s forbidden", k)
			}
		}
		sel, _, err := unstructured.NestedStringMap(o.Object, "spec", "selector")
		if err != nil || len(sel) == 0 {
			return fmt.Errorf("service selector required")
		}
		ports, _, err := unstructured.NestedSlice(o.Object, "spec", "ports")
		if err != nil {
			return err
		}
		for _, p := range ports {
			m, ok := p.(map[string]interface{})
			if !ok {
				return fmt.Errorf("invalid port")
			}
			if _, ok := m["nodePort"]; ok {
				return fmt.Errorf("nodePort forbidden")
			}
		}
		return nil
	case "v1/PersistentVolumeClaim":
		return validateHelmPVC(o.Object)
	case "apps/v1/Deployment", "apps/v1/StatefulSet", "batch/v1/Job":
		if o.GetKind() == "StatefulSet" {
			claims, _, err := unstructured.NestedSlice(o.Object, "spec", "volumeClaimTemplates")
			if err != nil {
				return err
			}
			for _, c := range claims {
				m, ok := c.(map[string]interface{})
				if !ok {
					return fmt.Errorf("invalid claim template")
				}
				if err := validateHelmPVC(m); err != nil {
					return err
				}
			}
		}
		return validateHelmPod(o.Object, "spec", "template")
	case "batch/v1/CronJob":
		return validateHelmPod(o.Object, "spec", "jobTemplate", "spec", "template")
	default:
		return fmt.Errorf("resource kind not allowed")
	}
}

func validateHelmPVC(o map[string]interface{}) error {
	sc, _, err := unstructured.NestedString(o, "spec", "storageClassName")
	if err != nil || sc != "platform-storageclass" {
		return fmt.Errorf("platform-storageclass required")
	}
	for _, k := range []string{"volumeName", "selector", "dataSource", "dataSourceRef", "volumeAttributesClassName"} {
		if _, ok, _ := unstructured.NestedFieldNoCopy(o, "spec", k); ok {
			return fmt.Errorf("PVC field %s forbidden", k)
		}
	}
	mode, _, err := unstructured.NestedString(o, "spec", "volumeMode")
	if err != nil || (mode != "" && mode != "Filesystem") {
		return fmt.Errorf("filesystem PVC required")
	}
	return nil
}

func validateHelmPod(o map[string]interface{}, path ...string) error {
	tpl, ok, err := unstructured.NestedMap(o, path...)
	if err != nil || !ok {
		return fmt.Errorf("missing pod template")
	}
	annotations, _, err := unstructured.NestedStringMap(tpl, "metadata", "annotations")
	if err != nil {
		return err
	}
	if len(annotations) > 0 {
		return fmt.Errorf("pod annotations not allowed")
	}
	p, ok, err := unstructured.NestedMap(tpl, "spec")
	if err != nil || !ok {
		return fmt.Errorf("missing pod spec")
	}
	for _, k := range []string{"hostNetwork", "hostPID", "hostIPC", "shareProcessNamespace"} {
		v, _, err := unstructured.NestedBool(p, k)
		if err != nil || v {
			return fmt.Errorf("%s forbidden", k)
		}
	}
	for _, k := range []string{"nodeName", "nodeSelector", "affinity", "tolerations", "runtimeClassName", "priorityClassName", "priority", "schedulerName", "hostAliases", "dnsConfig", "resourceClaims", "ephemeralContainers"} {
		if _, ok := p[k]; ok {
			return fmt.Errorf("pod field %s forbidden", k)
		}
	}
	sa, _, err := unstructured.NestedString(p, "serviceAccountName")
	if err != nil || (sa != "" && sa != "platform-workload" && sa != "default") {
		return fmt.Errorf("service account forbidden")
	}
	if _, ok := p["serviceAccount"]; ok {
		return fmt.Errorf("legacy serviceAccount forbidden")
	}
	auto, found, err := unstructured.NestedBool(p, "automountServiceAccountToken")
	if err != nil || !found || auto {
		return fmt.Errorf("automountServiceAccountToken must be false")
	}
	volumes, _, err := unstructured.NestedSlice(p, "volumes")
	if err != nil {
		return err
	}
	for _, v := range volumes {
		m, ok := v.(map[string]interface{})
		if !ok {
			return fmt.Errorf("invalid volume")
		}
		for k := range m {
			switch k {
			case "name", "emptyDir", "configMap", "secret", "persistentVolumeClaim", "downwardAPI":
			default:
				return fmt.Errorf("volume source %s forbidden", k)
			}
		}
	}
	if err := rejectPlatformPodReferences(p); err != nil {
		return err
	}
	for _, kind := range []string{"containers", "initContainers"} {
		cs, _, err := unstructured.NestedSlice(p, kind)
		if err != nil {
			return err
		}
		if kind == "containers" && len(cs) == 0 {
			return fmt.Errorf("containers required")
		}
		for _, c := range cs {
			m, ok := c.(map[string]interface{})
			if !ok {
				return fmt.Errorf("invalid container")
			}
			if err := validateHelmContainer(m); err != nil {
				return err
			}
		}
	}
	return nil
}

func validateHelmContainer(c map[string]interface{}) error {
	sc, ok, err := unstructured.NestedMap(c, "securityContext")
	if err != nil || !ok {
		return fmt.Errorf("container securityContext required")
	}
	for _, k := range []string{"privileged", "allowPrivilegeEscalation"} {
		v, found, err := unstructured.NestedBool(sc, k)
		if err != nil || v || (k == "allowPrivilegeEscalation" && !found) {
			return fmt.Errorf("%s must be false", k)
		}
	}
	nonroot, found, err := unstructured.NestedBool(sc, "runAsNonRoot")
	if err != nil || !found || !nonroot {
		return fmt.Errorf("container runAsNonRoot required")
	}
	uid, found, err := unstructured.NestedInt64(sc, "runAsUser")
	if err != nil || (found && uid <= 0) {
		return fmt.Errorf("root UID forbidden")
	}
	sec, _, err := unstructured.NestedString(sc, "seccompProfile", "type")
	if err != nil || sec != "RuntimeDefault" {
		return fmt.Errorf("RuntimeDefault seccomp required")
	}
	drop, _, err := unstructured.NestedStringSlice(sc, "capabilities", "drop")
	if err != nil {
		return err
	}
	all := false
	for _, v := range drop {
		if v == "ALL" {
			all = true
		}
	}
	if !all {
		return fmt.Errorf("drop ALL capabilities required")
	}
	add, _, err := unstructured.NestedStringSlice(sc, "capabilities", "add")
	if err != nil || len(add) > 0 {
		return fmt.Errorf("adding capabilities forbidden")
	}
	ports, _, err := unstructured.NestedSlice(c, "ports")
	if err != nil {
		return err
	}
	for _, v := range ports {
		m, ok := v.(map[string]interface{})
		if !ok {
			return fmt.Errorf("invalid container port")
		}
		if _, ok := m["hostPort"]; ok {
			return fmt.Errorf("hostPort forbidden")
		}
		if _, ok := m["hostIP"]; ok {
			return fmt.Errorf("hostIP forbidden")
		}
	}
	return nil
}

// TLS private keys and other platform-managed objects must not be mountable by a chart.
func rejectPlatformPodReferences(p map[string]interface{}) error {
	var spec corev1.PodSpec
	if err := runtime.DefaultUnstructuredConverter.FromUnstructured(p, &spec); err != nil {
		return fmt.Errorf("invalid pod spec")
	}
	reserved := func(name string) bool { return strings.HasPrefix(name, "platform-") }
	for _, v := range spec.Volumes {
		if (v.Secret != nil && reserved(v.Secret.SecretName)) || (v.ConfigMap != nil && reserved(v.ConfigMap.Name)) || (v.PersistentVolumeClaim != nil && reserved(v.PersistentVolumeClaim.ClaimName)) {
			return fmt.Errorf("platform-managed volume reference forbidden")
		}
	}
	for _, v := range spec.ImagePullSecrets {
		if reserved(v.Name) {
			return fmt.Errorf("platform-managed image pull secret forbidden")
		}
	}
	containers := append(append([]corev1.Container{}, spec.Containers...), spec.InitContainers...)
	for _, c := range containers {
		for _, e := range c.Env {
			if e.ValueFrom != nil && ((e.ValueFrom.SecretKeyRef != nil && reserved(e.ValueFrom.SecretKeyRef.Name)) || (e.ValueFrom.ConfigMapKeyRef != nil && reserved(e.ValueFrom.ConfigMapKeyRef.Name))) {
				return fmt.Errorf("platform-managed environment reference forbidden")
			}
		}
		for _, e := range c.EnvFrom {
			if (e.SecretRef != nil && reserved(e.SecretRef.Name)) || (e.ConfigMapRef != nil && reserved(e.ConfigMapRef.Name)) {
				return fmt.Errorf("platform-managed environment source forbidden")
			}
		}
	}
	return nil
}
