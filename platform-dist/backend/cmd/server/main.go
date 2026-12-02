package main

import (
	"context"
	"database/sql"
	"encoding/json"
	"fmt"
	"log"
	"net"
	"net/http"
	"net/url"
	"os"
	"os/signal"
	"syscall"
	"time"

	_ "github.com/lib/pq"
	"k8s.io/client-go/kubernetes"
	"k8s.io/client-go/rest"
)

var clientsDB, clusterDB *sql.DB
var kubeClient *kubernetes.Clientset

func openDatabase(name, user, passwordEnv string) (*sql.DB, error) {
	host := os.Getenv("POSTGRES_HOST")
	port := os.Getenv("POSTGRES_PORT")
	password := os.Getenv(passwordEnv)
	if host == "" || password == "" {
		return nil, fmt.Errorf("missing database configuration for %s", name)
	}
	if port == "" {
		port = "5432"
	}
	sslmode := os.Getenv("POSTGRES_SSLMODE")
	if sslmode == "" {
		sslmode = "disable"
	} // existing internal PostgreSQL deployment has no TLS configuration
	u := url.URL{Scheme: "postgres", Host: net.JoinHostPort(host, port), Path: "/" + name, User: url.UserPassword(user, password)}
	q := u.Query()
	q.Set("sslmode", sslmode)
	q.Set("connect_timeout", "5")
	u.RawQuery = q.Encode()
	db, err := sql.Open("postgres", u.String())
	if err != nil {
		return nil, fmt.Errorf("cannot configure database %s", name)
	}
	db.SetMaxOpenConns(10)
	db.SetMaxIdleConns(3)
	db.SetConnMaxLifetime(30 * time.Minute)
	ctx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()
	if err = db.PingContext(ctx); err != nil {
		db.Close()
		return nil, fmt.Errorf("cannot connect to database %s", name)
	}
	return db, nil
}

func writeJSON(w http.ResponseWriter, status int, value interface{}) {
	w.Header().Set("Content-Type", "application/json")
	w.Header().Set("Cache-Control", "no-store")
	w.WriteHeader(status)
	if err := json.NewEncoder(w).Encode(value); err != nil {
		log.Print("response encoding failed")
	}
}
func methodNotAllowed(w http.ResponseWriter) {
	http.Error(w, "Method not allowed", http.StatusMethodNotAllowed)
}

func adminOnly(next http.HandlerFunc) http.Handler {
	return authMiddleware(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if _, ok := requireClientAdmin(w, r); !ok {
			return
		}
		next(w, r)
	}))
}
func liveHandler(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		methodNotAllowed(w)
		return
	}
	writeJSON(w, 200, map[string]string{"status": "ok"})
}
func healthHandler(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		methodNotAllowed(w)
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 2*time.Second)
	defer cancel()
	if clientsDB.PingContext(ctx) != nil || clusterDB.PingContext(ctx) != nil {
		http.Error(w, "Database unavailable", 503)
		return
	}
	writeJSON(w, 200, map[string]string{"status": "ok"})
}
func disabledApply(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		methodNotAllowed(w)
		return
	}
	http.Error(w, "Direct resource apply disabled; controlled deployment required", http.StatusConflict)
}

func main() {
	var err error
	clientsDB, err = openDatabase("admin_clients", "admin_clients_user", "CLIENTS_DB_PASSWORD")
	if err != nil {
		log.Fatal(err)
	}
	defer clientsDB.Close()
	if len(os.Args) == 2 && os.Args[1] == "create-admin" {
		if err = createAdminUser(clientsDB); err != nil {
			log.Fatal("administrator creation failed")
		}
		return
	}
	if len(os.Args) != 1 {
		log.Fatal("unsupported command")
	}
	clusterDB, err = openDatabase("admin_cluster", "admin_cluster_user", "CLUSTER_DB_PASSWORD")
	if err != nil {
		log.Fatal(err)
	}
	defer clusterDB.Close()
	cfg, err := rest.InClusterConfig()
	if err != nil {
		log.Fatal("in-cluster configuration unavailable")
	}
	cfg.Timeout = 30 * time.Second
	manualConfig = cfg
	kubeClient, err = kubernetes.NewForConfig(cfg)
	if err != nil {
		log.Fatal("Kubernetes client initialization failed")
	}
	if os.Getenv("CLIENT_PROVISIONING_ENABLED") == "true" {
		k, e := NewProvisioningKube(cfg)
		if e != nil {
			log.Fatal("provisioning initialization failed")
		}
		p := &ClientProvisioner{DB: clientsDB, Kube: k}
		p.Publish = p.PublishGateway
		if os.Getenv("HELM_DEPLOYMENT_ENABLED") == "true" {
			if os.Getenv("HELM_ALLOWED_HOSTS") == "" {
				log.Fatal("Helm host allowlist required")
			}
			p.HelmClient, e = NewHelmIdentityFactory(cfg)
			if e != nil {
				log.Fatal("Helm identity initialization failed")
			}
		}
		clientProvisioner = p
	}
	mux := http.NewServeMux()
	mux.HandleFunc("/api/v1/live", liveHandler)
	mux.HandleFunc("/api/v1/health", healthHandler)
	mux.HandleFunc("/api/v1/auth/login", loginHandler)
	mux.HandleFunc("/api/v1/auth/refresh", refreshHandler)
	mux.HandleFunc("/api/v1/auth/logout", logoutHandler)
	mux.Handle("/api/v1/auth/me", authMiddleware(http.HandlerFunc(meHandler)))
	mux.Handle("/api/v1/admins", adminOnly(adminManagementHandler))
	mux.Handle("/api/v1/admins/", adminOnly(adminManagementHandler))
	mux.Handle("/api/v1/helm/preview", adminOnly(helmPreviewHandler))
	mux.Handle("/api/v1/clients", adminOnly(clientsHandler))
	mux.Handle("/api/v1/clients/", adminOnly(clientByIDHandler))
	mux.Handle("/api/v1/client-management", adminOnly(clientManagementHandler))
	mux.Handle("/api/v1/client-management/", adminOnly(clientManagementHandler))
	mux.Handle("/api/v1/client-namespaces", adminOnly(manualNamespacesHandler))
	mux.Handle("/api/v1/cluster/resources/apply", adminOnly(manualApplyHandler))
	go runClusterSyncLoop()
	srv := &http.Server{Addr: ":8080", Handler: mux, ReadHeaderTimeout: 5 * time.Second, ReadTimeout: 30 * time.Second, WriteTimeout: 16 * time.Minute, IdleTimeout: 60 * time.Second, MaxHeaderBytes: 32 << 10}
	ctx, stop := signal.NotifyContext(context.Background(), syscall.SIGTERM, os.Interrupt)
	defer stop()
	go cmRunRBACLoop(ctx)
	go func() {
		<-ctx.Done()
		shutdown, cancel := context.WithTimeout(context.Background(), 25*time.Second)
		defer cancel()
		_ = srv.Shutdown(shutdown)
	}()
	log.Print("admin API listening on :8080")
	if err = srv.ListenAndServe(); err != nil && err != http.ErrServerClosed {
		log.Fatal(err)
	}
}
