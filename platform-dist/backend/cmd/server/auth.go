package main

import (
	"bufio"
	"context"
	"crypto/rand"
	"crypto/sha256"
	"crypto/subtle"
	"database/sql"
	"encoding/base64"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"net/http"
	"os"
	"strconv"
	"strings"
	"time"

	"golang.org/x/crypto/argon2"
	"golang.org/x/term"
)

const (
	accessTokenLifetime  = 15 * time.Minute
	refreshTokenLifetime = 30 * 24 * time.Hour

	argonMemory      = 64 * 1024
	argonIterations  = 2
	argonParallelism = 2
	argonKeyLength   = 32
)

type AuthUser struct {
	ID       int64  `json:"id"`
	Login    string `json:"login"`
	Role     string `json:"role"`
	ClientID *int64 `json:"clientId"`
}

type authContextKey struct{}

type LoginRequest struct {
	Login    string `json:"login"`
	Password string `json:"password"`
}

type RefreshRequest struct {
	RefreshToken string `json:"refreshToken"`
}

type LogoutRequest struct {
	RefreshToken string `json:"refreshToken"`
}

type TokenResponse struct {
	AccessToken      string    `json:"accessToken"`
	RefreshToken     string    `json:"refreshToken"`
	TokenType        string    `json:"tokenType"`
	ExpiresIn        int64     `json:"expiresIn"`
	RefreshExpiresAt time.Time `json:"refreshExpiresAt"`
	User             AuthUser  `json:"user"`
}

func loginHandler(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		methodNotAllowed(w)
		return
	}

	var input LoginRequest
	if err := decodeAuthJSON(w, r, &input); err != nil {
		http.Error(w, "Nieprawidlowe dane logowania", http.StatusBadRequest)
		return
	}

	input.Login = strings.TrimSpace(input.Login)
	if input.Login == "" || input.Password == "" {
		http.Error(w, "Login i haslo sa wymagane", http.StatusBadRequest)
		return
	}

	var user AuthUser
	var passwordHash string
	var clientID sql.NullInt64

	err := clientsDB.QueryRowContext(r.Context(),
		`SELECT id, login, password_hash, role, client_id
		 FROM app_users
		 WHERE LOWER(login) = LOWER($1) AND is_active = TRUE`,
		input.Login,
	).Scan(&user.ID, &user.Login, &passwordHash, &user.Role, &clientID)

	if err != nil || !verifyPassword(input.Password, passwordHash) {
		http.Error(w, "Nieprawidlowy login lub haslo", http.StatusUnauthorized)
		return
	}

	if clientID.Valid {
		user.ClientID = &clientID.Int64
	}

	tokens, err := createSession(r.Context(), user, passwordHash)
	if err != nil {
		http.Error(w, "Nie mozna utworzyc sesji", http.StatusInternalServerError)
		return
	}

	_, _ = clientsDB.ExecContext(r.Context(),
		`UPDATE app_users SET last_login_at = NOW() WHERE id = $1`,
		user.ID,
	)

	writeJSON(w, http.StatusOK, tokens)
}

func refreshHandler(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		methodNotAllowed(w)
		return
	}

	var input RefreshRequest
	if err := decodeAuthJSON(w, r, &input); err != nil || input.RefreshToken == "" {
		http.Error(w, "Nieprawidlowy refresh token", http.StatusBadRequest)
		return
	}

	oldHash := hashToken(input.RefreshToken)
	tx, err := clientsDB.BeginTx(r.Context(), nil)
	if err != nil {
		http.Error(w, "Blad bazy danych", http.StatusInternalServerError)
		return
	}
	defer tx.Rollback()
	if _, err = tx.ExecContext(r.Context(), `LOCK TABLE app_users IN ROW EXCLUSIVE MODE`); err != nil {
		http.Error(w, "Blad bazy danych", 500)
		return
	}

	var user AuthUser
	var clientID sql.NullInt64

	err = tx.QueryRowContext(r.Context(),
		`SELECT u.id, u.login, u.role, u.client_id
		 FROM app_sessions s
		 JOIN app_users u ON u.id = s.user_id
		 WHERE s.refresh_token_hash = $1
		   AND s.revoked_at IS NULL
		   AND s.refresh_expires_at > NOW()
		   AND u.is_active = TRUE
		 FOR UPDATE OF s`,
		oldHash,
	).Scan(&user.ID, &user.Login, &user.Role, &clientID)

	if err != nil {
		http.Error(w, "Sesja wygasla lub jest nieprawidlowa", http.StatusUnauthorized)
		return
	}

	if clientID.Valid {
		user.ClientID = &clientID.Int64
	}

	_, err = tx.ExecContext(r.Context(),
		`UPDATE app_sessions SET revoked_at = NOW()
		 WHERE refresh_token_hash = $1 AND revoked_at IS NULL`,
		oldHash,
	)
	if err != nil {
		http.Error(w, "Nie mozna odswiezyc sesji", http.StatusInternalServerError)
		return
	}

	tokens, err := createSessionTx(r.Context(), tx, user)
	if err != nil {
		http.Error(w, "Nie mozna utworzyc nowej sesji", http.StatusInternalServerError)
		return
	}

	if err := tx.Commit(); err != nil {
		http.Error(w, "Nie mozna zapisac sesji", http.StatusInternalServerError)
		return
	}

	writeJSON(w, http.StatusOK, tokens)
}

func logoutHandler(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		methodNotAllowed(w)
		return
	}

	var input LogoutRequest
	if err := decodeAuthJSON(w, r, &input); err != nil || input.RefreshToken == "" {
		http.Error(w, "Refresh token jest wymagany", http.StatusBadRequest)
		return
	}

	_, err := clientsDB.ExecContext(r.Context(),
		`UPDATE app_sessions
		 SET revoked_at = NOW()
		 WHERE refresh_token_hash = $1 AND revoked_at IS NULL`,
		hashToken(input.RefreshToken),
	)
	if err != nil {
		http.Error(w, "Nie mozna zakonczyc sesji", http.StatusInternalServerError)
		return
	}

	writeJSON(w, http.StatusOK, map[string]string{"status": "logged_out"})
}

func meHandler(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		methodNotAllowed(w)
		return
	}

	user, ok := r.Context().Value(authContextKey{}).(AuthUser)
	if !ok {
		http.Error(w, "Brak sesji", http.StatusUnauthorized)
		return
	}

	writeJSON(w, http.StatusOK, user)
}

func authMiddleware(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		header := r.Header.Get("Authorization")
		if !strings.HasPrefix(header, "Bearer ") {
			http.Error(w, "Brak tokenu dostepowego", http.StatusUnauthorized)
			return
		}

		token := strings.TrimSpace(strings.TrimPrefix(header, "Bearer "))
		if token == "" {
			http.Error(w, "Nieprawidlowy token", http.StatusUnauthorized)
			return
		}

		var user AuthUser
		var clientID sql.NullInt64

		err := clientsDB.QueryRowContext(r.Context(),
			`SELECT u.id, u.login, u.role, u.client_id
			 FROM app_sessions s
			 JOIN app_users u ON u.id = s.user_id
			 WHERE s.access_token_hash = $1
			   AND s.revoked_at IS NULL
			   AND s.access_expires_at > NOW()
			   AND u.is_active = TRUE`,
			hashToken(token),
		).Scan(&user.ID, &user.Login, &user.Role, &clientID)

		if err != nil {
			http.Error(w, "Token wygasl lub jest nieprawidlowy", http.StatusUnauthorized)
			return
		}

		if clientID.Valid {
			user.ClientID = &clientID.Int64
		}

		ctx := context.WithValue(r.Context(), authContextKey{}, user)
		next.ServeHTTP(w, r.WithContext(ctx))
	})
}

func createSession(ctx context.Context, user AuthUser, verifiedHash string) (*TokenResponse, error) {
	tx, err := clientsDB.BeginTx(ctx, nil)
	if err != nil {
		return nil, err
	}
	defer tx.Rollback()
	if _, err = tx.ExecContext(ctx, `LOCK TABLE app_users IN ROW EXCLUSIVE MODE`); err != nil {
		return nil, err
	}
	var currentHash string
	if err = tx.QueryRowContext(ctx, `SELECT password_hash FROM app_users WHERE id=$1 AND is_active AND role=$2`, user.ID, user.Role).Scan(&currentHash); err != nil {
		return nil, err
	}
	if currentHash != verifiedHash {
		return nil, errors.New("credentials changed")
	}

	result, err := createSessionTx(ctx, tx, user)
	if err != nil {
		return nil, err
	}

	if err := tx.Commit(); err != nil {
		return nil, err
	}
	return result, nil
}

func createSessionTx(ctx context.Context, tx *sql.Tx, user AuthUser) (*TokenResponse, error) {
	accessToken, err := randomToken()
	if err != nil {
		return nil, err
	}

	refreshToken, err := randomToken()
	if err != nil {
		return nil, err
	}

	now := time.Now().UTC()
	accessExpiry := now.Add(accessTokenLifetime)
	refreshExpiry := now.Add(refreshTokenLifetime)

	_, err = tx.ExecContext(ctx,
		`INSERT INTO app_sessions
		 (user_id, access_token_hash, refresh_token_hash,
		  access_expires_at, refresh_expires_at)
		 VALUES ($1, $2, $3, $4, $5)`,
		user.ID,
		hashToken(accessToken),
		hashToken(refreshToken),
		accessExpiry,
		refreshExpiry,
	)
	if err != nil {
		return nil, err
	}

	return &TokenResponse{
		AccessToken:      accessToken,
		RefreshToken:     refreshToken,
		TokenType:        "Bearer",
		ExpiresIn:        int64(accessTokenLifetime.Seconds()),
		RefreshExpiresAt: refreshExpiry,
		User:             user,
	}, nil
}

func randomToken() (string, error) {
	raw := make([]byte, 32)
	if _, err := rand.Read(raw); err != nil {
		return "", err
	}
	return base64.RawURLEncoding.EncodeToString(raw), nil
}

func hashToken(token string) []byte {
	sum := sha256.Sum256([]byte(token))
	return sum[:]
}

func hashPassword(password string) (string, error) {
	if len(password) < 12 {
		return "", errors.New("haslo musi miec co najmniej 12 znakow")
	}

	salt := make([]byte, 16)
	if _, err := rand.Read(salt); err != nil {
		return "", err
	}

	hash := argon2.IDKey(
		[]byte(password),
		salt,
		argonIterations,
		argonMemory,
		argonParallelism,
		argonKeyLength,
	)

	return fmt.Sprintf("$argon2id$v=19$m=%d,t=%d,p=%d$%s$%s",
		argonMemory,
		argonIterations,
		argonParallelism,
		base64.RawStdEncoding.EncodeToString(salt),
		base64.RawStdEncoding.EncodeToString(hash),
	), nil
}

func verifyPassword(password, encoded string) bool {
	parts := strings.Split(encoded, "$")
	if len(parts) != 6 || parts[1] != "argon2id" || parts[2] != "v=19" {
		return false
	}

	var memory, iterations, parallelism uint32
	if _, err := fmt.Sscanf(parts[3], "m=%d,t=%d,p=%d",
		&memory, &iterations, &parallelism); err != nil {
		return false
	}

	if memory < 8*1024 || memory > 256*1024 ||
		iterations < 1 || iterations > 10 ||
		parallelism < 1 || parallelism > 8 {
		return false
	}

	salt, err := base64.RawStdEncoding.DecodeString(parts[4])
	if err != nil || len(salt) < 16 || len(salt) > 64 {
		return false
	}

	expected, err := base64.RawStdEncoding.DecodeString(parts[5])
	if err != nil || len(expected) != argonKeyLength {
		return false
	}

	actual := argon2.IDKey(
		[]byte(password),
		salt,
		iterations,
		memory,
		uint8(parallelism),
		uint32(len(expected)),
	)

	return subtle.ConstantTimeCompare(actual, expected) == 1
}

func decodeAuthJSON(w http.ResponseWriter, r *http.Request, target interface{}) error {
	r.Body = http.MaxBytesReader(w, r.Body, 16*1024)

	decoder := json.NewDecoder(r.Body)
	decoder.DisallowUnknownFields()

	if err := decoder.Decode(target); err != nil {
		return err
	}

	var extra interface{}
	if err := decoder.Decode(&extra); err != io.EOF {
		return errors.New("request musi zawierac jeden obiekt JSON")
	}

	return nil
}

// Pomocnicza funkcja do bezpiecznego odczytu identyfikatora klienta.
func parseClientID(value sql.NullInt64) *int64 {
	if !value.Valid {
		return nil
	}
	id := value.Int64
	return &id
}

var _ = strconv.IntSize

func createAdminUser(db *sql.DB) error {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Login administratora: ")
	login, err := reader.ReadString('\n')
	if err != nil {
		return err
	}
	login = strings.TrimSpace(login)
	if login == "" {
		return errors.New("login nie moze byc pusty")
	}

	fmt.Print("Haslo (minimum 12 znakow): ")
	password, err := term.ReadPassword(int(os.Stdin.Fd()))
	fmt.Println()
	if err != nil {
		return err
	}

	fmt.Print("Powtorz haslo: ")
	confirmation, err := term.ReadPassword(int(os.Stdin.Fd()))
	fmt.Println()
	if err != nil {
		return err
	}

	if subtle.ConstantTimeCompare(password, confirmation) != 1 {
		return errors.New("hasla nie sa identyczne")
	}

	passwordHash, err := hashPassword(string(password))
	if err != nil {
		return err
	}

	_, err = db.Exec(
		`INSERT INTO app_users(login, password_hash, role, client_id)
		 VALUES($1, $2, 'admin', NULL)`,
		login,
		passwordHash,
	)
	if err != nil {
		return fmt.Errorf("nie mozna utworzyc administratora: %w", err)
	}

	fmt.Println("Konto administratora zostalo utworzone.")
	return nil
}
