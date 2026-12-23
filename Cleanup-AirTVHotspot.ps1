$ErrorActionPreference = 'Stop'
$sessionDirectory = Join-Path $PSScriptRoot 'airtv-plex-bridge\.local\hotspot-relay-2'
try {
    $ready = Get-Content -LiteralPath (Join-Path $sessionDirectory 'ready.json') -Raw | ConvertFrom-Json
    $deadline = [DateTimeOffset]::FromUnixTimeSeconds([long]$ready.started).AddSeconds([int]$ready.expires_in_seconds)
    while ([DateTimeOffset]::UtcNow -lt $deadline -and -not (Test-Path -LiteralPath (Join-Path $sessionDirectory 'stop.flag')) -and -not (Test-Path -LiteralPath (Join-Path $sessionDirectory 'stopped.json'))) {
        Start-Sleep -Seconds 1
    }
    & (Join-Path $PSScriptRoot 'Hotspot-AirTV.ps1') -Action Stop | Set-Content (Join-Path $sessionDirectory 'hotspot-stopped.txt')
} catch {
    $_.Exception.Message | Set-Content (Join-Path $sessionDirectory 'hotspot-cleanup-error.txt')
}
