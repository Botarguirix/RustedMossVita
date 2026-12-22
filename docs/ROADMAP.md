# Rusted Moss en PS Vita: estado

✅ visto en la Vita · 🟦 ejecutado en Vita3K · 🖥️ solo PC · ⬜ sin hacer. Primera prueba en una Vita real el 22-12-2026 (PCH-1001, 3.65).

## Hecho (22-12-2026)
- ✅ En la Vita: preparación del primer arranque, idiomas, menú en español, ranura vacía, dificultad, diálogo inicial y primera sala (`rm_start_0`), moviendo al personaje.
- ✅ Velocidad vista: menú 60 fps; `rm_start_0` unos 50–53 fps (lógica ~8 ms + dibujo ~11,5 ms); pantalla de ranuras 38 fps.
- ✅ Con los 153 `.ogg` copiados llega al menú a 60 fps, pero con el primer VPK el arranque tardaba unos minutos (ver abajo).
- ✅ Primer arranque: `data.win` abre en 10 s, shaders y texturas (87 s las texturas) en unos 5 minutos.
- 🖥️ Menú, ranuras, dificultad, diálogo y las dos primeras salas: andar, saltar, agarrarse, apuntar y disparar. Todo en español.
- 🖥️ Superficies, mezcla, vértices, texto, tiles, los 71 shaders, colisión por píxel, mando, ratón/táctil.
- 🖥️ Guardar y continuar partida (llamando a `save_game`; falta hacerlo desde un punto de guardado del juego).
- 🖥️ Sonido: el volcado de la mezcla tiene señal; nadie lo ha escuchado todavía.
- 🖥️ Recorrido de las 1374 salas, 5 pasos cada una, sin cierres. Quedan errores en salas de prueba y unos pocos en salas del juego (ver abajo).
- 🟦 Arranca, compila los 71 shaders (uno, MSDF, se omite: el juego no lo usa), prepara las texturas y llega a `rm_start_1`. **La imagen no se ha podido ver en el emulador**: las capturas salen negras.
- Memoria: las 27 páginas de textura ocupan 84 MiB en DXT5 (la 25 y la 26 van exactas). Se preparan en la consola la primera vez.

## Qué falta, en orden
1. ⬜ Oír el sonido en la consola.
1. 🖥️ Arranque lento: la causa era que Scribble agranda una `ds_grid` con cada letra y el motor la copiaba entera (no era la música). En el PC, hasta el menú: 3 s → menos de 1 s. ⬜ Medirlo en la Vita.
2. ⬜ Velocidad: llegar a 60 fps fijos (primera sala ~50, ranuras 38).
3. ⬜ Revisar los errores de `otile_switcher`, `otile_distorter_wall`, `obg_draw`, `otrap_gun_1` y `oboss_clone`: pueden venir de saltar de sala sin jugar, no está demostrado.
4. ⬜ Jugar más allá del principio: gancho, enemigos, jefes, mapa, pausa, tiendas.
5. ⬜ Icono y LiveArea propios.

## Consolas
Compartidas por turnos con otros ports. Pedir permiso al usuario y turno a la sesión que la tenga. Primera prueba hecha el 22-12-2026.

Pruebas: [TESTING.md](TESTING.md).
