# Junta de TU copia de Steam lo que la consola necesita, en una carpeta "rustedmoss" lista para copiar a ux0:data/
# Uso: powershell -ExecutionPolicy Bypass -File preparar_datos.ps1 [-Juego carpeta\Mose] [-Destino carpeta]
param([string]$Juego = "", [string]$Destino = "")
$ErrorActionPreference = "Stop"
if (-not $Juego) {
    $steam = (Get-ItemProperty "HKCU:\Software\Valve\Steam" -ErrorAction SilentlyContinue).SteamPath
    if (-not $steam) { $steam = "C:\Program Files (x86)\Steam" }
    $bibliotecas = @($steam)
    $vdf = Join-Path $steam "steamapps\libraryfolders.vdf"
    if (Test-Path $vdf) { $bibliotecas += Select-String -Path $vdf -Pattern '"path"\s+"([^"]+)"' | ForEach-Object { $_.Matches[0].Groups[1].Value -replace '\\\\', '\' } }
    $Juego = $bibliotecas | ForEach-Object { Join-Path $_ "steamapps\common\Mose" } | Where-Object { Test-Path (Join-Path $_ "data.win") } | Select-Object -First 1
}
if (-not $Juego -or -not (Test-Path (Join-Path $Juego "data.win"))) { Write-Host "No encuentro el juego. Indica la carpeta: -Juego 'D:\...\steamapps\common\Mose'"; exit 1 }
if (-not $Destino) { $Destino = Join-Path $PSScriptRoot "rustedmoss" }
Write-Host "Juego: $Juego"
if ((Get-FileHash (Join-Path $Juego "data.win") -Algorithm SHA256).Hash -ne "84461215CF4B24421D86C4F6359E0F235703848F6E3D05B1F09026891306EC7B") {
    Write-Host "AVISO: tu data.win no es el de la version probada (build 21324001). Puede no funcionar."
}
New-Item -ItemType Directory -Force $Destino | Out-Null
foreach ($f in "data.win", "options.ini", "sdl2.txt", "controllertypes.csv", "controllerblacklist.csv", "snd_*.ogg") {
    if (-not (Test-Path (Join-Path $Juego $f))) { Write-Host "FALTA en tu copia: $f"; exit 1 }
    Copy-Item (Join-Path $Juego $f) $Destino -Force
}
foreach ($c in "languages", "fonts", "light_data", "rooms", "Fern_custom", "mods") {
    $o = Join-Path $Juego $c
    if (Test-Path $o) { Copy-Item $o $Destino -Recurse -Force } elseif ($c -ne "mods") { Write-Host "FALTA en tu copia: $c"; exit 1 }
}
if (Get-Command python -ErrorAction SilentlyContinue) {
    python -I (Join-Path $PSScriptRoot "logros_steam.py") (Join-Path $Destino "logros_nombres.txt")
    if ($LASTEXITCODE -ne 0) { Write-Host "Los nombres de los logros no se pudieron sacar (opcional)." }
} else { Write-Host "Sin Python: se omiten los nombres e iconos de los logros (opcional)." }
$mb = [int]((Get-ChildItem $Destino -Recurse -File | Measure-Object Length -Sum).Sum / 1MB)
Write-Host "Listo: $Destino ($mb MB). Copia esa carpeta a ux0:data/ de la Vita. No la compartas: es tu juego."
