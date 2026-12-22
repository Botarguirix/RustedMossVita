#!/bin/bash
# Prueba corta en PC con capturas: prueba.sh NOMBRE PASOS CADA [opciones del runner]
cd "$(dirname "$0")/.."; export PATH=/c/msys64/ucrt64/bin:$PATH
D="${RM_DATOS:-C:/Program Files (x86)/Steam/steamapps/common/Mose/data.win}"; n=$1; p=$2; c=$3; shift 3; rm -f work/${n}_*.bmp
# cada prueba usa su carpeta de partidas; parte de work/base (idioma ya elegido) salvo SIGUE=1
export SDL_AUDIODRIVER=${SDL_AUDIODRIVER:-dummy} RM_PARTIDAS=work/partidas/$n; mkdir -p "$RM_PARTIDAS"; [ -n "$SIGUE" ] || { rm -f "$RM_PARTIDAS"/*; cp ${BASE:-work/base}/* "$RM_PARTIDAS"/ 2>/dev/null; }
timeout ${T:-55} ${EXE:-build/pc/musgo.exe} "$D" --pasos $p --captura work/$n --cada $c "$@" > work/$n.log 2>&1; echo "$n rc=$?"
grep -v 'Input\|Scribble' work/$n.log | cut -c1-230 | tail -${L:-45}
l=$(ls work/${n}_*.bmp 2>/dev/null | head -${H:-8} | tr '\n' ',' | sed 's/,$//'); [ -n "$l" ] && pwsh -NoProfile -File tools/hoja.ps1 work/$n.png "$l"
