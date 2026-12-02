package main

import (
	"encoding/json"
	"fmt"
)

// A trusted administrator supplies the workload configuration. Only the API
// resource kind, namespace/name and envelope are constructed here. Raw spec
// fields are retained, including explicit false/zero and omitted fields.
// Kubernetes performs strict schema validation and admission on CREATE.
type manualPodInput struct {
	Labels      map[string]string `json:"labels,omitempty"`
	Annotations map[string]string `json:"annotations,omitempty"`
	Spec        json.RawMessage   `json:"spec"`
}
type manualDeploymentInput struct {
	Replicas                *int32          `json:"replicas,omitempty"`
	MinReadySeconds         *int32          `json:"minReadySeconds,omitempty"`
	ProgressDeadlineSeconds *int32          `json:"progressDeadlineSeconds,omitempty"`
	RevisionHistoryLimit    *int32          `json:"revisionHistoryLimit,omitempty"`
	Selector                json.RawMessage `json:"selector"`
	Strategy                string          `json:"strategy,omitempty"`
	MaxSurge                json.RawMessage `json:"maxSurge,omitempty"`
	MaxUnavailable          json.RawMessage `json:"maxUnavailable,omitempty"`
}
type manualOwnerReference struct {
	APIVersion         string `json:"apiVersion"`
	Kind               string `json:"kind"`
	Name               string `json:"name"`
	UID                string `json:"uid"`
	Controller         *bool  `json:"controller,omitempty"`
	BlockOwnerDeletion *bool  `json:"blockOwnerDeletion,omitempty"`
}
type manualResourceInput struct {
	Fields          map[string]json.RawMessage `json:"fields,omitempty"`
	Finalizers      []string                   `json:"finalizers,omitempty"`
	Kind            string                     `json:"kind"`
	Name            string                     `json:"name"`
	Namespace       string                     `json:"namespace"`
	NamespaceUID    string                     `json:"namespaceUid"`
	Labels          map[string]string          `json:"labels,omitempty"`
	Annotations     map[string]string          `json:"annotations,omitempty"`
	OwnerReferences []manualOwnerReference     `json:"ownerReferences,omitempty"`
	Pod             manualPodInput             `json:"pod"`
	Deployment      *manualDeploymentInput     `json:"deployment,omitempty"`
}
type manualRequest struct {
	Resources []manualResourceInput `json:"resources"`
}

func manualJSONObject(raw json.RawMessage) bool {
	var object map[string]json.RawMessage
	return json.Unmarshal(raw, &object) == nil && object != nil
}

func buildManualManifest(in manualResourceInput) ([]byte, error) {
	def, ok := manualKinds[in.Kind]
	if !ok {
		return nil, fmt.Errorf("unsupported resource kind")
	}
	if in.Name == "" {
		return nil, fmt.Errorf("resource name required")
	}
	meta := map[string]any{"name": in.Name}
	if def.Global {
		if in.Namespace != "" || in.NamespaceUID != "" {
			return nil, fmt.Errorf("cluster-scoped resource must not specify namespace or UID")
		}
	} else {
		if in.Namespace == "" || in.NamespaceUID == "" {
			return nil, fmt.Errorf("name, namespace and namespace UID are required")
		}
		meta["namespace"] = in.Namespace
	}
	if in.Finalizers != nil {
		meta["finalizers"] = in.Finalizers
	}
	if in.Labels != nil {
		meta["labels"] = in.Labels
	}
	if in.Annotations != nil {
		meta["annotations"] = in.Annotations
	}
	if len(in.OwnerReferences) > 0 {
		meta["ownerReferences"] = in.OwnerReferences
	}
	obj := map[string]any{"apiVersion": def.apiVersion(), "kind": in.Kind, "metadata": meta}
	if in.Kind != "Pod" && in.Kind != "Deployment" {
		return buildManualExtended(in, def, obj)
	}
	if len(in.Fields) != 0 {
		return nil, fmt.Errorf("unexpected fields for legacy Pod/Deployment input")
	}
	if !manualJSONObject(in.Pod.Spec) {
		return nil, fmt.Errorf("pod.spec must be an object")
	}
	switch in.Kind {
	case "Pod":
		if in.Deployment != nil || len(in.Pod.Labels) > 0 || len(in.Pod.Annotations) > 0 {
			return nil, fmt.Errorf("standalone Pod must not include Deployment/template metadata")
		}
		obj["apiVersion"] = "v1"
		obj["spec"] = in.Pod.Spec
	case "Deployment":
		d := in.Deployment
		if d == nil || !manualJSONObject(d.Selector) {
			return nil, fmt.Errorf("Deployment requires a selector and Pod template")
		}
		templateMeta := map[string]any{}
		if in.Pod.Labels != nil {
			templateMeta["labels"] = in.Pod.Labels
		}
		if in.Pod.Annotations != nil {
			templateMeta["annotations"] = in.Pod.Annotations
		}
		spec := map[string]any{"selector": d.Selector, "template": map[string]any{"metadata": templateMeta, "spec": in.Pod.Spec}}
		if d.Replicas != nil {
			spec["replicas"] = *d.Replicas
		}
		if d.MinReadySeconds != nil {
			spec["minReadySeconds"] = *d.MinReadySeconds
		}
		if d.ProgressDeadlineSeconds != nil {
			spec["progressDeadlineSeconds"] = *d.ProgressDeadlineSeconds
		}
		if d.RevisionHistoryLimit != nil {
			spec["revisionHistoryLimit"] = *d.RevisionHistoryLimit
		}
		strategy := map[string]any{}
		if d.Strategy != "" {
			strategy["type"] = d.Strategy
		}
		rolling := map[string]any{}
		if len(d.MaxSurge) > 0 {
			rolling["maxSurge"] = d.MaxSurge
		}
		if len(d.MaxUnavailable) > 0 {
			rolling["maxUnavailable"] = d.MaxUnavailable
		}
		if len(rolling) > 0 {
			strategy["rollingUpdate"] = rolling
		}
		if len(strategy) > 0 {
			spec["strategy"] = strategy
		}
		obj["apiVersion"] = "apps/v1"
		obj["spec"] = spec
	default:
		return nil, fmt.Errorf("unsupported resource kind")
	}
	return json.Marshal(obj)
}
