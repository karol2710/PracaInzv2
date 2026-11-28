BEGIN;
ALTER TABLE client_domains DROP CONSTRAINT IF EXISTS client_domains_certificate_environment_check;
ALTER TABLE client_domains ADD CONSTRAINT client_domains_certificate_environment_check CHECK (certificate_environment IN ('production','staging','local'));
COMMIT;
