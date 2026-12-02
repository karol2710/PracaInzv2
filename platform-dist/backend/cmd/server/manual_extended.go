package main

import (
	"encoding/json"
	"fmt"
)

// A fixed kind-to-resource mapping prevents a form from selecting an arbitrary
// endpoint. This is routing/structural validation, not Helm content filtering.
type manualKindInfo struct {
	Group, Version, Resource string
	Global, Template         bool
	Fields                   []string
}

var manualKinds = map[string]manualKindInfo{
	"Pod":                     {"", "v1", "pods", false, false, nil},
	"Deployment":              {"apps", "v1", "deployments", false, false, nil},
	"Job":                     {"batch", "v1", "jobs", false, true, []string{"spec"}},
	"CronJob":                 {"batch", "v1", "cronjobs", false, true, []string{"spec"}},
	"ReplicaSet":              {"apps", "v1", "replicasets", false, true, []string{"spec"}},
	"StatefulSet":             {"apps", "v1", "statefulsets", false, true, []string{"spec"}},
	"ConfigMap":               {"", "v1", "configmaps", false, false, []string{"data", "binaryData", "immutable"}},
	"Secret":                  {"", "v1", "secrets", false, false, []string{"type", "data", "stringData", "immutable"}},
	"Service":                 {"", "v1", "services", false, false, []string{"spec"}},
	"LimitRange":              {"", "v1", "limitranges", false, false, []string{"spec"}},
	"PersistentVolume":        {"", "v1", "persistentvolumes", true, false, []string{"spec"}},
	"PersistentVolumeClaim":   {"", "v1", "persistentvolumeclaims", false, false, []string{"spec"}},
	"RuntimeClass":            {"node.k8s.io", "v1", "runtimeclasses", true, false, []string{"handler", "overhead", "scheduling"}},
	"VolumeAttributesClass":   {"storage.k8s.io", "v1", "volumeattributesclasses", true, false, []string{"driverName", "parameters"}},
	"HTTPRoute":               {"gateway.networking.k8s.io", "v1", "httproutes", false, false, []string{"spec"}},
	"GRPCRoute":               {"gateway.networking.k8s.io", "v1", "grpcroutes", false, false, []string{"spec"}},
	"HorizontalPodAutoscaler": {"autoscaling", "v2", "horizontalpodautoscalers", false, false, []string{"spec"}},
	"VerticalPodAutoscaler":   {"autoscaling.k8s.io", "v1", "verticalpodautoscalers", false, false, []string{"spec"}},
}

func (k manualKindInfo) apiVersion() string {
	if k.Group == "" {
		return k.Version
	}
	return k.Group + "/" + k.Version
}

func manualRawObject(raw json.RawMessage, field string) (map[string]json.RawMessage, error) {
	var m map[string]json.RawMessage
	if err := json.Unmarshal(raw, &m); err != nil || m == nil {
		return nil, fmt.Errorf("%s must be an object", field)
	}
	return m, nil
}

func manualTemplate(in manualResourceInput) (json.RawMessage, error) {
	if !manualJSONObject(in.Pod.Spec) {
		return nil, fmt.Errorf("pod.spec must be an object")
	}
	meta := map[string]any{}
	if in.Pod.Labels != nil {
		meta["labels"] = in.Pod.Labels
	}
	if in.Pod.Annotations != nil {
		meta["annotations"] = in.Pod.Annotations
	}
	return json.Marshal(map[string]any{"metadata": meta, "spec": in.Pod.Spec})
}

func manualHasPod(in manualResourceInput) bool {
	return len(in.Pod.Spec) != 0 || in.Pod.Labels != nil || in.Pod.Annotations != nil
}

func buildManualExtended(in manualResourceInput, def manualKindInfo, obj map[string]any) ([]byte, error) {
	if in.Deployment != nil {
		return nil, fmt.Errorf("unexpected Deployment configuration")
	}
	if !def.Template && manualHasPod(in) {
		return nil, fmt.Errorf("unexpected Pod template for %s", in.Kind)
	}
	allowed := map[string]bool{}
	for _, f := range def.Fields {
		allowed[f] = true
	}
	for field, raw := range in.Fields {
		if !allowed[field] {
			return nil, fmt.Errorf("unexpected top-level field %s for %s", field, in.Kind)
		}
		if !json.Valid(raw) {
			return nil, fmt.Errorf("invalid JSON field %s", field)
		}
		obj[field] = raw
	}
	if allowed["spec"] {
		spec, err := manualRawObject(in.Fields["spec"], "fields.spec")
		if err != nil {
			return nil, err
		}
		if def.Template {
			template, err := manualTemplate(in)
			if err != nil {
				return nil, err
			}
			if in.Kind == "CronJob" {
				// The form describes the Job and Pod separately. Do not silently overwrite.
				jt := map[string]json.RawMessage{}
				if raw, ok := spec["jobTemplate"]; ok {
					jt, err = manualRawObject(raw, "jobTemplate")
					if err != nil {
						return nil, err
					}
				}
				js := map[string]json.RawMessage{}
				if raw, ok := jt["spec"]; ok {
					js, err = manualRawObject(raw, "jobTemplate.spec")
					if err != nil {
						return nil, err
					}
				}
				if _, ok := js["template"]; ok {
					return nil, fmt.Errorf("use the separate Pod template editor for CronJob")
				}
				js["template"] = template
				jt["spec"], err = json.Marshal(js)
				if err != nil {
					return nil, err
				}
				spec["jobTemplate"], err = json.Marshal(jt)
				if err != nil {
					return nil, err
				}
			} else {
				if _, ok := spec["template"]; ok {
					return nil, fmt.Errorf("use the separate Pod template editor for %s", in.Kind)
				}
				spec["template"] = template
			}
		}
		obj["spec"] = spec
	}
	return json.Marshal(obj)
}
