# Rusted Moss en PS Vita: estado

✅ visto en la Vita · 🟦 ejecutado en Vita3K · 🖥️ solo PC · ⬜ sin hacer. **Nada se ha probado aún en una consola real.**

## Hecho (22-12-2026)
- 🖥️ Menú, ranuras, dificultad, diálogo y las dos primeras salas: andar, saltar, agarrarse, apuntar y disparar. Todo en español.
- 🖥️ Superficies, mezcla, vértices, texto, tiles, los 71 shaders, colisión por píxel, mando, ratón/táctil.
- 🖥️ Guardar y continuar partida (llamando a `save_game`; falta hacerlo desde un punto de guardado del juego).
- 🖥️ Sonido: el volcado de la mezcla tiene señal; nadie lo ha escuchado todavía.
- 🖥️ Recorrido de las 1374 salas, 5 pasos cada una, sin cierres. Quedan errores en salas de prueba y unos pocos en salas del juego (ver abajo).
- 🟦 Arranca, compila los 71 shaders (uno, MSDF, se omite: el juego no lo usa), prepara las texturas y llega a `rm_start_1`. **La imagen no se ha podido ver en el emulador**: las capturas salen negras.
- Memoria: las 27 páginas de textura ocupan 84 MiB en DXT5 (la 25 y la 26 van exactas). Se preparan en la consola la primera vez.

## Qué falta, en orden
1. ⬜ Ver la imagen y medir la velocidad en una Vita real.
2. ⬜ Velocidad: la lógica cuesta 1,1–1,3 ms por paso en el PC. En otros ports la Vita fue 20–30 veces más lenta, así que puede no llegar a 60 fps.
3. ⬜ Revisar los errores de `otile_switcher`, `otile_distorter_wall`, `obg_draw`, `otrap_gun_1` y `oboss_clone`: pueden venir de saltar de sala sin jugar, no está demostrado.
4. ⬜ Jugar más allá del principio: gancho, enemigos, jefes, mapa, pausa, tiendas.
5. ⬜ Icono y LiveArea propios.

## Consolas
Compartidas por turnos con otros ports. Pedir permiso al usuario y turno a la sesión que la tenga. Aún no se ha usado ninguna.

Pruebas: [TESTING.md](TESTING.md).
