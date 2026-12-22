#!/bin/bash
# Vita3K con registro y hoja de capturas: v3k.sh SEGUNDOS
cd "$(dirname "$0")/.."; A=work/vita3k/almacen/ux0/data/rustedmoss; rm -f $A/v3k_*.bmp work/v3k.png
pwsh -NoProfile -File tools/vita3k.ps1 -Vpk build/vita/musgo.vpk -TitleId RMSS00001 -Carpeta rustedmoss -Segundos $1 -Salida work/vita3k.png > work/v3.txt 2>&1
grep 'NO comp\|linea\|preparad\|tiempo\|error\|resumen\|falta\|cargadas' $A/registro.txt | cut -c1-260 | head -${L:-40}; tail -1 $A/registro.txt | cut -c1-200; grep '|C|\|TTY' work/vita3k/salida.log | tail -5 | cut -c1-220
l=$(ls $A/v3k_*.bmp 2>/dev/null | head -8 | tr '\n' ',' | sed 's/,$//'); [ -n "$l" ] && pwsh -NoProfile -File tools/hoja.ps1 work/v3k.png "$l"; true
