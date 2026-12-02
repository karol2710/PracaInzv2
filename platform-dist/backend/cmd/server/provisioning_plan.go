package main

import "fmt"

func backendRouteParams(base ClientTemplateParams, c HelmBackendCandidate) ClientTemplateParams {
	p := base
	p.Domain = c.Domain
	p.BackendService = c.ServiceName
	p.BackendPort = int(c.ServicePort)
	p.RouteName = "platform-route-" + c.ID
	// ID includes namespace, so listener names are unique across clients.
	p.ListenerName = "client-" + c.ID
	return p
}

// Validate the full plan before persistence. Kubernetes admission and runtime
// readiness are separate checks that can still fail after namespace creation.
func validateProvisionPlan(plan ProvisionPlan) error {
	p := plan.Params
	if err := p.Validate(); err != nil {
		return err
	}
	if err := p.validateCertificate(); err != nil {
		return err
	}
	if plan.Helm == nil && len(plan.Backends) > 0 {
		return fmt.Errorf("backends require a validated chart")
	}
	if len(plan.Backends) > maxSelectedBackends || len(p.CertificateDomains) != len(plan.Backends)+1 {
		return fmt.Errorf("invalid backend/certificate count")
	}
	for _, name := range []string{"client-namespace.yaml", "client-limits-quota.yaml", "client-networkpolicy.yaml", "client-rbac.yaml", "client-backup-schedule.yaml", "client-certificate-local.yaml"} {
		if _, err := RenderClientTemplate(name, p); err != nil {
			return err
		}
	}
	if plan.Helm != nil {
		if err := ValidateHelmObjects(plan.Helm.Objects, p.Namespace); err != nil {
			return err
		}
	}
	if len(plan.Backends) > 0 {
		if _, err := RenderClientTemplate("client-referencegrant.yaml", p); err != nil {
			return err
		}
	}
	seen := map[string]bool{}
	for i, c := range plan.Backends {
		if !c.Selectable || len(c.ID) != 24 || seen[c.ID] || c.Domain != p.CertificateDomains[i+1] {
			return fmt.Errorf("invalid selected backend")
		}
		seen[c.ID] = true
		if c.Source == "container" {
			if _, err := generatedBackendService(p.Namespace, c); err != nil {
				return err
			}
		} else if c.Source != "service" {
			return fmt.Errorf("unknown backend source")
		}
		route := backendRouteParams(p, c)
		for _, name := range []string{"client-httproute.yaml", "client-ratelimit.yaml"} {
			if _, err := RenderClientTemplate(name, route); err != nil {
				return err
			}
		}
	}
	return nil
}
