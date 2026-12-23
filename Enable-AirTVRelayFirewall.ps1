param([Parameter(Mandatory=$true)][string]$SessionDirectory, [ValidateRange(60,3600)][int]$Seconds = 1200)
$ErrorActionPreference = 'Stop'
$relayDirectory = (Resolve-Path -LiteralPath $SessionDirectory).Path
$relayExecutable = 'C:\Users\ryan\AppData\Local\Programs\Python\Python313\pythonw.exe'
$ruleNames = @('Codex-AirTV-01a17408-TCP','Codex-AirTV-01a17408-UDP')
$createdRules = @()
try {
    if (Get-NetFirewallRule -Name $ruleNames -ErrorAction SilentlyContinue) {
        throw 'A rule from an earlier AirTV session exists; inspect it before retrying.'
    }
    $hotspotInterface = @(Get-NetIPAddress -AddressFamily IPv4 -IPAddress '192.168.137.1' -ErrorAction Stop)
    if ($hotspotInterface.Count -ne 1) { throw 'Expected one active hotspot interface at 192.168.137.1.' }
    foreach ($pair in @(@($ruleNames[0],'TCP',5401),@($ruleNames[1],'UDP',5004))) {
        New-NetFirewallRule -Name $pair[0] -DisplayName $pair[0] -Direction Inbound -Action Allow -Enabled True -Profile Any -Program $relayExecutable -InterfaceAlias $hotspotInterface[0].InterfaceAlias -LocalAddress '192.168.137.1' -RemoteAddress '192.168.137.0/24' -Protocol $pair[1] -LocalPort $pair[2] | Out-Null
        $createdRules += $pair[0]
    }
    @{ ready=$true; scope='Hotspot interface and subnet only'; expiresInSeconds=$Seconds } | ConvertTo-Json | Set-Content (Join-Path $relayDirectory 'firewall-ready.json')
    $firewallDeadline = (Get-Date).AddSeconds($Seconds)
    while ((Get-Date) -lt $firewallDeadline -and -not (Test-Path -LiteralPath (Join-Path $relayDirectory 'stop.flag')) -and -not (Test-Path -LiteralPath (Join-Path $relayDirectory 'hotspot-stopped.json'))) {
        Start-Sleep -Seconds 1
    }
} catch {
    @{ error=$_.Exception.Message } | ConvertTo-Json | Set-Content (Join-Path $relayDirectory 'firewall-error.json')
} finally {
    foreach ($ruleName in $createdRules) { Remove-NetFirewallRule -Name $ruleName -ErrorAction SilentlyContinue }
    @{ removedRules=$createdRules; stopped=(Get-Date).ToUniversalTime().ToString('o') } | ConvertTo-Json | Set-Content (Join-Path $relayDirectory 'firewall-stopped.json')
}
