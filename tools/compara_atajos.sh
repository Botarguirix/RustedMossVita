#!/bin/bash
# comp.sh : cada atajo contra el codigo original, 6 tramos de salas a la vez
cd "$(dirname "$0")/.."; B='250=CRUZ:5,330=CRUZ:5,400=CRUZ:5,470=CRUZ:5,650=CRUZ:3*60/20,1900=R2:12*2000/23,1900=L:9*2000/31,1900=DER:40*500/90,1945=IZQ:40*500/90'
for t in ${TR:-100 345 700 961 1200 1330}; do RM_SALTA=1 RM_COMPARA=1 RM_HUELLA=100000000 T=70 L=0 H=1 bash tools/prueba.sh cm$t ${1:-4300} 100000000 --mando "$B" --pon 1 --recorrido 1900,${G:-60} --desde $t & done; wait
grep -h DISTINTO work/cm*.log | cut -c9- | sort | uniq -c | sort -rn | cut -c1-330 | head -20; grep -h 'compara\].*iguales' work/cm*.log | awk '{k=$3; for(i=1;i<=NF;i++){ if($i=="iguales") a[k]+=$(i+1); if($i=="cede") b[k]+=$(i+1);} } END{for(k in a) print a[k],b[k],substr(k,1,100)}' | sort -rn; grep -h 'compara\] distintas' work/cm*.log
