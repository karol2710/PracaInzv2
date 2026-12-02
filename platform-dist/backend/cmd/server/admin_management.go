package main

import (
	"database/sql"
	"errors"
	"net/http"
	"strconv"
	"strings"

	"github.com/lib/pq"
)

type adminAccount struct {
	ID     string `json:"id"`
	Login  string `json:"login"`
	Active bool   `json:"active"`
}

func adminDBError(w http.ResponseWriter, err error) {
	var pe *pq.Error
	if errors.As(err, &pe) && pe.Code == "23505" {
		http.Error(w, "Login jest juz zajety", 409)
		return
	}
	http.Error(w, "Blad operacji bazy danych", 500)
}
func adminManagementHandler(w http.ResponseWriter, r *http.Request) {
	actor, ok := r.Context().Value(authContextKey{}).(AuthUser)
	if !ok || actor.Role != "admin" {
		http.Error(w, "Brak uprawnien", 403)
		return
	}
	w.Header().Set("Cache-Control", "no-store")
	const root = "/api/v1/admins"
	var id int64
	if r.URL.Path != root {
		raw := strings.TrimPrefix(r.URL.Path, root+"/")
		var err error
		id, err = strconv.ParseInt(raw, 10, 64)
		if err != nil || id <= 0 {
			http.NotFound(w, r)
			return
		}
	}
	if id == 0 && r.Method == http.MethodGet {
		rows, err := clientsDB.QueryContext(r.Context(), `SELECT id, login, is_active FROM app_users WHERE role='admin' ORDER BY lower(login),id`)
		if err != nil {
			adminDBError(w, err)
			return
		}
		defer rows.Close()
		list := make([]adminAccount, 0)
		for rows.Next() {
			var a adminAccount
			var n int64
			if err = rows.Scan(&n, &a.Login, &a.Active); err != nil {
				adminDBError(w, err)
				return
			}
			a.ID = strconv.FormatInt(n, 10)
			list = append(list, a)
		}
		if err = rows.Err(); err != nil {
			adminDBError(w, err)
			return
		}
		writeJSON(w, 200, map[string]interface{}{"admins": list, "currentUserId": strconv.FormatInt(actor.ID, 10)})
		return
	}
	create := id == 0 && r.Method == http.MethodPost
	update := id > 0 && r.Method == http.MethodPut
	remove := id > 0 && r.Method == http.MethodDelete
	if !create && !update && !remove {
		methodNotAllowed(w)
		return
	}
	if remove && id == actor.ID {
		http.Error(w, "Nie mozna usunac wlasnego konta", 409)
		return
	}
	var input adminInput
	var passwordHash string
	if create || update {
		if err := decodeAuthJSON(w, r, &input); err != nil {
			http.Error(w, "Nieprawidlowy JSON", 400)
			return
		}
		input.Login = strings.TrimSpace(input.Login)
		if !validAdminInput(input, create) {
			http.Error(w, "Login: 1-100 znakow; nowe haslo: minimum 12 znakow, maks. 1024 bajty", 400)
			return
		}
		if input.Password != "" {
			var err error
			passwordHash, err = hashPassword(input.Password)
			if err != nil {
				adminDBError(w, err)
				return
			}
		}
	}
	ctx := r.Context()
	tx, err := clientsDB.BeginTx(ctx, nil)
	if err != nil {
		adminDBError(w, err)
		return
	}
	defer tx.Rollback()
	// Serialize account mutations and exclude concurrent session issuance.
	if _, err = tx.ExecContext(ctx, `LOCK TABLE app_users IN SHARE ROW EXCLUSIVE MODE`); err != nil {
		adminDBError(w, err)
		return
	}
	// Recheck the actor after acquiring the lock: a concurrent deletion/reset may have revoked it.
	var active bool
	err = tx.QueryRowContext(ctx, `SELECT EXISTS(SELECT 1 FROM app_users u JOIN app_sessions s ON s.user_id=u.id WHERE u.id=$1 AND u.role='admin' AND u.is_active AND s.access_token_hash=$2 AND s.revoked_at IS NULL AND s.access_expires_at>clock_timestamp())`, actor.ID, hashToken(strings.TrimSpace(strings.TrimPrefix(r.Header.Get("Authorization"), "Bearer ")))).Scan(&active)
	if err != nil {
		adminDBError(w, err)
		return
	}
	if !active {
		http.Error(w, "Sesja wygasla", 401)
		return
	}
	if create {
		err = tx.QueryRowContext(ctx, `INSERT INTO app_users(login,password_hash,role,client_id) VALUES($1,$2,'admin',NULL) RETURNING id`, input.Login, passwordHash).Scan(&id)
	} else {
		err = tx.QueryRowContext(ctx, `SELECT is_active FROM app_users WHERE id=$1 AND role='admin' FOR UPDATE`, id).Scan(&active)
		if errors.Is(err, sql.ErrNoRows) {
			http.NotFound(w, r)
			return
		}
		if err != nil {
			adminDBError(w, err)
			return
		}
		if remove {
			if active {
				var count int
				err = tx.QueryRowContext(ctx, `SELECT count(*) FROM app_users WHERE role='admin' AND is_active`).Scan(&count)
				if err != nil {
					adminDBError(w, err)
					return
				}
				if count <= 1 {
					http.Error(w, "Nie mozna usunac ostatniego aktywnego administratora", 409)
					return
				}
			}
			_, err = tx.ExecContext(ctx, `DELETE FROM app_users WHERE id=$1 AND role='admin'`, id)
		} else {
			_, err = tx.ExecContext(ctx, `UPDATE app_users SET login=$1,password_hash=CASE WHEN $2='' THEN password_hash ELSE $2 END,updated_at=NOW() WHERE id=$3 AND role='admin'`, input.Login, passwordHash, id)
			if err == nil && passwordHash != "" {
				_, err = tx.ExecContext(ctx, `UPDATE app_sessions SET revoked_at=NOW() WHERE user_id=$1 AND revoked_at IS NULL`, id)
			}
		}
	}
	if err != nil {
		adminDBError(w, err)
		return
	}
	if err = tx.Commit(); err != nil {
		adminDBError(w, err)
		return
	}
	status := 200
	if create {
		status = 201
	}
	writeJSON(w, status, map[string]interface{}{"id": strconv.FormatInt(id, 10), "status": "ok", "reauthenticate": update && id == actor.ID && passwordHash != ""})
}
