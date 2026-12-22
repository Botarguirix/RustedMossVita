#!/bin/bash
# Compila el VPK
cd "$(dirname "$0")/.."; export VITASDK=${VITASDK:-C:/vitasdk} PATH=/c/vitasdk/bin:/c/msys64/ucrt64/bin:$PATH
[ -f build/vita/build.ninja ] || cmake -S . -B build/vita -G Ninja -DVITA=ON; cmake --build build/vita --target all > work/bv.log 2>&1; r=$?; grep -E 'error|undefined' work/bv.log | cut -c1-300 | head -20; ls -la build/vita/musgo.vpk; exit $r
