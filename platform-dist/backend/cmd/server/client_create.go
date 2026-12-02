package main

import (
	"bytes"
	"context"
	"crypto/sha256"
	"database/sql"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"k8s.io/apimachinery/pkg/util/validation"
	"mime"
	"net/http"
	"regexp"
	"strings"
	"time"
)

// Set once during startup, after all required modules have been initialized.
var clientProvisioner *ClientProvisioner
var clientCreateSlot = make(chan struct{}, 1)
var clientRequestKey = regexp.MustCompile(`^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{12}$`)

func requireClientAdmin(w http.ResponseWriter, r *http.Request) (AuthUser, bool) {
	u, ok := r.Context().Value(authContextKey{}).(AuthUser)
	if !ok {
		http.Error(w, "Brak sesji", 401)
		return u, false
	}
	if u.Role != "admin" || u.ClientID != nil {
		http.Error(w, "Wymagany administrator", 403)
		return u, false
	}
	return u, true
}

func readClientCreation(w http.ResponseWriter, r *http.Request) (ClientInput, []byte, error) {
	var in ClientInput
	r.Body = http.MaxBytesReader(w, r.Body, 8<<20)
	typ, _, err := mime.ParseMediaType(r.Header.Get("Content-Type"))
	if err != nil {
		return in, nil, err
	}
	var metadata, values []byte
	switch typ {
	case "application/json":
		metadata, err = io.ReadAll(io.LimitReader(r.Body, (2<<20)+1))
	case "multipart/form-data":
		mr, e := r.MultipartReader()
		if e != nil {
			return in, nil, e
		}
		seen := map[string]bool{}
		for {
			part, e := mr.NextPart()
			if e == io.EOF {
				break
			}
			if e != nil {
				return in, nil, e
			}
			name := part.FormName()
			if seen[name] || (name != "client" && name != "values") {
				return in, nil, errors.New("invalid multipart field")
			}
			seen[name] = true
			limit := int64(2 << 20)
			if name == "values" {
				limit = 5 << 20
			}
			b, e := io.ReadAll(io.LimitReader(part, limit+1))
			if e != nil || int64(len(b)) > limit {
				return in, nil, errors.New("part too large")
			}
			part.Close()
			if name == "client" {
				metadata = b
			} else {
				values = b
			}
		}
	default:
		return in, nil, errors.New("unsupported content type")
	}
	if err != nil || len(metadata) == 0 || len(metadata) > 2<<20 {
		return in, nil, errors.New("invalid client JSON size")
	}
	dec := json.NewDecoder(bytes.NewReader(metadata))
	dec.DisallowUnknownFields()
	if err = dec.Decode(&in); err != nil {
		return in, nil, err
	}
	if dec.Decode(&struct{}{}) != io.EOF {
		return in, nil, errors.New("trailing JSON")
	}
	return in, values, nil
}

func buildClientPlan(in *ClientInput) (ProvisionPlan, error) {
	var plan ProvisionPlan
	in.ClientName = strings.TrimSpace(in.ClientName)
	if in.ClientName == "" || len(in.ClientName) > 200 || len(in.Namespaces) != 1 || len(in.Domains) > 1 || len(in.HelmReleases) > 1 || len(in.HelmRepositories) != len(in.HelmReleases) {
		return plan, errors.New("required: client, one namespace, optional one base domain and one Helm release/repository")
	}
	n := in.Namespaces[0]
	if n.PVLimit == nil {
		return plan, errors.New("pvLimit required")
	}
	d := ""
	if len(in.Domains) == 1 {
		d = strings.ToLower(strings.TrimSpace(in.Domains[0].DomainName))
	}
	if d == "" {
		d = n.Name + ".test"
	}
	if len(d) > 180 {
		return plan, errors.New("base domain too long")
	}
	in.Domains = []DomainInput{{DomainName: d}}
	plan.Params = ClientTemplateParams{Namespace: n.Name, Domain: d, CPU: n.CPULimit, Memory: n.MemoryLimit, Storage: n.StorageLimit, PVLimit: *n.PVLimit, RateLimitRPS: in.RateLimitRPS, RouteName: "platform-client", TLSSecret: "platform-client-tls", CertificateDomains: []string{d}}
	if err := plan.Params.Validate(); err != nil {
		return plan, err
	}
	if len(in.HelmReleases) > 0 {
		h := in.HelmReleases[0]
		repo := in.HelmRepositories[0]
		if h.NamespaceName != n.Name || h.RepositoryName != repo.RepositoryName || repo.RepositoryName == "" || repo.RepositoryURL == "" || h.HelmName == "" || h.ChartName == "" || h.ChartVersion == "" || len(h.ReleaseName) > 53 || len(validation.IsDNS1123Label(h.ReleaseName)) != 0 {
			return plan, errors.New("incomplete Helm configuration")
		}
	} else if in.PreviewID != "" || len(in.Expose) > 0 {
		return plan, errors.New("Helm preview/selection requires Helm release")
	}
	return plan, nil
}

func createClient(w http.ResponseWriter, r *http.Request) {
	u, ok := requireClientAdmin(w, r)
	if !ok {
		return
	}
	p := clientProvisioner
	if p == nil || p.DB == nil || p.Kube == nil || p.Publish == nil {
		http.Error(w, "Provisioning not configured", 503)
		return
	}
	key := r.Header.Get("Idempotency-Key")
	if !clientRequestKey.MatchString(key) {
		http.Error(w, "Idempotency-Key UUID required", 400)
		return
	}
	select {
	case clientCreateSlot <- struct{}{}:
		defer func() { <-clientCreateSlot }()
	default:
		http.Error(w, "Provisioning busy", 429)
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 15*time.Minute)
	defer cancel()
	r = r.WithContext(ctx)
	var existingID, existingJob int64
	var existingStatus string
	err := p.DB.QueryRowContext(ctx, `SELECT client_id,id,status FROM client_provisioning_jobs WHERE request_key=$1`, key).Scan(&existingID, &existingJob, &existingStatus)
	if err == nil {
		writeJSON(w, 409, map[string]interface{}{"clientId": existingID, "jobId": existingJob, "jobStatus": existingStatus, "error": "request key already used"})
		return
	}
	if err != sql.ErrNoRows {
		http.Error(w, "Database unavailable", 500)
		return
	}
	in, values, err := readClientCreation(w, r)
	if err != nil {
		http.Error(w, "Invalid client request", 400)
		return
	}
	plan, err := buildClientPlan(&in)
	if err != nil {
		http.Error(w, "Invalid provisioning parameters", 422)
		return
	}
	if err = p.Kube.NamespaceAvailable(ctx, plan.Params.Namespace); err != nil {
		http.Error(w, "Namespace unavailable", 409)
		return
	}
	if len(in.HelmReleases) == 0 && len(values) > 0 {
		http.Error(w, "Values require Helm release", 422)
		return
	}
	if len(in.HelmReleases) > 0 {
		if p.HelmClient == nil {
			http.Error(w, "Helm deployment disabled", 503)
			return
		}
		snap, e := findHelmPreview(in.PreviewID, u.ID, helmPreviewFingerprint(in, values))
		if e != nil {
			writeJSON(w, 409, map[string]string{"error": "Preview missing, expired, or input changed. Scan Helm Chart again."})
			return
		}
		plan.Helm = snap.prepared
		if e = ValidateHelmObjects(plan.Helm.Objects, plan.Params.Namespace); e != nil {
			http.Error(w, "Chart security validation rejected", 422)
			return
		}
		// Re-discover from the same immutable snapshot; only IDs may come from the client.
		candidates, e := DiscoverHelmBackends(plan.Helm, plan.Params.Namespace, plan.Params.Domain)
		if e != nil {
			http.Error(w, "Chart backend discovery rejected", 422)
			return
		}
		plan.Backends, e = selectHelmBackends(candidates, in.Expose)
		if e != nil {
			http.Error(w, "Backend selection rejected", 422)
			return
		}
		for _, c := range plan.Backends {
			plan.Params.CertificateDomains = append(plan.Params.CertificateDomains, c.Domain)
		}
	}
	// Check all deterministic platform manifests before any client DB/Kubernetes writes.
	if err = validateProvisionPlan(plan); err != nil {
		http.Error(w, "Provisioning plan rejected", 422)
		return
	}
	if len(plan.Backends) > 0 {
		if err = p.preflightGateway(ctx, plan); err != nil {
			writeJSON(w, 409, map[string]string{"error": "Gateway capacity, hostname conflict, or availability check failed"})
			return
		}
	}
	if err = persistClientPlan(r, p.DB, in, values, u.Login, key, &plan); err != nil {
		http.Error(w, "Client could not be saved (check uniqueness and fields)", 409)
		return
	}
	if in.PreviewID != "" {
		removeHelmPreview(in.PreviewID)
	}
	if err = p.Run(ctx, plan); err != nil {
		writeJSON(w, 500, map[string]interface{}{"clientId": plan.ClientID, "jobId": plan.JobID, "status": "not_completed", "error": "Provisioning failed or interrupted; inspect job before retry"})
		return
	}
	writeJSON(w, 201, map[string]interface{}{"clientId": plan.ClientID, "jobId": plan.JobID, "status": "active", "domain": plan.Params.Domain, "backends": plan.Backends})
}

func persistClientPlan(r *http.Request, db *sql.DB, in ClientInput, values []byte, login, key string, plan *ProvisionPlan) error {
	ctx := r.Context()
	tx, err := db.BeginTx(ctx, nil)
	if err != nil {
		return err
	}
	defer tx.Rollback()
	plan.ClientID, err = saveClientTx(r, tx, in)
	if err != nil {
		return err
	}
	if _, err = tx.ExecContext(ctx, `UPDATE clients SET rate_limit_rps=$2,provisioning_status='pending' WHERE id=$1`, plan.ClientID, in.RateLimitRPS); err != nil {
		return err
	}
	if err = tx.QueryRowContext(ctx, `SELECT id FROM client_namespaces WHERE client_id=$1 AND namespace_name=$2`, plan.ClientID, plan.Params.Namespace).Scan(&plan.NamespaceID); err != nil {
		return err
	}
	if _, err = tx.ExecContext(ctx, `UPDATE client_domains SET namespace_id=$2,backend_service=NULL,backend_port=NULL,certificate_environment='local' WHERE client_id=$1`, plan.ClientID, plan.NamespaceID); err != nil {
		return err
	}
	for _, c := range plan.Backends {
		if _, err = tx.ExecContext(ctx, `INSERT INTO client_domains(client_id,namespace_id,domain_name,backend_service,backend_port,certificate_environment) VALUES($1,$2,$3,$4,$5,'local')`, plan.ClientID, plan.NamespaceID, c.Domain, c.ServiceName, c.ServicePort); err != nil {
			return err
		}
	}
	if plan.Helm != nil {
		if err = tx.QueryRowContext(ctx, `UPDATE client_helm_releases SET chart_sha256=$2,deployment_status='validated' WHERE client_id=$1 RETURNING id`, plan.ClientID, plan.Helm.ChartSHA256).Scan(&plan.HelmReleaseID); err != nil {
			return err
		}
		if len(values) > 0 {
			_, err = tx.ExecContext(ctx, `INSERT INTO client_yaml_files(client_id,namespace_id,helm_release_id,original_filename,content_type,file_size,sha256,content,uploaded_by) VALUES($1,$2,$3,'values.yaml','application/yaml',$4,$5,$6,$7)`, plan.ClientID, plan.NamespaceID, plan.HelmReleaseID, len(values), fmt.Sprintf("%x", sha256.Sum256(values)), values, login)
			if err != nil {
				return err
			}
		}
	}
	if err = tx.QueryRowContext(ctx, `INSERT INTO client_provisioning_jobs(client_id,request_key) VALUES($1,$2) RETURNING id`, plan.ClientID, key).Scan(&plan.JobID); err != nil {
		return err
	}
	return tx.Commit()
}
