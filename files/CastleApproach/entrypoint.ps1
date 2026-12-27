<#
  Hybrid container entrypoint (ContainerAdministrator).

  Starts and supervises three things:
    1. Kestrel: the net8.0 app (storefront APIs + arcade WebSocket) on 127.0.0.1:5000.
    2. IIS (via ServiceMonitor w3svc): the classic ASP.NET Framework root site that
       serves the storefront and is the NemesIIS target; it proxies /api + /ws to (1).
    3. The service-spawn guard: baselines service names and kills the container if a
       new service appears (Ed's persistence concern). See ops/service-guard.ps1.

  Runs as a privileged process distinct from the low-priv w3wp app-pool identity the
  exploit executes as, so a player cannot trivially stop it.
#>
$ErrorActionPreference = 'Continue'
$log = 'C:\nemetwiist-entrypoint.log'
function Log($m) { "$(Get-Date -Format o)  $m" | Tee-Object -FilePath $log -Append | Out-Null }

# 0. Resolve the /redeem upstream = the Windows HOST (the container's default gateway), where the
#    out-of-container redeem service listens (holds the coupon + turnstile secret). The container-NAT
#    gateway differs per host and per golden-image clone, so web.config's /redeem rule must be
#    rewritten to THIS boot's gateway. A stale/placeholder upstream makes same-origin /redeem (and
#    therefore challenge completion) hang, so this is done defensively: a first-boot write has been
#    observed NOT to persist on a freshly cloned Windows container, which leaves the dead placeholder
#    and a hanging /redeem. So we (a) retry at boot with read-back verification, and (b) re-assert the
#    upstream periodically from the supervision loop below, so a lost write self-corrects in ~30s.
#    (See docs/REDEEM-SELFHEAL-FIX.md.)
$script:RedeemPort = if ($env:REDEEM_PORT) { $env:REDEEM_PORT } else { '9100' }
$script:RedeemCfg  = 'C:\inetpub\wwwroot\web.config'
function Get-HostGateway {
  (Get-NetRoute -DestinationPrefix '0.0.0.0/0' -ErrorAction SilentlyContinue |
     Sort-Object RouteMetric | Select-Object -First 1).NextHop
}
# Rewrite the /redeem upstream to the current gateway. Idempotent: only writes on change, confirms the
# write by reading web.config back, and returns $true only when web.config points at the gateway.
# -quiet suppresses the success log for the periodic re-assert so steady state is not logged.
function Heal-RedeemUpstream([switch]$quiet) {
  $gw = Get-HostGateway
  if (-not $gw) { return $false }
  if (-not (Test-Path $script:RedeemCfg)) { return $false }
  $want = "http://${gw}:$($script:RedeemPort)/redeem"
  $raw  = Get-Content $script:RedeemCfg -Raw
  if ($raw -match [regex]::Escape($want)) { return $true }   # already correct -> no write
  $new = [regex]::Replace($raw, 'http://(?:__REDEEM_UPSTREAM__|\d{1,3}(?:\.\d{1,3}){3}:\d+)/redeem', $want)
  if ($new -eq $raw) { Log "WARN redeem self-heal: no upstream token in web.config"; return $false }
  try { Set-Content -Path $script:RedeemCfg -Value $new -Encoding UTF8 -ErrorAction Stop }
  catch { Log "WARN redeem self-heal write failed: $($_.Exception.Message)"; return $false }
  if ((Get-Content $script:RedeemCfg -Raw) -match [regex]::Escape($want)) {   # confirm it stuck
    if (-not $quiet) { Log "redeem upstream set to ${gw}:$($script:RedeemPort)" }
    return $true
  }
  Log "WARN redeem self-heal: write did not persist (gw=$gw)"
  return $false
}
# Boot: establish the upstream before IIS serves; retry while the clone's NAT networking settles.
$healed = $false
for ($i = 0; $i -lt 30; $i++) { if (Heal-RedeemUpstream) { $healed = $true; break }; Start-Sleep -Seconds 2 }
if (-not $healed) { Log "WARN redeem upstream not confirmed at boot; supervisor loop will keep retrying" }

# 1. Kestrel (net8.0 app) bound to loopback only; the classic site is the public edge.
$env:ASPNETCORE_URLS = 'http://127.0.0.1:5000'
$env:ASPNETCORE_ENVIRONMENT = 'Production'
$env:DOTNET_gcServer = '0'
if (-not $env:NEMETWIIST_DATA_DIR) { $env:NEMETWIIST_DATA_DIR = 'C:\app\App_Data' }
New-Item -ItemType Directory -Force -Path $env:NEMETWIIST_DATA_DIR | Out-Null
# WorkingDirectory sets the app's ContentRootPath so it resolves server\coupon.txt (and wwwroot).
$kestrel = Start-Process -FilePath 'dotnet' -ArgumentList 'C:\app\api\NemetwIISt.dll' -WorkingDirectory 'C:\app\api' -PassThru -NoNewWindow
Log "kestrel started pid=$($kestrel.Id) cwd=C:\app\api"

# 2. Let services settle, then baseline for the guard.
Start-Sleep -Seconds 20
$baseline = @{}
foreach ($s in Get-Service) { $baseline[$s.Name.ToLower()] = $true }
Log "guard baseline: $($baseline.Count) services"

# 3. IIS keepalive. Ensure W3SVC is actually up before attaching the monitor (avoids a
#    startup race where ServiceMonitor attaches early and exits as the pool first cycles).
try { Start-Service W3SVC -ErrorAction SilentlyContinue } catch {}
function Start-Monitor { Start-Process -FilePath 'C:\ServiceMonitor.exe' -ArgumentList 'w3svc' -PassThru -NoNewWindow }
$monitor = Start-Monitor
Log "servicemonitor started pid=$($monitor.Id)"
$monRestarts = 0
$MAX_MON_RESTARTS = 5
$healTick = 0

$POLL = 5
while ($true) {
  Start-Sleep -Seconds $POLL

  # Re-assert the /redeem upstream (~every 30s). No-op when web.config already points at the current
  # gateway; if a first-boot write was lost or the NAT gateway changed, this self-corrects it so
  # challenge completion never silently breaks. See docs/REDEEM-SELFHEAL-FIX.md.
  $healTick = ($healTick + 1) % 6
  if ($healTick -eq 0) { try { Heal-RedeemUpstream -quiet | Out-Null } catch { Log "WARN re-heal: $($_.Exception.Message)" } }

  # Guard first: a genuinely new service (persistence) kills the container regardless of monitor state.
  $new = @()
  foreach ($s in Get-Service) { if (-not $baseline.ContainsKey($s.Name.ToLower())) { $new += $s.Name } }
  if ($new.Count -gt 0) {
    Log "NEW SERVICE(S) DETECTED: $($new -join ', ') -- killing container"
    try { Stop-Service -Name W3SVC -Force -ErrorAction SilentlyContinue } catch {}
    try { Stop-Process -Id $monitor.Id -Force -ErrorAction SilentlyContinue } catch {}
    try { Stop-Process -Id $kestrel.Id -Force -ErrorAction SilentlyContinue } catch {}
    exit 42
  }

  if ($kestrel.HasExited) { Log "Kestrel exited ($($kestrel.ExitCode)); stopping"; exit 1 }

  # A transient ServiceMonitor/W3SVC exit restarts IIS rather than tearing down the player's instance.
  if ($monitor.HasExited) {
    if ($monRestarts -ge $MAX_MON_RESTARTS) {
      Log "ServiceMonitor exited ($($monitor.ExitCode)); restart budget exhausted; stopping"
      exit $monitor.ExitCode
    }
    $monRestarts++
    Log "ServiceMonitor exited ($($monitor.ExitCode)); restarting IIS + monitor ($monRestarts/$MAX_MON_RESTARTS)"
    try { Start-Service W3SVC -ErrorAction SilentlyContinue } catch {}
    $monitor = Start-Monitor
    Log "servicemonitor restarted pid=$($monitor.Id)"
  }
}
