package main

import (
	"database/sql"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"net/http"
	"strconv"
	"strings"
)

type AddressInput struct {
	Country         string `json:"country"`
	City            string `json:"city"`
	Street          string `json:"street"`
	BuildingNumber  string `json:"buildingNumber"`
	ApartmentNumber string `json:"apartmentNumber"`
	PostalCode      string `json:"postalCode"`
	MailingName     string `json:"mailingName,omitempty"`
}
type NamespaceInput struct {
	Name         string `json:"name"`
	CPULimit     string `json:"cpuLimit"`
	MemoryLimit  string `json:"memoryLimit"`
	PVLimit      *int   `json:"pvLimit"`
	StorageLimit string `json:"storageLimit"`
}
type DomainInput struct {
	DomainName string `json:"domainName"`
}
type HelmRepositoryInput struct {
	RepositoryName string `json:"repositoryName"`
	RepositoryURL  string `json:"repositoryUrl"`
}
type HelmReleaseInput struct {
	NamespaceName  string `json:"namespaceName"`
	RepositoryName string `json:"repositoryName"`
	HelmName       string `json:"helmName"`
	ChartName      string `json:"chartName"`
	ChartVersion   string `json:"chartVersion"`
	ReleaseName    string `json:"releaseName"`
}
type ClientInput struct {
	RateLimitRPS     int                   `json:"rateLimitRps"`
	PreviewID        string                `json:"previewId,omitempty"`
	Expose           []string              `json:"expose,omitempty"`
	ClientName       string                `json:"clientName"`
	BusinessNumber   string                `json:"businessNumber"`
	EmailAddress     string                `json:"emailAddress"`
	PhoneNumber1     string                `json:"phoneNumber1"`
	PhoneNumber2     string                `json:"phoneNumber2"`
	PhoneNumber3     string                `json:"phoneNumber3"`
	Notes            string                `json:"notes"`
	PhysicalAddress  *AddressInput         `json:"physicalAddress"`
	MailingAddress   *AddressInput         `json:"mailingAddress"`
	Namespaces       []NamespaceInput      `json:"namespaces"`
	Domains          []DomainInput         `json:"domains"`
	HelmRepositories []HelmRepositoryInput `json:"helmRepositories"`
	HelmReleases     []HelmReleaseInput    `json:"helmReleases"`
}

type ClientSummary struct {
	ProvisioningStatus string `json:"provisioningStatus"`
	RateLimitRPS       *int   `json:"rateLimitRps"`
	ID                 int64  `json:"id"`
	ClientName         string `json:"clientName"`
	BusinessNumber     string `json:"businessNumber"`
	EmailAddress       string `json:"emailAddress"`
	PhoneNumber1       string `json:"phoneNumber1"`
	PhoneNumber2       string `json:"phoneNumber2"`
	PhoneNumber3       string `json:"phoneNumber3"`
	Notes              string `json:"notes"`
	CreatedAt          string `json:"createdAt"`
	UpdatedAt          string `json:"updatedAt"`
}

func clientsHandler(w http.ResponseWriter, r *http.Request) {
	if _, ok := requireClientAdmin(w, r); !ok {
		return
	}
	switch r.Method {
	case http.MethodGet:
		listClients(w, r)
	case http.MethodPost:
		createClient(w, r)
	default:
		methodNotAllowed(w)
	}
}
func clientByIDHandler(w http.ResponseWriter, r *http.Request) {
	if _, ok := requireClientAdmin(w, r); !ok {
		return
	}
	idText := strings.Trim(strings.TrimPrefix(r.URL.Path, "/api/v1/clients/"), "/")
	id, err := strconv.ParseInt(idText, 10, 64)
	if err != nil || id <= 0 {
		http.Error(w, "Nieprawidlowe ID klienta", 400)
		return
	}
	switch r.Method {
	case http.MethodGet:
		getClient(w, r, id)
	case http.MethodPut:
		http.Error(w, "Zmiana klienta wymaga kontrolowanego provisioningu", http.StatusConflict)
	case http.MethodDelete:
		http.Error(w, "Usuwanie klienta wymaga kontrolowanego deprovisioningu", http.StatusConflict)
	default:
		methodNotAllowed(w)
	}
}
func decodeClient(r *http.Request) (ClientInput, error) {
	var in ClientInput
	dec := json.NewDecoder(io.LimitReader(r.Body, 2<<20))
	dec.DisallowUnknownFields()
	err := dec.Decode(&in)
	if err != nil {
		return in, err
	}
	if err = dec.Decode(&struct{}{}); err != io.EOF {
		return in, errors.New("request musi zawierac jeden obiekt JSON")
	}
	if strings.TrimSpace(in.ClientName) == "" {
		return in, errors.New("clientName jest wymagane")
	}
	return in, nil
}
func listClients(w http.ResponseWriter, r *http.Request) {
	rows, err := clientsDB.QueryContext(r.Context(), `SELECT id,client_name,COALESCE(business_number,''),COALESCE(email_address,''),COALESCE(phone_number_1,''),COALESCE(phone_number_2,''),COALESCE(phone_number_3,''),COALESCE(notes,''),created_at,updated_at,provisioning_status,rate_limit_rps FROM clients ORDER BY client_name`)
	if err != nil {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	defer rows.Close()
	out := []ClientSummary{}
	for rows.Next() {
		var c ClientSummary
		var created, updated interface{}
		if err := rows.Scan(&c.ID, &c.ClientName, &c.BusinessNumber, &c.EmailAddress, &c.PhoneNumber1, &c.PhoneNumber2, &c.PhoneNumber3, &c.Notes, &created, &updated, &c.ProvisioningStatus, &c.RateLimitRPS); err != nil {
			http.Error(w, "Blad odczytu danych", 500)
			return
		}
		c.CreatedAt = fmt.Sprint(created)
		c.UpdatedAt = fmt.Sprint(updated)
		out = append(out, c)
	}
	if err := rows.Err(); err != nil {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	writeJSON(w, 200, out)
}
func saveClientTx(r *http.Request, tx *sql.Tx, in ClientInput) (int64, error) {
	var id int64
	var err error
	if id == 0 {
		err = tx.QueryRowContext(r.Context(), `INSERT INTO clients(client_name,business_number,email_address,phone_number_1,phone_number_2,phone_number_3,notes) VALUES($1,$2,$3,$4,$5,$6,$7) RETURNING id`, in.ClientName, nullString(in.BusinessNumber), nullString(in.EmailAddress), nullString(in.PhoneNumber1), nullString(in.PhoneNumber2), nullString(in.PhoneNumber3), nullString(in.Notes)).Scan(&id)
	}
	if err != nil {
		return 0, err
	}
	if in.PhysicalAddress != nil {
		a := in.PhysicalAddress
		_, err = tx.ExecContext(r.Context(), `INSERT INTO physical_addresses(client_id,country,city,street,building_number,apartment_number,postal_code) VALUES($1,$2,$3,$4,$5,$6,$7)`, id, a.Country, a.City, a.Street, a.BuildingNumber, a.ApartmentNumber, a.PostalCode)
		if err != nil {
			return 0, err
		}
	}
	if in.MailingAddress != nil {
		a := in.MailingAddress
		_, err = tx.ExecContext(r.Context(), `INSERT INTO mailing_addresses(client_id,mailing_name,country,city,street,building_number,apartment_number,postal_code) VALUES($1,$2,$3,$4,$5,$6,$7,$8)`, id, a.MailingName, a.Country, a.City, a.Street, a.BuildingNumber, a.ApartmentNumber, a.PostalCode)
		if err != nil {
			return 0, err
		}
	}
	nsIDs := map[string]int64{}
	for _, n := range in.Namespaces {
		if strings.TrimSpace(n.Name) == "" {
			return 0, fmt.Errorf("namespace name jest wymagane")
		}
		var nsID int64
		err = tx.QueryRowContext(r.Context(), `INSERT INTO client_namespaces(client_id,namespace_name) VALUES($1,$2) RETURNING id`, id, n.Name).Scan(&nsID)
		if err != nil {
			return 0, err
		}
		nsIDs[n.Name] = nsID
		_, err = tx.ExecContext(r.Context(), `INSERT INTO namespace_limits(namespace_id,cpu_limit,memory_limit,pv_limit,storage_limit) VALUES($1,$2,$3,$4,$5)`, nsID, nullString(n.CPULimit), nullString(n.MemoryLimit), n.PVLimit, nullString(n.StorageLimit))
		if err != nil {
			return 0, err
		}
	}
	for _, d := range in.Domains {
		if strings.TrimSpace(d.DomainName) == "" {
			return 0, fmt.Errorf("domainName jest wymagane")
		}
		if _, err = tx.ExecContext(r.Context(), `INSERT INTO client_domains(client_id,domain_name) VALUES($1,$2)`, id, d.DomainName); err != nil {
			return 0, err
		}
	}
	repoIDs := map[string]int64{}
	for _, repo := range in.HelmRepositories {
		var rid int64
		err = tx.QueryRowContext(r.Context(), `INSERT INTO helm_repositories(client_id,repository_name,repository_url) VALUES($1,$2,$3) RETURNING id`, id, repo.RepositoryName, repo.RepositoryURL).Scan(&rid)
		if err != nil {
			return 0, err
		}
		repoIDs[repo.RepositoryName] = rid
	}
	for _, h := range in.HelmReleases {
		var nsArg, repoArg interface{}
		if h.NamespaceName != "" {
			v, ok := nsIDs[h.NamespaceName]
			if !ok {
				return 0, fmt.Errorf("namespace %q nie nalezy do klienta", h.NamespaceName)
			}
			nsArg = v
		}
		if h.RepositoryName != "" {
			v, ok := repoIDs[h.RepositoryName]
			if !ok {
				return 0, fmt.Errorf("repozytorium Helm %q nie istnieje w danych klienta", h.RepositoryName)
			}
			repoArg = v
		}
		_, err = tx.ExecContext(r.Context(), `INSERT INTO client_helm_releases(client_id,namespace_id,repository_id,helm_name,chart_name,chart_version,release_name) VALUES($1,$2,$3,$4,$5,$6,$7)`, id, nsArg, repoArg, h.HelmName, h.ChartName, nullString(h.ChartVersion), nullString(h.ReleaseName))
		if err != nil {
			return 0, err
		}
	}
	return id, nil
}
func getClient(w http.ResponseWriter, r *http.Request, id int64) {
	var out map[string]interface{}
	var c ClientSummary
	var created, updated interface{}
	err := clientsDB.QueryRowContext(r.Context(), `SELECT id,client_name,COALESCE(business_number,''),COALESCE(email_address,''),COALESCE(phone_number_1,''),COALESCE(phone_number_2,''),COALESCE(phone_number_3,''),COALESCE(notes,''),created_at,updated_at,provisioning_status,rate_limit_rps FROM clients WHERE id=$1`, id).Scan(&c.ID, &c.ClientName, &c.BusinessNumber, &c.EmailAddress, &c.PhoneNumber1, &c.PhoneNumber2, &c.PhoneNumber3, &c.Notes, &created, &updated, &c.ProvisioningStatus, &c.RateLimitRPS)
	if err == sql.ErrNoRows {
		http.Error(w, "Klient nie istnieje", 404)
		return
	}
	if err != nil {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	c.CreatedAt = fmt.Sprint(created)
	c.UpdatedAt = fmt.Sprint(updated)
	out = map[string]interface{}{"client": c}
	var p AddressInput
	err = clientsDB.QueryRowContext(r.Context(), `SELECT COALESCE(country,''),COALESCE(city,''),COALESCE(street,''),COALESCE(building_number,''),COALESCE(apartment_number,''),COALESCE(postal_code,'') FROM physical_addresses WHERE client_id=$1`, id).Scan(&p.Country, &p.City, &p.Street, &p.BuildingNumber, &p.ApartmentNumber, &p.PostalCode)
	if err == nil {
		out["physicalAddress"] = p
	} else if err != sql.ErrNoRows {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	var m AddressInput
	err = clientsDB.QueryRowContext(r.Context(), `SELECT COALESCE(mailing_name,''),COALESCE(country,''),COALESCE(city,''),COALESCE(street,''),COALESCE(building_number,''),COALESCE(apartment_number,''),COALESCE(postal_code,'') FROM mailing_addresses WHERE client_id=$1`, id).Scan(&m.MailingName, &m.Country, &m.City, &m.Street, &m.BuildingNumber, &m.ApartmentNumber, &m.PostalCode)
	if err == nil {
		out["mailingAddress"] = m
	} else if err != sql.ErrNoRows {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	rows, err := clientsDB.QueryContext(r.Context(), `SELECT n.namespace_name,COALESCE(l.cpu_limit,''),COALESCE(l.memory_limit,''),l.pv_limit,COALESCE(l.storage_limit,'') FROM client_namespaces n LEFT JOIN namespace_limits l ON l.namespace_id=n.id WHERE n.client_id=$1 ORDER BY n.namespace_name`, id)
	if err != nil {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	ns := []NamespaceInput{}
	for rows.Next() {
		var n NamespaceInput
		if err = rows.Scan(&n.Name, &n.CPULimit, &n.MemoryLimit, &n.PVLimit, &n.StorageLimit); err != nil {
			rows.Close()
			http.Error(w, "Blad odczytu danych", 500)
			return
		}
		ns = append(ns, n)
	}
	rows.Close()
	out["namespaces"] = ns
	rows, err = clientsDB.QueryContext(r.Context(), `SELECT domain_name FROM client_domains WHERE client_id=$1 ORDER BY domain_name`, id)
	if err != nil {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	domains := []DomainInput{}
	for rows.Next() {
		var d DomainInput
		if err = rows.Scan(&d.DomainName); err != nil {
			rows.Close()
			http.Error(w, "Blad odczytu danych", 500)
			return
		}
		domains = append(domains, d)
	}
	rows.Close()
	out["domains"] = domains
	rows, err = clientsDB.QueryContext(r.Context(), `SELECT repository_name,repository_url FROM helm_repositories WHERE client_id=$1 ORDER BY repository_name`, id)
	if err != nil {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	repos := []HelmRepositoryInput{}
	for rows.Next() {
		var x HelmRepositoryInput
		if err = rows.Scan(&x.RepositoryName, &x.RepositoryURL); err != nil {
			rows.Close()
			http.Error(w, "Blad odczytu danych", 500)
			return
		}
		repos = append(repos, x)
	}
	rows.Close()
	out["helmRepositories"] = repos
	rows, err = clientsDB.QueryContext(r.Context(), `SELECT COALESCE(n.namespace_name,''),COALESCE(hr.repository_name,''),h.helm_name,h.chart_name,COALESCE(h.chart_version,''),COALESCE(h.release_name,'') FROM client_helm_releases h LEFT JOIN client_namespaces n ON n.id=h.namespace_id LEFT JOIN helm_repositories hr ON hr.id=h.repository_id WHERE h.client_id=$1 ORDER BY h.id`, id)
	if err != nil {
		http.Error(w, "Blad odczytu danych", 500)
		return
	}
	releases := []HelmReleaseInput{}
	for rows.Next() {
		var h HelmReleaseInput
		if err = rows.Scan(&h.NamespaceName, &h.RepositoryName, &h.HelmName, &h.ChartName, &h.ChartVersion, &h.ReleaseName); err != nil {
			rows.Close()
			http.Error(w, "Blad odczytu danych", 500)
			return
		}
		releases = append(releases, h)
	}
	rows.Close()
	out["helmReleases"] = releases
	writeJSON(w, 200, out)
}
func nullString(s string) interface{} {
	if strings.TrimSpace(s) == "" {
		return nil
	}
	return s
}
