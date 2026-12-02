Tu umieść gotowy release aplikacji (appv3.exe, Qt DLL, plugins, runtime).
Raz na komputerze deweloperskim: powershell -NoProfile -ExecutionPolicy Bypass -File .\install.ps1 -Build -QtPrefix 'C:\Qt\<wersja>\<kit>'
Nie trzeba Qt SDK na komputerze docelowym. Paczka źródłowa nie zawiera EXE.
