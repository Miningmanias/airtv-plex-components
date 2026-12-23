param(
    [ValidateSet('Status','Start','Stop','Clients','Hold')][string]$Action = 'Status',
    [string]$SessionDirectory,
    [ValidateRange(60,3600)][int]$Seconds = 1200
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Runtime.WindowsRuntime
$null = [Windows.Networking.Connectivity.NetworkInformation,Windows.Networking.Connectivity,ContentType=WindowsRuntime]
$null = [Windows.Networking.NetworkOperators.NetworkOperatorTetheringManager,Windows.Networking.NetworkOperators,ContentType=WindowsRuntime]
$airProfile = [Windows.Networking.Connectivity.NetworkInformation]::GetInternetConnectionProfile()
if (-not $airProfile) { throw 'No active internet connection profile.' }
$capability = [Windows.Networking.NetworkOperators.NetworkOperatorTetheringManager]::GetTetheringCapabilityFromConnectionProfile($airProfile)
if ($capability.ToString() -ne 'Enabled') { throw "Hotspot unavailable: $capability" }
$manager = [Windows.Networking.NetworkOperators.NetworkOperatorTetheringManager]::CreateFromConnectionProfile($airProfile)
function Await-AirOperation($Operation) {
    $resultType = [Windows.Networking.NetworkOperators.NetworkOperatorTetheringOperationResult,Windows.Networking.NetworkOperators,ContentType=WindowsRuntime]
    $asTask = [System.WindowsRuntimeSystemExtensions].GetMethods() | Where-Object {
        $_.Name -eq 'AsTask' -and $_.IsGenericMethodDefinition -and $_.GetGenericArguments().Count -eq 1 -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation`1'
    } | Select-Object -First 1
    $task = $asTask.MakeGenericMethod($resultType).Invoke($null,@($Operation))
    if (-not $task.Wait(30000)) { throw 'Hotspot operation exceeded 30 seconds; check its status before retrying.' }
    $result = $task.Result
    if ($result.Status.ToString() -ne 'Success') { throw "Hotspot operation failed: $($result.Status); $($result.AdditionalErrorMessage)" }
}
function Await-AirAction($Operation) {
    $asTask = [System.WindowsRuntimeSystemExtensions].GetMethods() | Where-Object {
        $_.Name -eq 'AsTask' -and -not $_.IsGenericMethod -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncAction'
    } | Select-Object -First 1
    $task = $asTask.Invoke($null,@($Operation))
    if (-not $task.Wait(30000)) { throw 'Hotspot timeout setting exceeded 30 seconds.' }
}
function Start-AirSession {
    if ($manager.TetheringOperationalState.ToString() -ne 'Off') { throw 'An existing hotspot is active or transitioning; leaving it unchanged.' }
    $session = [Windows.Networking.NetworkOperators.NetworkOperatorTetheringSessionAccessPointConfiguration,Windows.Networking.NetworkOperators,ContentType=WindowsRuntime]::new()
    $session.Ssid = 'AirTV-Setup'
    $session.Passphrase = 'AirTV-Local-7429'
    $session.Band = [Windows.Networking.NetworkOperators.TetheringWiFiBand,Windows.Networking.NetworkOperators,ContentType=WindowsRuntime]::TwoPointFourGigahertz
    $session.AuthenticationKind = [Windows.Networking.NetworkOperators.TetheringWiFiAuthenticationKind,Windows.Networking.NetworkOperators,ContentType=WindowsRuntime]::Wpa2
    Await-AirOperation ($manager.StartTetheringAsync($session))
}
switch ($Action) {
    'Status' {
        [pscustomobject]@{ Capability=$capability.ToString(); State=$manager.TetheringOperationalState.ToString(); Clients=$manager.ClientCount; Profile=$airProfile.ProfileName; SSID=$manager.GetCurrentAccessPointConfiguration().Ssid; IdleTimeoutEnabled=[Windows.Networking.NetworkOperators.NetworkOperatorTetheringManager]::IsNoConnectionsTimeoutEnabled() } | ConvertTo-Json
    }
    'Start' {
        Start-AirSession
        [pscustomobject]@{ State=$manager.TetheringOperationalState.ToString(); SSID='AirTV-Setup'; TemporarySession=$true } | ConvertTo-Json
    }
    'Hold' {
        if (-not $SessionDirectory -or -not (Test-Path -LiteralPath $SessionDirectory -PathType Container)) { throw 'An existing session directory is required.' }
        if ($manager.TetheringOperationalState.ToString() -ne 'Off') { throw 'An existing hotspot is active or transitioning; leaving it unchanged.' }
        $wasTimeoutEnabled = [Windows.Networking.NetworkOperators.NetworkOperatorTetheringManager]::IsNoConnectionsTimeoutEnabled()
        $startedHere = $false
        $deadline = (Get-Date).AddSeconds($Seconds)
        @{ idleTimeoutWasEnabled=$wasTimeoutEnabled; deadline=$deadline.ToUniversalTime().ToString('o') } | ConvertTo-Json | Set-Content (Join-Path $SessionDirectory 'hotspot-original.json')
        try {
            if ($wasTimeoutEnabled) { Await-AirAction ([Windows.Networking.NetworkOperators.NetworkOperatorTetheringManager]::DisableNoConnectionsTimeoutAsync()) }
            Start-AirSession
            $startedHere = $true
            @{ ready=$true; ssid='AirTV-Setup'; band='2.4 GHz'; authentication='WPA2'; deadline=$deadline.ToUniversalTime().ToString('o') } | ConvertTo-Json | Set-Content (Join-Path $SessionDirectory 'hotspot-ready.json')
            while ((Get-Date) -lt $deadline -and -not (Test-Path -LiteralPath (Join-Path $SessionDirectory 'stop.flag'))) {
                @{ state=$manager.TetheringOperationalState.ToString(); clients=$manager.ClientCount; checked=(Get-Date).ToUniversalTime().ToString('o') } | ConvertTo-Json | Set-Content (Join-Path $SessionDirectory 'hotspot-status.json')
                if ($manager.TetheringOperationalState.ToString() -eq 'Off') { throw 'Windows stopped the temporary hotspot unexpectedly.' }
                Start-Sleep -Seconds 2
            }
        } catch {
            $_.Exception.Message | Set-Content (Join-Path $SessionDirectory 'hotspot-error.txt')
        } finally {
            try {
                if ($startedHere -and $manager.TetheringOperationalState.ToString() -eq 'On' -and $manager.GetCurrentAccessPointConfiguration().Ssid -eq 'AirTV-Setup') { Await-AirOperation ($manager.StopTetheringAsync()) }
            } finally {
                if ($wasTimeoutEnabled) { Await-AirAction ([Windows.Networking.NetworkOperators.NetworkOperatorTetheringManager]::EnableNoConnectionsTimeoutAsync()) }
                @{ stopped=(Get-Date).ToUniversalTime().ToString('o'); idleTimeoutEnabled=[Windows.Networking.NetworkOperators.NetworkOperatorTetheringManager]::IsNoConnectionsTimeoutEnabled() } | ConvertTo-Json | Set-Content (Join-Path $SessionDirectory 'hotspot-stopped.json')
            }
        }
    }
    'Stop' {
        if ($manager.TetheringOperationalState.ToString() -eq 'On' -and $manager.GetCurrentAccessPointConfiguration().Ssid -ne 'AirTV-Setup') { throw 'The active hotspot is not this task session; leaving it unchanged.' }
        if ($manager.TetheringOperationalState.ToString() -eq 'On') { Await-AirOperation ($manager.StopTetheringAsync()) }
        $manager.TetheringOperationalState.ToString()
    }
    'Clients' {
        @($manager.GetTetheringClients() | ForEach-Object { [pscustomobject]@{ MacAddress=$_.MacAddress; HostNames=@($_.HostNames | ForEach-Object { $_.DisplayName }) } }) | ConvertTo-Json
    }
}
