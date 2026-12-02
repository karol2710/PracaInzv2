# AppArmor compatibility workaround

**Data wdrożenia:** 30.11.2026

## Środowisko

- Ubuntu 26.04.1 LTS
- Kernel 7.0.0-44-generic
- RKE2 v1.36.5+rke2r1
- Containerd 2.3.4-k3s1
- runc 1.4.3
- AppArmor 5.0.2

## Problem

Złożone etykiety AppArmor powodują problemy z komunikacją pomiędzy procesami kontenera. Zaobserwowano zawieszanie się gosu podczas uruchamiania PostgreSQL oraz odmowy dostarczania sygnałów w innych komponentach infrastruktury.

Test porównawczy kerneli 7.0.0-38 i 7.0.0-44 potwierdził zależność problemu od wersji kernela.

## Rozwiązanie tymczasowe

Profil platform-containerd-fixed, oparty na oryginalnym szablonie Containerd, uzupełniony o dwie reguły obsługujące złożone etykiety AppArmor dla operacji signal i ptrace.

Profil zainstalowano na mainnode, worka i workb.

Produkcyjny PostgreSQL wykorzystuje profil Localhost: platform-containerd-fixed.

## Weryfikacja

- Test gosu na wszystkich trzech węzłach.
- Inicjalizacja tymczasowej instancji PostgreSQL.
- Test zapisu i odczytu danych.
- Test CHECKPOINT oraz SIGHUP.
- Uruchomienie produkcyjnego PostgreSQL.
- Weryfikacja danych klientów i działania Admin API.
- Brak zarejestrowanych odmów dotyczących poprawionego profilu podczas testów.

## Odtwarzanie

Przed wdrożeniem StatefulSetu PostgreSQL należy zainstalować profil na wszystkich węzłach za pomocą install-apparmor-profile.sh.

## Ograniczenia

Rozwiązanie nie zastępuje domyślnego profilu RuntimeDefault. Nie wykonano jeszcze pełnego testu zgodności profilu z wariantem Containerd RKE2 ani testu automatycznego ładowania własnego profilu po restarcie hosta.

Po udostępnieniu oficjalnej poprawki RKE2 należy przetestować RuntimeDefault i docelowo wycofać lokalne obejście.