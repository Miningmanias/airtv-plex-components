$ErrorActionPreference = 'Stop'
$runDirectory = Join-Path $PSScriptRoot 'airtv-plex-bridge\.local\bridge-run'
$ruleNames = @('Codex-AirTV-01a17408-Bridge-TCP','Codex-AirTV-01a17408-Bridge-UDP')
$createdRules = @()
try {
    if (Get-NetFirewallRule -Name $ruleNames -ErrorAction SilentlyContinue) { throw 'Bridge firewall rules already exist; inspect them first.' }
    foreach ($pair in @(@($ruleNames[0],'TCP',8098),@($ruleNames[1],'UDP',65001))) {
        New-NetFirewallRule -Name $pair[0] -DisplayName $pair[0] -Direction Inbound -Action Allow -Profile Any -Enabled True -Program 'C:\ProgramData\chocolatey\bin\bun.exe' -InterfaceAlias 'Ethernet' -LocalAddress '192.168.10.133' -RemoteAddress '192.168.10.241' -Protocol $pair[1] -LocalPort $pair[2] | Out-Null
        $createdRules += $pair[0]
    }
    @{ ready=$true; remote='Plex NAS 192.168.10.241 only'; expiresInSeconds=3600 } | ConvertTo-Json | Set-Content (Join-Path $runDirectory 'firewall-ready.json')
    $deadline = (Get-Date).AddHours(1)
    while ((Get-Date) -lt $deadline -and -not (Test-Path -LiteralPath (Join-Path $runDirectory 'stop.flag'))) { Start-Sleep -Seconds 1 }
} catch {
    $_.Exception.Message | Set-Content (Join-Path $runDirectory 'firewall-error.txt')
} finally {
    foreach ($ruleName in $createdRules) { Remove-NetFirewallRule -Name $ruleName -ErrorAction SilentlyContinue }
    @{ removedRules=$createdRules; stopped=(Get-Date).ToUniversalTime().ToString('o') } | ConvertTo-Json | Set-Content (Join-Path $runDirectory 'firewall-stopped.json')
}
