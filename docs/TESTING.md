# Cómo probar

- **PC:** `tools/prueba.sh NOMBRE PASOS CADA [opciones]` deja `work/NOMBRE.png` y `work/NOMBRE.log`. `RM_DXT=1` usa las texturas comprimidas como en la Vita.
- **Compilar el VPK:** `tools/vita.sh`.
- **Vita3K:** `tools/v3k.sh SEGUNDOS` (almacén aislado en `work/`). Necesita `memory-mapping: disabled`; con otro modo se paraba en el segundo cuadro. Si se cierra al arrancar, es la caché de shaders que el emulador guarda del juego (`cache/shaders/RMSS00001` en su carpeta): `tools/vita3k.ps1` ya la borra antes de cada prueba (arreglado el 23-12). La imagen sigue saliendo negra: vale para registro y tiempos, no para ver. Puede haber otro port usando Vita3K: mirar antes (`tasklist`) y no cerrarlo.
- **Opciones:** `--pasos`, `--sala`, `--captura`, `--cada`, `--mando "250=CRUZ:5"`, `--mira "obj.var"`, `--gira PASO,DESDE,HASTA,PASOS`, `--llama PASO,script`.
- **En la consola** las mismas opciones van en `ux0:data/rustedmoss/prueba.txt`, una palabra por línea. Sin ese archivo se juega normal.
- **Recorrido de salas:** `--recorrido PASO,CUADROS` (y `--desde i`): desde ese paso entra en cada sala, descarta 60 cuadros, mide y escribe una línea `[recorrido]`. Necesita estar ya dentro de una partida (con `--mando`).
- **Con la jugadora:** `--pon 1` la coloca junto a la primera puerta en cada sala del recorrido; `--pon 2`, en el punto de guardado. Cada sala escribe sus errores en líneas `[fallo]`. No empezar en salas de desarrollo: dejan objetos que ensucian las siguientes.
- **Comparar atajos:** `--sin vbo,uni,simple` apaga los atajos de dibujo; `--sin hilo` dibuja sin el segundo núcleo; `--mide 1` anota el tiempo de enviar a la gráfica; `--ventana N` elige cuántos pasos mide el perfil antes de `--pasos`.
- **Menú MODS:** `--mando "2000=SELECT:6,2000=START:6"` (dentro de una partida). El guion sigue contando mientras el menú está abierto.
- **Qué cuesta dibujar:** `--pix N` cuenta desde el paso N los píxeles por objeto y efecto (líneas `[pix]`). `--quita a,b` apaga efectos (`shd_…`), objetos o capas (`capa150`); `plano:shd_…` los dibuja sin ese efecto. Sirve para medir en la consola, no para jugar.
- **Tinte barato:** activado; `--lutbajo 0` lo apaga (en la consola, las dos líneas en `prueba.txt`). Comparar capturas con `RM_HUELLA=1`.
- **Aviso de logro:** `--llama 1880,steam_achievement_check`. Admite números y varias llamadas: `--llama "700,player_respawn,100;900,player_respawn,100"` mata a la jugadora.
- **Guardar y continuar:** `--pon 2 --recorrido 1900,5000 --salas 81` y pulsar `2100=ABA:8`; después, la misma prueba con `SIGUE=1` y sin recorrido. Saltar con `--gira` no vale: guarda la posición de la sala inicial.
- **En qué salas está un objeto:** `python -X utf8 -I tools/quien_sala.py data.win osave_point`.
- **Mods del juego:** copiar `mods/` a `work/partidas/NOMBRE/mods` con `mod_enabled = 1` y usar `SIGUE=1`. Salas con francotirador: 742, 745, 870.
- **Perfil:** `cmake -S . -B build/perf -G Ninja -DPERFIL=ON`.

## Optimizar con medidas de la consola
1. `tools/vita_pgo.sh gen`, instalar y correr un recorrido de salas (con movimiento y disparos). Al acabar escribe `ux0:data/rustedmoss/pgo.bin`.
2. Bajar `pgo.bin` y `tools/vita_pgo.sh use pgo.bin`. Repetir si cambia el motor. Las medidas no se suben al repositorio. El motor de medidas va sin LTO (enlazar tardaba más de 10 minutos). Con dos hilos los contadores no cuadran: se compila con `-fprofile-correction`. Rehacerlas tras pasar la gráfica a otro núcleo subió las peores salas de 58,9 a 59,7.

Medido en la .79 (17 salas, 22-12-2026): de 35,7 a 40,6 fps de media; lógica 12,9 → 11,0 ms, dibujo 14,9 → 13,4 ms. Se compila sin LTO porque con las medidas `lto1` de GCC 15 se cae. `libgcov` de VitaSDK no trae las medidas de valores: solo caminos.

## Comprobar los atajos

`bash tools/compara_atajos.sh` (PC, 1 minuto) recorre 6 tramos de salas con `RM_COMPARA=1`: cada atajo de `runner/atajos.cpp` se ejecuta también con el código original desde el mismo estado y se compara el resultado y lo escrito. Debe acabar con `distintas 0`; hay que pasarlo al añadir o cambiar un atajo. `cede` son las veces que el atajo deja el trabajo al original. `RM_SIN_CASOS=1` apaga el salto directo de los `switch` largos. `RM_NOATAJO=texto` deja fuera los que contengan ese texto; `RM_SIN_ATAJOS=1` los apaga. `tools/gmleg.py data.win SCRIPT` enseña un script del juego en texto legible.

## Instalar
1. Copiar a `ux0:data/rustedmoss/` el `data.win`, los `.ogg` y las carpetas del juego de Steam.
2. Instalar el VPK. Hace falta `ur0:data/libshacccg.suprx`.
3. El primer arranque tarda más: compila shaders y prepara texturas. Hay barra de progreso.

Registro: `ux0:data/rustedmoss/registro.txt`. Cada línea empieza con los segundos desde el arranque.

## Medición en la Vita .79 (PCH-2000, 22-12-2026)

17 salas, 120 cuadros por sala, con la jugadora puesta por la prueba. `--salas a,b,c` elige las salas.

- Rango: 28 a 44 FPS. Lógica 9–19 ms, dibujo 12–19 ms por cuadro. Ninguna llega a 55.
- El búfer de vértices mapeado en rueda **rompía el dibujo** (pantalla casi negra) y no daba velocidad: quitado.
- Sombreador simple y uniformes sin repetir: 1–3 % casi siempre; 9–14 % en una sala del Templo y otra de Catacumbas. Se quedan.
- La estimación del PC era optimista en las zonas fáciles y pesimista en Laboratorio, Templo y Tierra de las hadas.
- El recorrido no comprueba la imagen: mirar siempre una captura de la consola antes de dar por bueno un atajo de dibujo.
- Con recortes y perfil nuevo (binario sin la opción Logros): media 43,2 fps; `rm_temple_mid_0` 32,9 y `rvt_a4` 33,0 no mejoran.
- Logros desde menú principal y pausa: abrir y volver, vistos en la .79 con capturas. Aviso emergente y «Ir al menú» tras el cambio: solo PC.
- Dibujo a la mitad: en los cuadros no pintados solo corren los dibujos que escriben estado. 17 salas en la .79: 53,7 pasos por segundo (antes 43,2). En PC, gira completa con `RM_SALTA=1` y mismos tipos de error. Jefes: sin probar jugando.

## Probar en la consola con una orden

`tools/vita_rapido.sh instala abre 'hasta:tiempo. sala rm_menu' cap:menu log:menu cierra`: cambia el motor sin VitaShell, abre, espera mirando el registro, saca foto y baja el registro (en `work/fotos/`). Lista de pasos: `tools/vita_rapido.sh` sin argumentos.

- Usa vita-agent (guía `VITA_AGENT.md` de VitaComun4Claude). VitaCompanion es incompatible con él.
- `paquete` instala el VPK entero con `app install`; en la .79 falla con `0x80024302`, ahí la primera instalación es con VitaShell.
- El agente no puede pulsar L ni R en los juegos: usar `prueba:` con `--mando`.
- Reservar la consola antes. Si hay otra app abierta, se niega a seguir (`FORZAR=1`).

## Medición en la Vita .75 (PCH-1101, 23-12-2026)

Aplicación instalada a distancia con `vita-agent app install` (en la .79 ese paso falló). Los datos del juego se copiaron con `vita-agent fs upload`: unos 54 minutos para 473 MB en 326 archivos, casi todo por el coste fijo de cada archivo.

71 entradas de salas (68 distintas) contra la medida anterior de la .79: carga de sala 826 → 213 ms de media, pasos 60,1 → 60,0 por segundo, imágenes 48,6 → 47,9, peor cuadro medio 36,8 → 33,9 ms, sin fallos ni avisos del vigía. Bajan de 59 pasos: `rm_lake_under_11` (58,1) y `rm_lake_3` (58,7).
- **Capturas en la consola:** con la pantalla apagada fallan (`frame_unavailable`); poner `pantalla` antes en `tools/vita_rapido.sh`.
