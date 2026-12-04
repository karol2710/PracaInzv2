# Platforma Kubernetes Manager — instalator 4 vCPU, rewizja 2

Pakiet odtworzony z 177 przesłanych plików (jedna identyczna kopia `httprouteconfig.ui` została pominięta). Katalogi `backend/cmd/server`, `backend/templates`, `desktop/src`, `manifests`, `migrations` i `examples` odtworzono według zależności z Dockerfile, CMakeLists i install.sh. Nie jest to checkout całego repozytorium: nie dołączono brakującego folderu `rke2setup`, `go.sum`, binarnego payload Qt ani historycznych logów instalacji. Pliki Go i SQL pozostawiono bez zmian merytorycznych. Domyślna wersja API pozostaje `yoghlol/pracainz:1.1` zgodnie z dostarczonym `platform.conf`.

## 1. Odinstalowanie starej platformy

**OSTRZEŻENIE:** oba tryby usuwają dane klientów, PostgreSQL, PVC oraz kopie Velero składowane w lokalnym SeaweedFS. Nie uruchamiać na klastrze współdzielonym z innymi systemami. Najpierw zabezpieczyć dane poza klastrem. Katalog kopii logicznych PostgreSQL na hoście (`/var/backups/platform/postgresql` lub własny ustawiony w konfiguracji) nie jest usuwany. Pełny reset oznacza utratę dotychczasowego CA; klucze szyfrowania/CA potrzebne do odtworzenia starych danych należy zabezpieczyć oddzielnie. Nie kopiować ich do aplikacji desktopowej.

Rozpakuj nowy pakiet obok starej instalacji, np. w `/opt/platform-dist-new`. Zachowaj kopię oryginalnego `platform.conf` z rzeczywistymi adresami SSH wszystkich węzłów. Polecenia wykonaj z katalogu rozpakowanego pakietu:

```bash
chmod +x install.sh uninstall.sh manifests/cpu-profile.py manifests/cpu-audit.py
# Podgląd, niczego nie usuwa:
sudo bash uninstall.sh --full --config /sciezka/do/starej/platform.conf
# Wykonanie; wymagane wpisanie dokładnego tokenu USUN <UID klastra>:
sudo bash uninstall.sh --full --config /sciezka/do/starej/platform.conf --execute
```

Wariant `--full` najpierw zatrzymuje timer backupu i usuwa dedykowane workloady, następnie korzysta z oficjalnego `rke2-uninstall.sh` na węzłach oraz usuwa domyślną ścieżkę danych Longhorn `/var/lib/longhorn` tylko po sprawdzeniu montowań. Wymaga działającego API i poprawnej listy `NODE_SSH_TARGETS` ze STAREJ instalacji. Zdalne węzły muszą mieć działające SSH bez interaktywnego hasła i root lub `sudo -n`. Wykrywa zgodność UID klastra z lokalnym `state/identity`, jeśli jest obecny. Nie formatuje dysków, nie usuwa dowolnych reguł sieciowych ani katalogów innych aplikacji. Jeśli użyto własnego katalogu/dysku Longhorn albo niestandardowego katalogu danych RKE2, sprawdź go oddzielnie; skrypt nie zgaduje ścieżek.

Jeśli klaster jest uszkodzony i nie działa API, wykonaj poniższe polecenie **na każdym starym węźle osobno**, najpierw workery, na końcu serwer(y) RKE2. To świadomy tryb destrukcyjny offline:

```bash
sudo bash uninstall.sh --full --local-only
sudo bash uninstall.sh --full --local-only --execute
```

Jeżeli skrypt zatrzyma się na aktywnym montowaniu, nie wymuszaj usunięcia. Sprawdź `findmnt`, `lsblk`, stan iSCSI i mapowań szyfrowanych. Po bezpiecznym odłączeniu ponów. Jeżeli nie ma oficjalnego skryptu RKE2, ale wykryto pozostałości, skrypt odmówi niekontrolowanego `rm -rf`. Pakiety systemowe, Helm, Velero CLI oraz kopie na hoście pozostają.

### Alternatywa: pozostawienie RKE2

Na dedykowanym, działającym klastrze, z markerem `platform-installation`, można użyć trybu usunięcia platformy bez reinstalowania RKE2:

```bash
sudo bash uninstall.sh --platform-only --config /sciezka/do/starej/platform.conf
sudo bash uninstall.sh --platform-only --config /sciezka/do/starej/platform.conf --execute
```

Ten wariant korzysta z Helm uninstall, oficjalnego mechanizmu usunięcia Longhorn, upstream VPA i dokładnych nazw ról/polityk dostarczonej platformy. Nie usuwa współdzielonych standardowych CRD Gateway API, snapshot-controller i Metrics API RKE2. Zostawia hostowe dane Longhorn oraz pakiety hosta; może zatrzymać się na finalizerach i zależnościach CRD. Nie omija ich siłowo. Pełny reset jest bardziej przewidywalny do testowania świeżej instalacji. **Obydwa tryby destrukcyjne nie zostały uruchomione w środowisku testowym.**

Skrypt usuwa `state` i `desktop/site` tylko w katalogu rozpoznanym jako katalog platformy, w którym jest uruchamiany. Jeżeli używasz starego katalogu po wyczyszczeniu klastra, usuń z niego stary `state` i stary eksport CA dopiero po pomyślnym resecie. Nowy katalog rozpakowanego pakietu nie zawiera `state`, więc nie ma konfliktu starego UID.

## 2. Nowa instalacja

`install.sh` nadal zakłada gotowy klaster RKE2. Po `--full` zainstaluj go ponownie z dotychczasowych skryptów `rke2setup` (nie zostały przesłane), z Metrics API, CRD snapshot-controller i CNI obsługującym NetworkPolicy. Ta rewizja jest przeznaczona dla RKE2 1.36 z dostarczonym przez RKE2 Gateway API 1.6.x. Envoy Gateway przypięto do 1.10.0; instalator sprawdza istniejące CRD przed modyfikacją klastra, instaluje tylko CRD Envoy i nie obchodzi polityki safe-upgrades. Pozostałe wersje pozostawiono bez zmian. Zapewnij wystarczający RAM i dysk SSD, wolne adresy MetalLB poza DHCP, dostęp do rejestrów i zgodny kubeconfig. Profil jednowęzłowy to profil laboratoryjny, nie HA; Longhorn oficjalnie zaleca dla produkcji co najmniej trzy węzły po 4 vCPU.

Domyślnie `platform.conf` oznacza jeden węzeł, 4 vCPU i `LONGHORN_REPLICAS=1`. `platform-3nodes.conf` zachowuje trzy repliki danych oraz przykładowe `local root@worka root@workb` z oryginalnej konfiguracji. Wybierz właściwy plik, zweryfikuj IP i SSH. Nie używaj domyślnego profilu jednowęzłowego na trzech maszynach. `CPU_RESERVE_M=500` to minimalny zapas requestów na każdy schedulowalny węzeł, nie limit rzeczywistego zużycia.

```bash
sudo apt-get update
sudo apt-get install -y python3 python3-yaml curl openssl
chmod +x install.sh uninstall.sh manifests/cpu-profile.py manifests/cpu-audit.py
# Bez modyfikowania klastra:
bash install.sh --render-only platform.conf
# Testy offline:
python3 tests/test_offline.py
# Właściwa instalacja jednowęzłowa:
sudo bash install.sh platform.conf
# ALBO wariant 3 węzłów, po dostosowaniu SSH/IP:
# sudo bash install.sh platform-3nodes.conf
```

Instalator sprawdza istniejący klaster, konfigurację, stan, dostępne API i zależności. Jeśli etap nie powiedzie się, zachowuje Secrety, PVC i state. Nie kasuj `state` w celu wymuszenia ponowienia na tym samym częściowo zainstalowanym klastrze. Ponów z tym samym plikiem i niezmienionymi źródłami; hash kontroluje konfigurację, migracje i manifesty. Ten pakiet jest do świeżej instalacji. Nie nakładaj go na istniejący state ani nie zmieniaj ręcznie hash/markera. Jeśli testujesz ponowną instalację, najpierw użyj odpowiedniej procedury deinstalacji starej wersji po zabezpieczeniu danych i sprawdzeniu jej wyniku. Nie wykonuj deinstalacji tylko w celu zastosowania nowej paczki na działającym środowisku.

Nowy profil nadaje jawne requesty przed startem Helm workloads przez post-renderer (`manifests/cpu-profile.py`), w VPA przed uruchomieniem upstream skryptu, a w Longhorn dla dynamicznych CSI przez ustawienia natywne. Profil single: 8% request Instance Manager V1 (320m na 4000m), jeden Global Manager; profil multi: 12% i trzy Global Managery. V2 wyłączony, CSI po jednej replice w obu wariantach. W profilu single: API 100m, PostgreSQL 150m, oba proxy po 50m + 20m shutdown-manager, Envoy controller 50m, cert-manager/VPA/MetalLB po 25m na kontener, Velero 50m na serwer/node-agent, SeaweedFS 75m. Dla bazowego RKE2 1575m model z pomiaru użytkownika przewiduje 3190m łącznie i 810m wolnego CPU, nie jest to wynik ponownej instalacji. Preflight profilu single odrzuci za małą prognozowaną pojemność przed zapisaniem markera; końcowy audyt nadal wymaga rzeczywistego zapasu 500m. Dla Envoy ustawiono requesty proxy i shutdown-manager; dla Velero serwera, node-agent, data mover i maintenance jobs. Ustawienia pamięci zasadniczo zachowano, dla komponentów CSI i data mover nadano jawne requesty pamięci. Nie obniżano globalnie requestów klientów ani nie wymuszano zmian w RKE2. Nie wszystkie Helm hooki i przyszłe dynamiczne Pody są objęte post-rendererem, dlatego faktyczne wartości sprawdza audyt działającego klastra. Na końcu instalator wymaga co najmniej 500m wolnego allocatable CPU i braku nieprzydzielonych aktywnych Podów. Może się zatrzymać, jeśli rzeczywisty klaster nie mieści się w tym budżecie. Nie jest to gwarancja wydajności, liczby klientów ani braku OOM.

```bash
export PATH=/var/lib/rancher/rke2/bin:/usr/local/bin:$PATH
export KUBECONFIG=/etc/rancher/rke2/rke2.yaml
sudo env PATH="$PATH" KUBECONFIG="$KUBECONFIG" python3 manifests/cpu-audit.py
sudo env PATH="$PATH" KUBECONFIG="$KUBECONFIG" kubectl get pods -A -o wide
sudo env PATH="$PATH" KUBECONFIG="$KUBECONFIG" kubectl get events -A --field-selector type=Warning --sort-by=.lastTimestamp
```

Etap db-timer nie wykonuje wymuszonej kopii: uruchamia i sprawdza timer systemd, a pierwsza kopia następuje zgodnie z harmonogramem (Persistent=true może wyzwolić zaległe uruchomienie) lub po ręcznym `systemctl start --no-block platform-postgres-backup.service`. Usługa ma limit DB_BACKUP_TIMEOUT_SEC=900 sekund, a jej wynik można sprawdzić w `journalctl -u platform-postgres-backup.service`. Nie potwierdzono poprawności samego backupu na żywo. Publiczny CA otrzymuje 0644, katalog desktop/site 0755; nie zmieniono uprawnień state ani kluczy. Katalogi nadrzędne muszą pozwalać użytkownikowi SCP na przejście. Post-renderer otrzymuje chmod 0755 automatycznie po etapie tools, niezależnie od sposobu rozpakowania.

Pozostałe poprawki: sprawdzenie topologii przed markerem instalacji, szersza suma kontrolna stanu, dodatkowe oczekiwanie na CSI, startup probe i gotowość PostgreSQL na TCP (nie tymczasowy serwer inicjalizacji), sprawdzenie połączeń bazowych, walidacja nazwy migracji, potwierdzenie administratora, konfiguracja Velero przed instalacją oraz diagnostyka zdarzeń/PVC/CPU przy błędach. Nie usunięto Stage 71 ani AppArmor, szyfrowania dysku, NetworkPolicy czy ograniczeń RBAC. Nie stosować `kubectl apply -f manifests/` na całym katalogu: część plików to szablony i zależne etapy.

## 3. Tylko certyfikat na desktopie

Serwer generuje `desktop/site/ca.crt` (PEM) i `desktop/site/ca.cer` (DER). Oba zawierają ten sam publiczny CA, z administracyjnym IP w SAN. Certyfikat API zawiera IP SAN oraz dotychczasowy DNS SAN. Dedykowany `admin-gateway` akceptuje HTTPS bez wymaganego Host/SNI DNS; routing `/api` jest nadal przypisany wyłącznie do namespace `admin-api`. Publiczny gateway klienta pozostaje osobny. Instalator weryfikuje połączenie przez IP i przez dawną nazwę z `curl --cacert`; nie używa `-k`. Na komputerze musi być dostępna trasa sieciowa do IP MetalLB, ale nie jest potrzebna ręczna konfiguracja DNS ani pliku hosts. Domyślny adres administracyjny `192.168.0.202` pochodzi z dostarczonej konfiguracji, nie jest zahardkodowany w desktopie. Nowy CA po zmianie instalacji lub IP należy ponownie przekazać użytkownikowi. Stary CA bez IP SAN zachowuje fallback do dawnego DNS `api.twoja-domena.local` (w tym przypadku DNS jest konieczny).

### Budowanie aplikacji (stacja deweloperska Windows)

W terminalu z prawidłowym kompilatorem Qt 6/CMake/Ninja:

```powershell
cd desktop
.\install.ps1 -Build -QtPrefix 'C:\Qt\<wersja>\<kompilator>'
```

Podaj rzeczywistą ścieżkę Qt; gdy Qt jest już w CMAKE_PREFIX_PATH, parametr można pominąć. Zbudowany payload musi zawierać `appv3.exe`, biblioteki i plugin TLS. CMake linkuje Crypt32 na Windows. Znacznik `platform-cert-only.version` w payload zapobiega nieświadomemu użyciu starego pliku exe wymagającego profilu site. To nie jest podpis bezpieczeństwa binariów. Pakiet nie zawiera gotowego EXE.

### Instalacja na komputerze użytkownika

Rozprowadź `desktop/install.ps1` i cały wygenerowany `desktop/payload`. Z serwera przekazujesz tylko **jeden** plik publicznego CA (porównaj SHA-256 z wynikiem serwera). Warianty są alternatywne:

**A. Z pliku, bez zmieniania Windows Root:**

```powershell
.\install.ps1 -CertificatePath .\ca.cer
```

Możesz też po prostu umieścić `ca.crt`, `ca.cer` lub `ca.pem` obok pliku `appv3.exe` i uruchomić aplikację. Jeśli nie odnajdzie CA, otworzy wybór pliku i zapisze wybrany publiczny CA w katalogu danych bieżącego użytkownika. Nie potrzeba `platform.json`.

**B. Magazyn zaufanych certyfikatów bieżącego użytkownika Windows:**

```powershell
.\install.ps1 -CertificatePath .\ca.cer -TrustForUser
```

lub osobno:

```powershell
Import-Certificate -FilePath .\ca.cer -CertStoreLocation 'Cert:\CurrentUser\Root'
.\install.ps1
```

Import do Windows Root zwiększa zaufanie także innych aplikacji użytkownika. Jeżeli CA już jest zainstalowany, `install.ps1` nie potrzebuje pliku. Desktop odczytuje Windows Root przez CryptoAPI, filtruje root CA projektu, sprawdza datę ważności, Basic Constraints, SAN i w razie wielu pasujących certyfikatów pozwala wybrać odpowiedni (IP + fingerprint). Nie wysyła certyfikatu jako certyfikatu klienta. API nadal wymaga standardowego logowania. Nowy desktop nie używa starego adresu `api/baseUrl` z rejestru. Żadne żądanie nie wywołuje `ignoreSslErrors`; TLS ma `VerifyPeer`, wersję >=1.2 i wybrany CA. Połączenie administracyjne jest bez pośredniczącego proxy systemowego (założenie prywatnego LAN).

Przy zmianie CA usuń stare kopie tylko tego CA lub wybierz nową. Można uruchomić exe z `--choose-certificate`, aby wymusić wybór pliku. Jeżeli stary i nowy CA są w różnych źródłach, aplikacja poprosi o wybór przy uruchomieniu. Nie importuj kluczy prywatnych ani kubeconfigu.

## 4. Co zweryfikowano, a co pozostaje do sprawdzenia

`TESTY.txt`: 13 testów offline zakończonych powodzeniem, w tym Bash, render obu profili, profil CPU, model budżetu, preflight Gateway API, regresje instalatora, stage71, kolejność migracji, kompletność CMake/UI, dry-run uninstall oraz lokalny model TLS IP SAN. Nie wykonano pełnej instalacji tej rewizji, pobrania Helm Charts, server-side dry-run na rzeczywistym klastrze, deinstalacji z `--execute`, testów backup/restore ani połączenia Windows z Envoy. Backend i desktop pozostają bez zmian względem poprzedniej paczki. Skrypt uninstall.sh również nie został zmieniony w tej rewizji; wcześniejsze problemy sprzątania nie są uznane za rozwiązane. RKE2 1.36.6, Gateway API 1.6.3 i Envoy 1.10.0 to konfiguracja potwierdzona ręcznie w logach użytkownika, nie nowy test tej paczki.

Zalecane testy na docelowym środowisku: świeża instalacja aż do `state/finished.done`, `cpu-audit.py --strict`, pobranie i zweryfikowanie certyfikatu, Windows oba źródła CA oraz odrzucenie złego CA, logowanie i odświeżanie tokenu, provisioning, ręczne wdrożenie WordPress, Helm, backup i restore, usunięcie klienta, a dopiero później próba ponownego pełnego resetu.

Dokumentacja zewnętrzna użyta do potwierdzenia konfiguracji:
- RKE2 uninstall: https://docs.rke2.io/install/uninstall
- Longhorn 1.13 settings/Helm/uninstall: https://longhorn.io/docs/1.13.0/references/settings/ ; https://longhorn.io/docs/1.13.0/references/helm-values/ ; https://longhorn.io/docs/1.13.0/deploy/uninstall/
- Envoy Gateway 1.10: https://gateway.envoyproxy.io/v1.10/install/install-helm/
- Velero 1.19: https://velero.io/docs/v1.19/customize-installation/
- Qt 6 certificate APIs: https://doc.qt.io/qt-6/qsslcertificate.html ; https://doc.qt.io/qt-6/qsslcertificateextension.html
- Windows certificate stores: https://learn.microsoft.com/en-us/windows/win32/seccrypto/system-store-locations
