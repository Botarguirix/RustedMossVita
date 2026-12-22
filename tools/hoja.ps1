param([string]$Salida,[string[]]$Entradas)
# Une capturas BMP/PNG en una hoja de dos columnas
Add-Type -AssemblyName System.Drawing
$Entradas=$Entradas -split ','
$f=[math]::Ceiling($Entradas.Count/2); $o=New-Object Drawing.Bitmap 1200,(340*$f); $g=[Drawing.Graphics]::FromImage($o)
for($i=0;$i -lt $Entradas.Count;$i++){ $b=[Drawing.Image]::FromFile((Resolve-Path $Entradas[$i])); $g.DrawImage($b,($i%2)*600,[math]::Floor($i/2)*340,600,340); $b.Dispose() }
$o.Save((Join-Path (Get-Location) $Salida),[Drawing.Imaging.ImageFormat]::Png)
