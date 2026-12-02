[CmdletBinding()]
param(
    [switch]$Build,
    [string]$QtPrefix = '',
    [string]$Generator = 'Ninja',
    [switch]$LegacyBinary,
    [switch]$TrustForBrowser,
    [switch]$AddHostsEntry,
    [string]$InstallDir = (Join-Path $env:LOCALAPPDATA 'Programs\KubernetesManager')
)
$ErrorActionPreference = 'Stop'
$Root = $PSScriptRoot
$Payload = Join-Path $Root 'payload'
function Invoke-Checked([string]$Command, [string[]]$Arguments) {
    & $Command @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Command failed: $LASTEXITCODE" }
}
if ($Build) {
    # Developer workstation with Qt6 and the matching C++ compiler. No Qt SDK needed on target PCs.
    $cmakeArgs = @('-S', (Join-Path $Root 'src'), '-B', (Join-Path $Root 'build'), '-G', $Generator, '-DCMAKE_BUILD_TYPE=Release')
    if ($QtPrefix) { $cmakeArgs += "-DCMAKE_PREFIX_PATH=$QtPrefix" }
    Invoke-Checked 'cmake' $cmakeArgs
    Invoke-Checked 'cmake' @('--build', (Join-Path $Root 'build'), '--config', 'Release')
    Invoke-Checked 'cmake' @('--install', (Join-Path $Root 'build'), '--config', 'Release', '--prefix', $Payload)
    if (-not (Get-ChildItem -LiteralPath $Payload -Recurse -Filter 'appv3.exe' -File)) { throw 'Build did not create appv3.exe.' }
    Write-Host 'Payload ready. Distribute install.ps1 + payload + site to target PCs.'
    return
}
$site = Join-Path $Root 'site'
$configFile = Join-Path $site 'platform.json'
$ca = Join-Path $site 'ca.cer'
if (!(Test-Path -LiteralPath $configFile) -or !(Test-Path -LiteralPath $ca) -or !(Test-Path -LiteralPath (Join-Path $site 'ca.crt'))) { throw 'Missing site profile. Copy desktop/site from the installed platform.' }
$cfg = Get-Content -LiteralPath $configFile -Raw | ConvertFrom-Json
$uri = [Uri]$cfg.apiUrl
if (!$uri.IsAbsoluteUri -or $uri.Scheme -ne 'https' -or $uri.Host -ne $cfg.apiHost -or $uri.Port -ne 443 -or $uri.AbsolutePath -ne '/' -or $uri.UserInfo -or $uri.Query -or $uri.Fragment) { throw 'Invalid API URL.' }
$ip = [System.Net.IPAddress]::Parse([string]$cfg.adminIp)
if ($ip.AddressFamily -ne [System.Net.Sockets.AddressFamily]::InterNetwork) { throw 'Expected IPv4.' }
$sha = (Get-FileHash -LiteralPath $ca -Algorithm SHA256).Hash.ToLowerInvariant()
if ($sha -ne ([string]$cfg.caSha256).ToLowerInvariant()) { throw 'CA fingerprint mismatch.' }
$cert = [System.Security.Cryptography.X509Certificates.X509Certificate2]::new($ca)
if ($cert.NotAfter -le (Get-Date)) { throw 'Expired CA.' }
$exe = @(Get-ChildItem -LiteralPath $Payload -Recurse -Filter 'appv3.exe' -File)
if ($exe.Count -ne 1) { throw 'Missing or ambiguous executable. Build once on developer PC (install.ps1 -Build) or copy the existing complete Qt deployment into payload.' }
Write-Host "API: $($cfg.apiUrl) -> $ip"
Write-Host "CA SHA-256: $sha"
if ((Read-Host 'Compare the fingerprint with the server installer output. Confirm trusted source [YES]') -ne 'YES') { throw 'Installation cancelled.' }
function Get-ResolvedIPs {
    try { @([System.Net.Dns]::GetHostAddresses($uri.Host) | ForEach-Object { $_.IPAddressToString } | Sort-Object -Unique) } catch { @() }
}
$resolved = @(Get-ResolvedIPs)
if ($resolved.Count -ne 1 -or $resolved[0] -ne $ip.IPAddressToString) {
    if (!$AddHostsEntry) { throw "Configure LAN DNS ($($uri.Host) -> $ip), or run setup elevated with -AddHostsEntry." }
    $principal = [Security.Principal.WindowsPrincipal]::new([Security.Principal.WindowsIdentity]::GetCurrent())
    if (!$principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) { throw '-AddHostsEntry requires elevation as the same Windows user.' }
    $hosts = Join-Path $env:SystemRoot 'System32\drivers\etc\hosts'
    foreach ($line in Get-Content -LiteralPath $hosts) {
        $parts = @(($line -split '#',2)[0].Trim() -split '\s+' | Where-Object { $_ })
        if ($parts.Count -gt 1 -and $parts[1..($parts.Count-1)] -contains $uri.Host) {
            if ($parts[0] -ne $ip.IPAddressToString) { throw 'Conflicting hosts entry. Correct it manually; not overwritten.' }
        }
    }
    if ((Read-Host "Add $ip $($uri.Host) to hosts [YES]") -ne 'YES') { throw 'DNS setup cancelled.' }
    Copy-Item -LiteralPath $hosts -Destination "$hosts.platform-backup-$(Get-Date -Format yyyyMMddHHmmss)"
    Add-Content -LiteralPath $hosts -Encoding Ascii -Value "`r`n$ip`t$($uri.Host) # KubernetesManager"
    ipconfig /flushdns | Out-Null
    $resolved = @(Get-ResolvedIPs)
    if ($resolved.Count -ne 1 -or $resolved[0] -ne $ip.IPAddressToString) { throw 'DNS still not resolving to the administrative IP.' }
}
if ($LegacyBinary -or $TrustForBrowser) {
    Write-Host 'This adds the platform CA to the current Windows user trust store (not just the app).'
    if ((Read-Host 'Confirm CA trust for this user [YES]') -ne 'YES') { throw 'CA trust cancelled.' }
    Import-Certificate -FilePath $ca -CertStoreLocation 'Cert:\CurrentUser\Root' | Out-Null
}
# Copy complete windeployqt/CMake payload. Never copy passwords or kubeconfig.
New-Item -ItemType Directory -Force -Path $InstallDir | Out-Null
Copy-Item -Path (Join-Path $Payload '*') -Destination $InstallDir -Recurse -Force
$relative = $exe[0].FullName.Substring($Payload.Length).TrimStart('\')
$installedExe = Join-Path $InstallDir $relative
$exeDir = Split-Path -Parent $installedExe
$targetSite = Join-Path $exeDir 'site'
New-Item -ItemType Directory -Force -Path $targetSite | Out-Null
Copy-Item -LiteralPath $configFile, $ca, (Join-Path $site 'ca.crt') -Destination $targetSite -Force
# Compatible with already-built app and the new site profile loader.
$reg = 'HKCU:\Software\PracaInz\KubernetesManager\api'
New-Item -Path $reg -Force | Out-Null
New-ItemProperty -Path $reg -Name 'baseUrl' -Value $cfg.apiUrl -PropertyType String -Force | Out-Null
$shortcut = Join-Path ([Environment]::GetFolderPath('Programs')) 'Kubernetes Manager.lnk'
$shell = New-Object -ComObject WScript.Shell
$link = $shell.CreateShortcut($shortcut)
$link.TargetPath = $installedExe
$link.WorkingDirectory = $exeDir
$link.Save()
Write-Host "Installed: $installedExe"
Write-Host 'Start Kubernetes Manager from the Start menu and sign in.'
