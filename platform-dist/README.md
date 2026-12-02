# Platforma — Stage 72, dystrybucja RC

Czysta instalacja na działającym RKE2, bez przywracania danych ze starego klastra.
**Dwa publiczne entrypointy:** `install.sh` (serwer) i `desktop/install.ps1` (Windows). Python i manifesty w `manifests/` są wyłącznie wewnętrznymi częściami instalatora. Nie uruchamiaj ręcznie starych skryptów RBAC.

## 1. Założenia

- Działający RKE2, Kubernetes 1.36.x jako referencyjna wersja, IPv4, prywatny PodCIDR, Canal/Calico/Cilium z działającym NetworkPolicy, standardowe CoreDNS, Metrics API i snapshot-controller RKE2. Instalator nie zmienia konfiguracji RKE2, nie wyłącza Traefika i nie restartuje węzłów.
- Ubuntu na węzłach; SSH (klucze, zweryfikowane host keys, root albo sudo bez hasła) do wszystkich węzłów. Wpis `local` oznacza host, na którym uruchomiono skrypt. Instalator doinstaluje open-iscsi, cryptsetup, nfs-common i włączy wymagane moduły. Alternatywnie jawnie ustaw `HOSTS_ALREADY_PREPARED=true` i pustą listę SSH, jeśli wszystkie hosty są przygotowane. Nie wyłącza automatycznie multipathd.
- Domyślnie 3 węzły z trzema replikami Longhorn. Dyski VM zalecane >= 60 GiB i odpowiednia ilość wolnej pamięci (referencyjnie 4 vCPU i 8 GiB RAM na węzeł). Oprócz dwóch wolumenów infrastruktury instalator wymaga zapasu przydziałowego 8 GiB na węzeł. Repliki i rozmiary są konfigurowalne. Pojemność na przyszłe backupy/restore trzeba monitorować.
- Dwa wolne adresy IPv4 na właściwym segmencie L2, wyłączone z DHCP. Domena API musi być rozwiązywana przez LAN DNS lub hosts na adres administracyjny. Instalator nie zarządza routerem, DHCP, publicznym DNS ani NAT.
- Dostęp do Internetu w celu pobierania chartów i obrazów. Obraz `yoghlol/pracainz:1.1` musi być dostępny dla węzłów. Jeśli prywatny, `REGISTRY_CONFIG` wskazuje plik docker config JSON z działającym auth, nie tylko odwołaniem do zewnętrznego credential helpera. Obraz można wskazać przez digest zamiast tagu.
- To **RC**, a nie artefakt przetestowany na świeżym klastrze. Nie uruchamiaj na aktualnej działającej platformie. Installer odmawia nadpisania istniejących namespace'ów infrastruktury, a `state/` i ConfigMap `platform-installation` identyfikują rozpoczętą instalację.

## 2. Konfiguracja

Edytuj wyłącznie `platform.conf` (zaufany plik Bash). Przykładowe IP pochodzą z dotychczasowej sieci. Wpisz właściwe cele SSH i adresy. Klucze/haseł nie wpisuje się do pliku. Domyślne wartości są dobrane do poprzedniego testu, nie do każdej sieci.

Szczególne ustawienia:

- `API_RUNTIME_CONFIG=false` korzysta z istniejącego, wdrożonego obrazu 1.1. Ten obraz ma zaszytą domenę zastrzeżoną `api.twoja-domena.local` i harmonogram `0 0 * * *` / `720h`. Aby zmienić te trzy ustawienia, trzeba raz wydać obraz z nowych źródeł (sekcja 5), wskazać go w `API_IMAGE` oraz ustawić `API_RUNTIME_CONFIG=true`. Nie trzeba budować backendu przy każdej instalacji.
- `ACME_EMAIL=''` oznacza lokalny CA bez Let's Encrypt. Wpisanie poprawnego e-maila włącza dwa issuery z solverem HTTPRoute / ClusterIP. Publiczne wystawienie certyfikatu nadal wymaga prawdziwej domeny, DNS i dostępności portu 80. UI może oferować LE nawet gdy nie skonfigurowano issuerów.
- `APPARMOR_PROFILE_FILE` wskazuje dokładny profil z działającego klastra, SHA256 `501b4c585ddd74000e3f4fbc393e2d17abcfbd71b9b7068d5022b8940e8f897f`. Instalator ładuje go na wszystkich hostach oraz używa w PostgreSQL. Nie zastępuje globalnego profilu runtime. Pusta wartość oznacza normalny RuntimeDefault. Nie wyłączaj AppArmor ani Seccomp. Weryfikacja na nowych hostach pozostaje wymagana.
- `CLUSTER_SCHEMA_FILE` wskazuje oryginalny eksport DDL `admin_cluster` z PostgreSQL 17.12 (bez danych, właścicieli i grantów). Domyślny obraz PostgreSQL ustawiono na 17.12-alpine; klient psql musi obsługiwać polecenia `\restrict` i `\unrestrict`. Rejestr migracji używa jawnego schematu `public`, ponieważ eksport ustawia pusty search_path. Oryginalne migracje `admin_clients` 001–007 pozostają bez zmian.
- `DB_BACKUP_*`: lokalne dumpy PostgreSQL (oba DB, globalne role, TOC, SHA256) co 6 h domyślnie, timer systemd na hoście instalacyjnym. Pliki zawierają wrażliwe dane/hashe, mają ograniczone prawa; bez szyfrowania plików przez sam skrypt. Wskaż bezpieczny zewnętrzny/montowany katalog jeśli to możliwe, przechowuj zaszyfrowaną kopię poza klastrem. Nie jest to pełny Disaster Recovery.
- `LONGHORN_REPLICAS`, `LONGHORN_MIN_FREE_PERCENT`, `LONGHORN_RESERVED_PERCENT`, `LONGHORN_OVERPROVISION_PERCENT` kontrolują Longhorn. Nie zmniejszaj wartości bezpieczeństwa tylko po to, aby zmieścić backup.
- Wewnętrzne nazwy namespace, StorageClass, baz danych, Gateway i issuerów są kontraktem API i nie stanowią dowolnych opcji konfiguracyjnych. Ustawienia CNI, PodCIDR i polityki klienta zakładają prywatne IPv4. `CLUSTER_DOMAIN` domyślnie `cluster.local`.

Opcjonalny podgląd wygenerowanych manifestów, bez kontaktu z klastrem:

```bash
bash install.sh --render-only
```

Wymaga Python3 z PyYAML. Wygenerowane pliki znajdują się w `rendered-preview/`. Nie zawierają wygenerowanych haseł.

## 3. Instalacja serwerowa

Rozpakuj całą paczkę na węźle administracyjnym. Ustaw konfigurację, następnie:

```bash
sudo bash install.sh
```

Skrypt zapyta o potwierdzenie właściwego klastra, a po wdrożeniu API uruchomi jego interaktywną komendę `create-admin`. Wpisujesz login i dwa razy hasło minimum 12 znaków. Nie powstaje stałe hasło administratora w pliku.

Kolejność: sprawdzenie RKE2 i sieci -> hosty -> CLI Helm i Velero -> MetalLB (natywny L2, bez FRR) -> Envoy Gateway -> cert-manager -> oddzielny admin/public Gateway -> Longhorn + klucz szyfrujący -> SeaweedFS + Velero CSI/Kopia -> VPA (HPA przez RKE2 Metrics API) -> PostgreSQL -> migracje (rejestr SHA-256, transakcja) -> RBAC i CEL Stage 71 (poprawiony raw PUT dryRun) -> API i NetworkPolicy -> konto admina -> lokalny timer backupu -> weryfikacja HTTPS, synchronizacji i RBAC. Serwer generuje wszystkie hasła i klucze; nie kopiuje ich ze starej instalacji.

Jeżeli etap się nie powiedzie, nie usuwaj PVC ani Secretów. Po usunięciu przyczyny ponów ten sam `sudo bash install.sh` w tym samym katalogu i na tym samym klastrze. Skrypt zachowuje checkpointy, identyfikator klastra oraz hash konfiguracji i wybranych plików schematu/profilu. Nie zmieniaj tych plików w połowie instalacji bez świadomego przygotowania czystego środowiska. Nie usuwaj `state/` ani znacznika instalacji, aby obejść zabezpieczenia. Brak automatycznego uninstall/upgrade i migracji istniejącej platformy. Instalacja nie jest transakcją obejmującą cały klaster.

Gdy końcowe kontrole przejdą, `desktop/site/` będzie zawierał `platform.json`, `ca.crt` i `ca.cer` (tylko publiczny certyfikat, nie klucz prywatny). Zapisz SHA-256 wypisany przez instalator. Do dystrybucji desktopowej kopiuj wyłącznie te pliki, nie `state/`, kubeconfig ani backupy.

### Sprawdzenie po instalacji

```bash
kubectl -n admin-api get pods,pvc
kubectl -n envoy-gateway-system get gateway
kubectl -n velero get backupstoragelocations
kubectl -n admin-api logs deployment/admin-api-deployment --tail=80
systemctl list-timers platform-postgres-backup.timer
```

Końcowy instalator sprawdza realny HTTPS przez CA i wybrany admin IP, powstanie inwentaryzacji w `admin_cluster`, niepuste reguły automatycznego RBAC, zakaz odczytu Secrets z kube-system i eskalacji do cluster-admin. Nadal wykonaj test Qt: login, nowy klient bez skryptu RBAC, wdrożenie aplikacji, Publish Service dwa razy z tymi samymi parametrami i konflikt z innym RPS, backup i restore do odizolowanego namespace'u. Przykład WordPressa z wcześniejszego etapu jest w `examples/`; ma ustaloną nazwę klienta i wymaga profilu AppArmor oraz Secretu bazy.

`velero backup describe --details` z hosta może nie rozwiązywać wewnętrznego adresu S3. Nie wystawiaj z tego powodu SeaweedFS publicznie. Stan backupów i transferów sprawdzaj przez `kubectl get backups,datauploads,datadownloads -n velero`.

## 4. Aplikacja desktopowa — jedno wydanie na system operacyjny

### Raz, na komputerze deweloperskim (Windows)

Paczka nie zawiera gotowego EXE, Qt DLL ani Qt SDK. `desktop/src` to złożone źródła z ostatnich przekazanych wersji Qt (Stage 62C–69) plus wczytywanie konfiguracji i publicznego CA aplikacji. Jeśli posiadasz nowsze źródła, wykorzystaj swój aktualny projekt, przenosząc zmianę z `main.cpp` i `login.cpp`.

W terminalu z właściwym zestawem Qt6/C++ (MinGW albo MSVC) i Ninja:

```powershell
cd desktop
powershell -NoProfile -ExecutionPolicy Bypass -File .\install.ps1 -Build -QtPrefix 'C:\Qt\6.x.x\mingw_64'
```

Podstaw faktyczny katalog Qt, kompilator musi być w PATH. Można też zbudować w Qt Creator i użyć `cmake --install` albo `windeployqt --release` do zebrania DLL/pluginów. W trybie `-Build` skrypt wykonuje CMake configure, build i install do `payload/`. Budowanie jest czynnością wydawniczą, nie wymaganiem na komputerze użytkownika. Przy już zbudowanej starszej aplikacji skopiuj jej kompletne wydanie z bibliotekami do `payload/` i użyj później `-LegacyBinary` (korzysta z systemowej CA i QSettings).

Przygotuj dla użytkowników folder:

```
desktop/
  install.ps1
  payload/       # gotowa aplikacja oraz Qt DLL i plugins
  site/          # z konkretnej instalacji serwera
```

Dystrybuuj zaufanym kanałem, sprawdź odcisk SHA-256 CA względem serwera. Qt/C++ nie jest potrzebne na docelowych PC. Pliki z `src/` i `build/` nie są potrzebne.

### Na każdym komputerze Windows w LAN

Najlepiej utwórz raz lokalny rekord DNS `API_HOST -> ADMIN_IP` dla całej sieci. Następnie:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\install.ps1
```

Zmiana ExecutionPolicy dotyczy tylko uruchomionego procesu. Skrypt pyta o potwierdzenie odcisku CA, sprawdza DNS, kopiuje aplikację do `%LOCALAPPDATA%\Programs\KubernetesManager`, zapisuje URL w QSettings i tworzy skrót w menu Start. W nowym wydaniu Qt CA jest ładowany w aplikacji, bez wyłączania walidacji TLS i bez zmiany systemowego magazynu zaufania. Opcja `-AddHostsEntry` pozwala dopisać mapowanie do hosts po potwierdzeniu (wymaga administratora). `-TrustForBrowser` dodatkowo importuje CA do magazynu bieżącego użytkownika; `-LegacyBinary` robi to samo dla starego EXE. Nie ma haseł w konfiguracji klienta. Przy zmianie CA trzeba rozprowadzić nowy profil z potwierdzonym odciskiem.

### Inne systemy

Qt6 źródła są przenośne, lecz EXE i DLL Windows nie działają na Linux/macOS. Na dany system trzeba przygotować osobne wydanie Qt (`cmake -S src -B build ...`, `cmake --build build`, `cmake --install build --prefix payload`) z odpowiednimi zależnościami i pluginami TLS. Kopiuj folder `site/` obok pliku wykonywalnego (macOS: `.app/Contents/MacOS/`). Ustaw DNS w LAN. Nie dostarczono binarnego instalatora Linux/macOS ani gotowego Setup.exe.

## 5. Wydanie konfigurowalnego API (tylko raz)

Jeżeli chcesz zmieniać również `API_HOST`, harmonogram backupów i retencję, źródła `backend/` zawierają poprawki do odczytu `PLATFORM_ADMIN_HOST`, `PLATFORM_BACKUP_CRON`, `PLATFORM_BACKUP_TTL`. Bazowa funkcjonalność Stage 71 zachowana. Odtworzono źródła z dostępnych archiwów, ale nie otrzymano pełnego finalnego repozytorium i aktualnego `go.sum`. Przed wydaniem porównaj z własnym działającym backendem. Nie zastępuj wersji działającej w produkcji nieprzetestowaną rekonstrukcją.

Na komputerze deweloperskim z aktualnym Go, w katalogu backend:

```bash
go mod tidy
go test ./...
go vet ./...
go build ./cmd/server
```

Potem jednorazowo wydaj obraz (przykładowy tag, nie jest opublikowany przez tę paczkę):

```bash
docker build -f dockerfile -t yoghlol/pracainz:1.2 .
docker push yoghlol/pracainz:1.2
```

Dockerfile buduje źródła i uruchamia testy. Do dokładnej reprodukcji zachowaj zweryfikowany `go.sum` i finalny digest obrazu w repozytorium. Ustaw `API_IMAGE=yoghlol/pracainz:1.2`, `API_RUNTIME_CONFIG=true` i wybrane ustawienia w `platform.conf`. Każdy przyszły klaster pobierze obraz, nie będzie kompilował Go.

## 6. Status testów i świadome decyzje

- W paczce: właściwe migracje klientów 001–007, polityki Stage 24/48/71, corrected raw PUT test Stage 71, skrypty źródłowe, podgląd konfiguracji, klient Qt złożony z dostępnych plików, przykład WordPressa.
- Sprawdzono offline: składnię Bash i Python, generowanie YAML, wszystkie 22 pliki UI jako XML i 71 wskazań plików CMake, izolowane testy Go konfiguracji oraz walidacji domen. Nie wykonano pełnej kompilacji Qt/Go ani instalacji w prawdziwym RKE2. Zależności i chart values wymagają testu na świeżym klastrze.
- RC2: dokładny schemat `admin_cluster` i profil AppArmor zostały dostarczone i zastępują wcześniejsze rekonstrukcje. Sprawdzono integralność plików oraz składnię instalatora; nie wykonano migracji w działającym PostgreSQL ani instalacji w nowym RKE2. Nadal brakuje finalnego `go.sum` i binarnego wydania Qt.
- MetalLB wybrano w trybie natywnym L2, bez FRR, ponieważ platforma używa L2 i poprzednie testy ujawniły regresję sygnałów FRR. Pula nie przydziela adresów automatycznie innym LoadBalancerom. Dwa Gateway pozostają oddzielne. Publiczny Gateway startuje z HTTP i dołącza HTTPS listenery klientów w trakcie publikacji. Klucze generowane od nowa, dłuższa ważność lokalnego CA, brak wyłączenia ochrony PodSecurity.
- Dla zachowania zakresu pracy nie zmieniono szybkości Refresh ani prezentacji Eventów. Instalacja nie odtwarza poprzednich klientów, kont, danych, historii backupów, kluczy ani reguł publicznego DNS/NAT. Nie ma gwarancji odtworzenia całej platformy po utracie klastra bez zewnętrznego DR; SeaweedFS w tym samym klastrze i hostowe dumpy nie zastępują kopii poza nim.
- Referencje: https://docs.rke2.io/reference/server_config ; https://metallb.io/installation/ ; https://gateway.envoyproxy.io/v1.6/tasks/operations/customize-envoyproxy/ ; https://longhorn.io/docs/1.13.0/deploy/install/install-with-helm/ ; https://velero.io/docs/v1.19/csi-snapshot-data-movement/ ; https://doc.qt.io/qt-6/windows-deployment.html ; https://doc.qt.io/qt-6/qsslconfiguration.html .
