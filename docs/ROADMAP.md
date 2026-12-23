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
- Logros: los 46, guardados en la carpeta de partidas. ✅ lista con nombres oficiales; 🖥️ aviso en pantalla. Nombres oficiales con `tools/logros_steam.py`. Comprobado forzando uno; ninguno se ha ganado jugando.
- ✅ «Logros» es una opción del menú principal y de la pausa (antes de salir); abre y cierra la lista en la .79. El aviso emergente sale arriba al centro (🖥️). El port inserta el texto en las listas del juego y pasa el caso «salir» del 5 al 6 en memoria; en modo speedrun la pausa no lo lleva.
- ✅ Recortes: mitad de partículas de adorno (MODS → Adornos) y dos funciones muy repetidas hechas en el motor. Con un perfil nuevo, la media en 17 salas pasa de 40,6 a 43,2 fps (33–55). El salto de dibujo se descartó: los jefes calculan vida y estados al dibujarse.
- ✅ Menú MODS (SELECT + START), abierto en la Vita sobre el menú principal; 🖥️ cambiar y guardar sus opciones: logros, iconos PS Vita/Xbox, zonas táctiles de los gatillos, FPS y mods del juego. El juego se queda parado detrás.
- Iconos de la Vita en «Vincular controles» (✅) y en las ayudas (🖥️), con dibujo propio para el panel trasero (L2/R2).
- 🖥️ Mods del propio juego (carpeta `mods`): el de ejemplo, orejas de conejo a los francotiradores, se ve en 3 salas sin avisos.
- Memoria: las 27 páginas de textura ocupan 84 MiB en DXT5 (la 25 y la 26 van exactas). Se preparan en la consola la primera vez.

- ✅ Atasco tras el segundo guardado: resuelto, confirmado por el usuario jugando en la consola. Esa sala, `rm_test_4_alt_3`, solo se pasa con el gancho, que estaba en el panel trasero. Ahora el gancho va en L y el salto en X (✅ visto en la .79; se cambia en MODS). Queda el vigilante `[vigia]` en `registro.txt`.
- ✅ La pantalla de datos de la partida iba a 3 cuadros por segundo en la consola: el juego llama a `file_exists` 7 veces por cuadro y se leía el archivo entero. Ahora se recuerda la respuesta: dibujo de 71 a 10 ms.

## Qué falta, en orden
1. ⬜ Oír el sonido en la consola.
2. ⬜ Velocidad: con el dibujo a la mitad (MODS, activado) la .79 da 55,0 pasos por segundo de media en 17 salas (47–59); la imagen baja a unos 30 cuando hace falta. Faltan `rlib_right_wing_07`, `rrobin_alt_6`, `rext_d12` y `rm_underhang_b11` (42–47). Bajar la resolución no ayuda: el límite es el procesador, no la gráfica.
   - 🔧 Atajos en `runner/atajos.cpp`: 15 scripts del juego (14 de los controles y el choque con muros) hechos en el motor. En PC, el código de 4 salas flojas baja de 1070 a unos 810 µs por paso. Comparados con el original en unos 5 millones de llamadas: 0 diferencias. En la .79 (17 salas) la lógica baja de 9,2 a 6,5 ms: 58,6 pasos por segundo de media, 12 salas a 60 y unas 40 imágenes por segundo (28–60). Por debajo de 60: `rrobin_alt_6` 46 (con un tirón de 122 ms), `rext_d12` 54, `rm_snow_4` 57, `rvt_a4` 58, `rlib_right_wing_07` 59. Ojo: el medidor viejo promediaba por imagen y con dibujo a la mitad daba menos de lo real (57,4 con el mismo motor), así que las cifras anteriores no se comparan directamente.
3. 🖥️ Recorrido de las 1374 salas con la jugadora saltando y disparando: arreglados los bloques de 108 salas `rext_`, el fondo de 159 salas, los fondos pintados del Templo (81 salas) y el menú de pausa. Los errores que quedan son de salas de desarrollo o del primer cuadro de la prueba. ⬜ Sin aclarar: `oboss_clone`.
   - 🖥️ Seis jefes aparecen, hablan y pelean; morir y volver funciona. ⬜ Gancho, guardado real, tiendas, finales y sonido sin probar.
4. ⬜ Jugar más allá del principio: gancho, enemigos, jefes, mapa, pausa, tiendas.
5. ⬜ LiveArea propio: el paquete lo lleva, pero la consola enseña el genérico. La primera instalación no lo tenía; reinstalar encima, copiarlo a `ur0:appmeta` y reiniciar no bastó. Falta borrar la burbuja e instalar de nuevo (partidas y datos están aparte). ✅ Imagen de inicio. ⬜ Gatillos táctiles y aviso de logro en la Vita.

## Consolas
Compartidas por turnos con otros ports. Pedir permiso al usuario y turno a la sesión que la tenga. Primera prueba hecha el 22-12-2026.

Pruebas: [TESTING.md](TESTING.md).
