package main

import (
	"context"
	"database/sql"
	"errors"
	"github.com/lib/pq"
	"net/http"
	"time"
)

func cmClientInfo(ctx context.Context, w http.ResponseWriter, r *http.Request, id int64) {
	ctx, cancel := context.WithTimeout(ctx, 10*time.Second)
	defer cancel()
	switch r.Method {
	case http.MethodGet:
		in := clientInfoInput{PhysicalAddress: &clientInfoAddress{}, MailingAddress: &clientInfoAddress{}}
		p, m := in.PhysicalAddress, in.MailingAddress
		var state string
		e := clientsDB.QueryRowContext(ctx, `SELECT c.client_name,COALESCE(c.business_number,''),COALESCE(c.email_address,''),COALESCE(c.phone_number_1,''),COALESCE(c.phone_number_2,''),COALESCE(c.phone_number_3,''),c.updated_at::text,c.provisioning_status,
  COALESCE(p.country,''),COALESCE(p.city,''),COALESCE(p.street,''),COALESCE(p.building_number,''),COALESCE(p.apartment_number,''),COALESCE(p.postal_code,''),
  COALESCE(m.country,''),COALESCE(m.city,''),COALESCE(m.street,''),COALESCE(m.building_number,''),COALESCE(m.apartment_number,''),COALESCE(m.postal_code,''),COALESCE(m.mailing_name,'')
  FROM clients c LEFT JOIN physical_addresses p ON p.client_id=c.id LEFT JOIN mailing_addresses m ON m.client_id=c.id WHERE c.id=$1`, id).Scan(&in.ClientName, &in.BusinessNumber, &in.EmailAddress, &in.PhoneNumber1, &in.PhoneNumber2, &in.PhoneNumber3, &in.Revision, &state, &p.Country, &p.City, &p.Street, &p.BuildingNumber, &p.ApartmentNumber, &p.PostalCode, &m.Country, &m.City, &m.Street, &m.BuildingNumber, &m.ApartmentNumber, &m.PostalCode, &m.MailingName)
		if errors.Is(e, sql.ErrNoRows) {
			cmFail(w, 404, "Client not found")
			return
		}
		if e != nil {
			cmFail(w, 503, "Database unavailable")
			return
		}
		if !cmInfoEditable(state) {
			cmFail(w, 409, "Client provisioning or deletion in progress")
			return
		}
		writeJSON(w, 200, in)
	case http.MethodPut:
		r.Body = http.MaxBytesReader(w, r.Body, 32<<10)
		in, e := decodeClientInfo(r.Body)
		if e != nil {
			cmFail(w, 400, e.Error())
			return
		}
		tx, e := clientsDB.BeginTx(ctx, nil)
		if e != nil {
			cmFail(w, 503, "Database unavailable")
			return
		}
		defer tx.Rollback()
		var state, revision string
		e = tx.QueryRowContext(ctx, `SELECT provisioning_status,updated_at::text FROM clients WHERE id=$1 FOR UPDATE`, id).Scan(&state, &revision)
		if errors.Is(e, sql.ErrNoRows) {
			cmFail(w, 404, "Client not found")
			return
		}
		if e != nil {
			cmFail(w, 503, "Database unavailable")
			return
		}
		if !cmInfoEditable(state) || revision != in.Revision {
			cmFail(w, 409, "Client changed or provisioning/deletion in progress; reload client information")
			return
		}
		e = tx.QueryRowContext(ctx, `UPDATE clients SET client_name=$2,business_number=NULLIF($3,''),email_address=NULLIF($4,''),phone_number_1=NULLIF($5,''),phone_number_2=NULLIF($6,''),phone_number_3=NULLIF($7,''),updated_at=clock_timestamp() WHERE id=$1 RETURNING updated_at::text`, id, in.ClientName, in.BusinessNumber, in.EmailAddress, in.PhoneNumber1, in.PhoneNumber2, in.PhoneNumber3).Scan(&in.Revision)
		if e != nil {
			var pe *pq.Error
			if errors.As(e, &pe) && pe.Code == "23505" {
				cmFail(w, 409, "Client name already exists")
			} else {
				cmFail(w, 503, "Could not update client information")
			}
			return
		}
		p, m := in.PhysicalAddress, in.MailingAddress
		_, e = tx.ExecContext(ctx, `INSERT INTO physical_addresses(client_id,country,city,street,building_number,apartment_number,postal_code) VALUES($1,NULLIF($2,''),NULLIF($3,''),NULLIF($4,''),NULLIF($5,''),NULLIF($6,''),NULLIF($7,'')) ON CONFLICT(client_id) DO UPDATE SET country=EXCLUDED.country,city=EXCLUDED.city,street=EXCLUDED.street,building_number=EXCLUDED.building_number,apartment_number=EXCLUDED.apartment_number,postal_code=EXCLUDED.postal_code`, id, p.Country, p.City, p.Street, p.BuildingNumber, p.ApartmentNumber, p.PostalCode)
		if e != nil {
			cmFail(w, 503, "Could not update physical address")
			return
		}
		_, e = tx.ExecContext(ctx, `INSERT INTO mailing_addresses(client_id,country,city,street,building_number,apartment_number,postal_code,mailing_name) VALUES($1,NULLIF($2,''),NULLIF($3,''),NULLIF($4,''),NULLIF($5,''),NULLIF($6,''),NULLIF($7,''),NULLIF($8,'')) ON CONFLICT(client_id) DO UPDATE SET country=EXCLUDED.country,city=EXCLUDED.city,street=EXCLUDED.street,building_number=EXCLUDED.building_number,apartment_number=EXCLUDED.apartment_number,postal_code=EXCLUDED.postal_code,mailing_name=EXCLUDED.mailing_name`, id, m.Country, m.City, m.Street, m.BuildingNumber, m.ApartmentNumber, m.PostalCode, m.MailingName)
		if e != nil {
			cmFail(w, 503, "Could not update mailing address")
			return
		}
		if tx.Commit() != nil {
			cmFail(w, 503, "Commit outcome uncertain; reload client information")
			return
		}
		writeJSON(w, 200, in)
	default:
		methodNotAllowed(w)
	}
}
func cmInfoEditable(s string) bool {
	return s == "active" || s == "suspended" || s == "failed" || s == "unverified"
}
