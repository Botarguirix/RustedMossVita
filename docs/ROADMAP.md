# Rusted Moss en PS Vita: estado

✅ visto en la Vita · 🟦 ejecutado en Vita3K · 🖥️ solo PC · ⬜ sin hacer. Primera prueba en una Vita real el 22-12-2026 (PCH-1001, 3.65).

## Hecho (22-12-2026)
- ✅ En la Vita: preparación del primer arranque, idiomas, menú en español, ranura vacía, dificultad, diálogo inicial y primera sala (`rm_start_0`), moviendo al personaje.
- ✅ Velocidad vista: menú 60 fps; `rm_start_0` unos 50–53 fps (lógica ~8 ms + dibujo ~11,5 ms); pantalla de ranuras 38 fps.
- ✅ Con los 153 `.ogg` copiados llega al menú a 60 fps, con el sonido todavía sin escuchar.
- ✅ Arranque con todo ya preparado: menú a los 29 s (datos 10 s, texturas 8 s). Antes eran unos minutos: Scribble agranda una `ds_grid` con cada letra y el motor la copiaba entera.
- ✅ Primer arranque: `data.win` abre en 10 s, shaders y texturas (87 s las texturas) en unos 5 minutos (medido antes del arreglo de `ds_grid`).
- 🖥️ Menú, ranuras, dificultad, diálogo y las dos primeras salas: andar, saltar, agarrarse, apuntar y disparar. Todo en español.
- 🖥️ Superficies, mezcla, vértices, texto, tiles, los 71 shaders, colisión por píxel, mando, ratón/táctil.
- 🖥️ Guardar y continuar partida (llamando a `save_game`; falta hacerlo desde un punto de guardado del juego).
- 🖥️ Sonido: el volcado de la mezcla tiene señal; nadie lo ha escuchado todavía.
- 🖥️ Recorrido de las 1374 salas, 5 pasos cada una, sin cierres. Quedan errores en salas de prueba y unos pocos en salas del juego (ver abajo).
- 🟦 Arranca, compila los 71 shaders (uno, MSDF, se omite: el juego no lo usa), prepara las texturas y llega a `rm_start_1`. **La imagen no se ha podido ver en el emulador**: las capturas salen negras.
- Memoria: las 27 páginas de textura ocupan 84 MiB en DXT5 (la 25 y la 26 van exactas). Se preparan en la consola la primera vez.

## Qué falta, en orden
1. ⬜ Oír el sonido en la consola.
2. ⬜ Velocidad: mínimo 55 fps. Estimado desde el PC (1374 salas, 240 cuadros por sala): 467 llegarían, 518 quedarían en 30–55 y 389 por debajo de 30. Primera tanda de atajos hecha (vértices en memoria de la gráfica, matrices sin repetir, shader sin `discard`, LTO): 🖥️ compila y se ve igual; ⬜ sin medir en la Vita.
3. 🖥️ Recorrido de las 1374 salas con la jugadora saltando y disparando: arreglados los bloques de 108 salas `rext_`, el fondo de 159 salas, los fondos pintados del Templo (81 salas) y el menú de pausa. Los errores que quedan son de salas de desarrollo o del primer cuadro de la prueba. ⬜ Sin aclarar: `oboss_clone`.
   - 🖥️ Seis jefes aparecen, hablan y pelean; morir y volver funciona. ⬜ Gancho, guardado real, tiendas, finales y sonido sin probar.
4. ⬜ Jugar más allá del principio: gancho, enemigos, jefes, mapa, pausa, tiendas.
5. ⬜ Icono y LiveArea propios.

## Consolas
Compartidas por turnos con otros ports. Pedir permiso al usuario y turno a la sesión que la tenga. Primera prueba hecha el 22-12-2026.

Pruebas: [TESTING.md](TESTING.md).
