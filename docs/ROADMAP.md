# Rusted Moss en PS Vita: estado

✅ visto en la Vita · 🟦 visto en Vita3K · 🖥️ solo PC · ⬜ sin hacer. **Nada se ha probado aún en una consola real.**

## Hecho (22-12-2026)
- 🖥️ Lectura del `data.win` original: salas, objetos, sprites, tiles y las texturas BZ2+QOI (muestra: 4 salas).
- 🟦 VM de GameMaker 2.3: structs, métodos, `static`, `try/catch`. 🖥️ 548 de 548 scripts globales sin errores.
- 🟦 El arranque pasa solo de `rm_init` a `rm_menu`, con los textos cargados. 🖥️ 400 pasos en el menú sin errores.
- 🖥️ Lógica del menú: 0,47 ms por paso en el PC. No es una cifra de la Vita.

## Ahora mismo
**La pantalla del menú sale negra** (🖥️). La lógica corre, pero faltan las piezas con las que el juego dibuja.
Muchas funciones de vértices, shaders, superficies, mezcla y audio se aceptan sin hacer nada (lista en `runner/fn2.cpp`): «cero errores» no significa que se vea o suene.

## Qué falta, en orden
1. ⬜ Superficies, modos de mezcla y destinos de dibujo.
2. ⬜ Búferes de vértices y texto (Scribble), círculos, líneas y tiles cambiados por código (`tilemap_set`).
3. ⬜ Los 71 shaders, adaptados en la consola desde el original.
4. ⬜ Entrar en partida, controles, colisión por píxel (hoy solo cajas), eventos de colisión, teclado y fuera de sala.
5. ⬜ Guardado y carga completos.
6. ⬜ Sonido: `AUDO` y los OGG sueltos.
7. ⬜ Texturas en DXT5 con caché en `ux0:data/rustedmoss/cache/` (hoy RGBA, 16 MiB por página de 2048×2048, máximo 10 a la vez: no cabe en 112 MiB).
8. ⬜ Memoria: los structs con referencias circulares no se liberan.
9. ⬜ Velocidad en la Vita: medir, y si hace falta traducir el bytecode en la propia consola.
10. ⬜ Menú MODS con fuentes, icono y LiveArea propios.

## Consolas
Compartidas por turnos con otros ports (cuáles: en las notas locales, no aquí). Pedir permiso al usuario y turno a la sesión que la tenga. Aún no se ha usado ninguna.

## Pruebas
- PC: `build/pc/musgo data.win --sala N --pasos N --captura f.bmp`; el final del registro lista errores y funciones que faltan.
- Emulador: `tools/vita3k.ps1 build/vita/musgo.vpk RMSS00001 rustedmoss 60 -Datos <data.win>` (almacén aislado en `work/`).
- Formato: `tools/gmdis.py`. Su salida es código del juego: no se sube.
