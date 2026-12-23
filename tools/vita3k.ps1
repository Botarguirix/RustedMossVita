# Arranca un VPK en Vita3K con almacen y configuracion propios (work/vita3k), captura su ventana y lo cierra.
param([string]$Vpk,[string]$TitleId,[string]$Carpeta,[string]$Motor="Vulkan",[int]$Segundos=25,[string]$Salida='work/vita3k.png',[string]$Datos='',
 [string]$Emulador="$env:USERPROFILE/Downloads/Vita/windows-latest",[string]$Perfil="$env:APPDATA/Vita3K/Vita3K")
$raiz=(Get-Location).Path; $alm="$raiz/work/vita3k/almacen"
New-Item -ItemType Directory -Force "$alm/ux0/data/$Carpeta","$alm/ur0/data" | Out-Null
foreach($d in 'vs0','os0','sa0','pd0'){ if((Test-Path "$Perfil/$d") -and !(Test-Path "$alm/$d")){ Copy-Item "$Perfil/$d" $alm -Recurse } }
Copy-Item "$Perfil/ur0/data/libshacccg.suprx" "$alm/ur0/data/" -Force
$cfg=(Get-Content "$Emulador/config.yml" -Raw) -replace '(?m)^pref-path:.*$',"pref-path: $($alm -replace '/','\')\" -replace '(?m)^show-welcome:.*$','show-welcome: false' -replace '(?m)^discord-rich-presence:.*$','discord-rich-presence: false' -replace "(?m)^backend-renderer:.*`$","backend-renderer: $Motor"
# con mapeo de memoria este emulador se queda parado en el segundo cuadro
$cfg=$cfg -replace '(?m)^memory-mapping:.*$','memory-mapping: disabled' -replace '(?m)^disable-surface-sync:.*$','disable-surface-sync: false'
[IO.File]::WriteAllText("$raiz/work/vita3k/config.yml",$cfg)
if($Datos -and !(Test-Path "$alm/ux0/data/$Carpeta/data.win")){ Copy-Item $Datos "$alm/ux0/data/$Carpeta/data.win" }
Remove-Item "$alm/ux0/data/$Carpeta/registro.txt" -ErrorAction SilentlyContinue
# una cache de shaders vieja del emulador (de este titulo) lo cerraba al arrancar: se rehace cada vez
Remove-Item "$Emulador/cache/shaders/$TitleId" -Recurse -Force -ErrorAction SilentlyContinue
# y compilar en segundo plano con aviso en pantalla se apaga
$cfg2=(Get-Content "$raiz/work/vita3k/config.yml" -Raw) -replace '(?m)^async-pipeline-compilation:.*$','async-pipeline-compilation: false' -replace '(?m)^show-compile-shaders:.*$','show-compile-shaders: false' -replace '(?m)^validation-layer:.*$','validation-layer: false'
[IO.File]::WriteAllText("$raiz/work/vita3k/config.yml",$cfg2)
$p=Start-Process "$Emulador/Vita3K.exe" -PassThru -WorkingDirectory "$raiz/work/vita3k" -RedirectStandardOutput "$raiz/work/vita3k/salida.log" -RedirectStandardError "$raiz/work/vita3k/error.log" -ArgumentList @('--frontend','sdl','--load-config','--keep-config','--config-location',"`"$raiz/work/vita3k/config.yml`"","`"$raiz/$Vpk`"")
for($q=0;$q -lt $Segundos -and !$p.HasExited;$q++){ Start-Sleep 1 }
Add-Type -AssemblyName System.Drawing
Add-Type 'using System;using System.Runtime.InteropServices;public struct RR{public int l,t,r,b;}public class WW{[DllImport("user32.dll")]public static extern bool GetWindowRect(IntPtr h,out RR r);[DllImport("user32.dll")]public static extern bool PrintWindow(IntPtr h,IntPtr d,uint f);[DllImport("user32.dll")]public static extern bool SetWindowPos(IntPtr h,IntPtr a,int x,int y,int w,int c,uint f);}'
$p.Refresh(); "vivo: $(!$p.HasExited)  ventana: $($p.MainWindowTitle)"
if(!$p.HasExited -and $p.MainWindowHandle -ne 0){ $r=New-Object RR; [WW]::GetWindowRect($p.MainWindowHandle,[ref]$r)|Out-Null; $b=New-Object Drawing.Bitmap ($r.r-$r.l),($r.b-$r.t); $g=[Drawing.Graphics]::FromImage($b); [WW]::SetWindowPos($p.MainWindowHandle,[IntPtr](-1),0,0,0,0,3)|Out-Null; Start-Sleep -Milliseconds 600; $g.CopyFromScreen($r.l,$r.t,0,0,$b.Size); $b.Save("$raiz/$Salida") }
if(!$p.HasExited){ Stop-Process -Id $p.Id -Force }
Get-Content "$alm/ux0/data/$Carpeta/registro.txt" -ErrorAction SilentlyContinue | Select-Object -Last 40
