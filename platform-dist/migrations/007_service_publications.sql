BEGIN;
CREATE TABLE client_service_publications (
    domain_id BIGINT PRIMARY KEY REFERENCES client_domains(id) ON DELETE CASCADE,
    publication_key TEXT NOT NULL UNIQUE CHECK (publication_key ~ '^[0-9a-f]{32}$'),
    namespace_uid TEXT NOT NULL CHECK (namespace_uid <> ''),
    service_uid TEXT NOT NULL CHECK (service_uid <> ''),
    rate_limit_rps INTEGER NOT NULL CHECK (rate_limit_rps > 0),
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
COMMIT;
