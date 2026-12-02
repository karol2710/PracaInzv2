package main

import (
	"bytes"
	"fmt"
	"io"
	platformtemplates "kube-manager/templates"
	"os"
	"strings"
	"text/template"

	"k8s.io/apimachinery/pkg/api/resource"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/util/validation"
	"k8s.io/apimachinery/pkg/util/yaml"
)

type ClientTemplateParams struct {
	Namespace, Domain, CPU, Memory, Storage                      string
	PVLimit, RateLimitRPS                                        int
	BackendService, AppLabel, RouteName, ListenerName, TLSSecret string
	BackendPort, ContainerPort                                   int
	CertificateDomains                                           []string
	BackupCron, BackupTTL                                        string
}

// Local-only mode: this cluster has a private Gateway address and local CA.
func validLocalClientDomain(domain string) bool {
	for _, label := range strings.Split(domain, ".") {
		if len(validation.IsDNS1123Label(label)) != 0 {
			return false
		}
	}
	return len(validation.IsDNS1123Subdomain(domain)) == 0 &&
		(strings.HasSuffix(domain, ".test") || strings.HasSuffix(domain, ".local")) &&
		!platformReservedDomain(domain)
}

// Validate checks the base client configuration, independently of any workload.
func (p ClientTemplateParams) Validate() error {
	if len(validation.IsDNS1123Label(p.Namespace)) != 0 || len(p.Namespace) > 42 {
		return fmt.Errorf("invalid client namespace")
	}
	if p.Namespace == "default" || p.Namespace == "admin-api" || p.Namespace == "velero" || p.Namespace == "seaweedfs" || p.Namespace == "cert-manager" || p.Namespace == "envoy-gateway-system" || p.Namespace == "longhorn-system" || p.Namespace == "metallb-system" || strings.HasPrefix(p.Namespace, "kube-") || strings.HasPrefix(p.Namespace, "rke2-") {
		return fmt.Errorf("reserved namespace")
	}
	if !validLocalClientDomain(p.Domain) {
		return fmt.Errorf("local .test or .local domain required")
	}
	for _, v := range []string{p.CPU, p.Memory, p.Storage} {
		q, e := resource.ParseQuantity(v)
		if e != nil || q.Sign() <= 0 {
			return fmt.Errorf("invalid positive resource quantity")
		}
	}
	if p.PVLimit < 0 || p.RateLimitRPS < 1 || p.RateLimitRPS > 2147483647 {
		return fmt.Errorf("invalid PVC or rate limit")
	}
	return nil
}

func (p ClientTemplateParams) validatePublication() error {
	if err := p.Validate(); err != nil {
		return err
	}
	for _, v := range []string{p.BackendService, p.RouteName, p.ListenerName, p.TLSSecret} {
		if len(validation.IsDNS1123Label(v)) != 0 {
			return fmt.Errorf("invalid publication resource name")
		}
	}
	if len(p.RouteName) > 48 || p.BackendPort < 1 || p.BackendPort > 65535 {
		return fmt.Errorf("invalid publication port or name")
	}
	return nil
}

func (p ClientTemplateParams) validateCertificate() error {
	if p.TLSSecret != "platform-client-tls" || len(p.CertificateDomains) == 0 || len(p.CertificateDomains) > maxSelectedBackends+1 {
		return fmt.Errorf("invalid certificate configuration")
	}
	if p.CertificateDomains[0] != p.Domain {
		return fmt.Errorf("certificate base domain mismatch")
	}
	seen := map[string]bool{}
	for _, d := range p.CertificateDomains {
		if !validLocalClientDomain(d) || seen[d] {
			return fmt.Errorf("invalid certificate domain")
		}
		seen[d] = true
	}
	return nil
}

func RenderClientTemplate(name string, p ClientTemplateParams) ([]*unstructured.Unstructured, error) {
	if err := p.Validate(); err != nil {
		return nil, err
	}
	switch name {
	case "client-httproute.yaml", "client-ratelimit.yaml":
		if err := p.validatePublication(); err != nil {
			return nil, err
		}
	case "client-certificate-local.yaml":
		if err := p.validateCertificate(); err != nil {
			return nil, err
		}
	case "client-referencegrant.yaml":
		if p.RouteName != "platform-client" || p.TLSSecret != "platform-client-tls" {
			return nil, fmt.Errorf("invalid reference grant")
		}
	case "client-backup-schedule.yaml":
		p.BackupCron = os.Getenv("PLATFORM_BACKUP_CRON")
		if p.BackupCron == "" {
			p.BackupCron = "0 0 * * *"
		}
		p.BackupTTL = os.Getenv("PLATFORM_BACKUP_TTL")
		if p.BackupTTL == "" {
			p.BackupTTL = "720h"
		}
		if err := validateBackupSettings(p.BackupCron, p.BackupTTL); err != nil {
			return nil, err
		}
	case "client-namespace.yaml", "client-limits-quota.yaml", "client-networkpolicy.yaml", "client-rbac.yaml":
	default:
		return nil, fmt.Errorf("template not used by local provisioning")
	}
	if strings.ContainsAny(name, "/\\") {
		return nil, fmt.Errorf("invalid template name")
	}
	t, err := template.New(name).Option("missingkey=error").ParseFS(platformtemplates.FS, name)
	if err != nil {
		return nil, err
	}
	var b bytes.Buffer
	if err = t.ExecuteTemplate(&b, name, p); err != nil {
		return nil, err
	}
	d := yaml.NewYAMLOrJSONDecoder(&b, 4096)
	var out []*unstructured.Unstructured
	for {
		var obj unstructured.Unstructured
		err = d.Decode(&obj)
		if err == io.EOF {
			break
		}
		if err != nil {
			return nil, err
		}
		if len(obj.Object) == 0 {
			continue
		}
		if obj.GetName() == "" || obj.GetKind() == "" || obj.GetAPIVersion() == "" {
			return nil, fmt.Errorf("incomplete manifest")
		}
		out = append(out, &obj)
	}
	if len(out) == 0 {
		return nil, fmt.Errorf("empty template")
	}
	return out, nil
}
