#!/bin/bash
# Instalar, abrir, pulsar y fotografiar en una orden. Ejemplo:
#   tools/vita_rapido.sh instala abre 'hasta:rm_menu' w12 cap:menu log:menu cierra
# VITA=79 elige la consola (configuracion ~/vita-agent-config-79 en WSL); VPK=ruta elige el paquete.
cd "$(dirname "$0")/.." || exit 1; w(){ MSYS_NO_PATHCONV=1 wsl.exe -d Ubuntu -- wslpath "$1" | tr -d '\r'; }
[ -n "$VPK" ] && VPK=$(w "$(cd "$(dirname "$VPK")" && pwd -W)/$(basename "$VPK")")
MSYS_NO_PATHCONV=1 exec wsl.exe -d Ubuntu -- env VITA="${VITA:-79}" VPK="$VPK" FORZAR="$FORZAR" python3 "$(w "$(pwd -W)/tools/vita_rapido.py")" "$@"
