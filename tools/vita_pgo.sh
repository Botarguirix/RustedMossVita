#!/bin/bash
# VPK optimizado con medidas tomadas en la consola (+14 % medido). Ver docs/TESTING.md.
#   tools/vita_pgo.sh gen             -> build/pgov/musgo.vpk que, al acabar un recorrido, guarda pgo.bin
#   tools/vita_pgo.sh use pgo.bin     -> build/pgov/musgo.vpk optimizado
cd "$(dirname "$0")/.."; export VITASDK=${VITASDK:-C:/vitasdk}; export PATH="$VITASDK/bin:/c/vitasdk/bin:/c/msys64/ucrt64/bin:$PATH"
case "$1" in
  gen) ;;
  use) [ -f "$2" ] || { echo "falta pgo.bin"; exit 1; }; find build/pgov -name '*.gcda' -delete; arm-vita-eabi-gcov-tool merge-stream "$(cd "$(dirname "$2")" && pwd -W 2>/dev/null || pwd)/$(basename "$2")" || exit 1 ;;
  *) echo "uso: $0 gen | use pgo.bin"; exit 1 ;;
esac
cmake -S . -B build/pgov -G Ninja -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake" -DPGO=$1 && cmake --build build/pgov --clean-first && ls -la build/pgov/musgo.vpk
