param(
    [Parameter(Mandatory = $true)][string]$AirTVAddress,
    [string]$BridgeAddress = '192.168.10.133',
    [int]$Port = 8098,
    [string]$CapturePath
)
$ErrorActionPreference = 'Stop'
Push-Location (Join-Path $PSScriptRoot 'airtv-plex-bridge')
try {
    if ($CapturePath) {
        $resolvedCapture = (Resolve-Path -LiteralPath $CapturePath).Path
        & bun src/cli.ts analyze-capture $resolvedCapture $AirTVAddress
        if ($LASTEXITCODE -ne 0) { throw 'Capture import failed.' }
    }
    if (-not (Test-Path -LiteralPath '.local\credentials.json')) {
        throw 'AirTV device credentials are needed. Import a capture of a successful Sling connection first.'
    }
    & bun src/cli.ts serve $AirTVAddress "http://${BridgeAddress}:$Port"
    if ($LASTEXITCODE -ne 0) { throw 'AirTV bridge stopped with an error.' }
} finally {
    Pop-Location
}
