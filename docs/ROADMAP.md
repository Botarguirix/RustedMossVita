# Rusted Moss en PS Vita: estado

✅ visto en la Vita · 🟦 ejecutado en Vita3K · 🖥️ solo PC · ⬜ sin hacer. Primera prueba en una Vita real el 22-12-2026 (PCH-2000, 3.65).

## Hitos
| # | Hito | Estado | Se da por hecho cuando | Falta | Quién |
|---|---|---|---|---|---|
| 1 | Arranca y se puede jugar el principio | ✅ Vita | Menú y primera sala en la consola | Nada | — |
| 2 | Velocidad | 🔧 casi | 60 pasos por segundo en todo el juego, sin tirones propios del port | Jefes y salas sin medir; cambio de sala en las grandes; imágenes por debajo de 60 en las pesadas | IA |
| 3 | Partida completa de ida y vuelta | ✅ Vita | Guardar, continuar, morir y seguir, visto en la consola | Nada (probado en un punto de guardado; muerte forzada por la prueba) | — |
| 4 | Sonido | ⬜ | Música y efectos oídos en la consola | Escucharlo | usuario |
| 5 | Juego entero | ⬜ | Gancho, jefes, mapa, tiendas y finales probados en la consola | Jugar más allá del principio; tiendas y finales ni en PC | IA + usuario |
| 6 | Acabado | 🔧 | LiveArea propio, gatillos táctiles y aviso de logro vistos en la Vita | Reinstalar la burbuja y probar | IA + usuario |
| 7 | Publicar 1.0 | ⬜ | VPK solo con el motor, instrucciones y prueba desde cero en una consola limpia | Depende de 2 a 6 | IA + usuario |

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
- Logros: los 46, guardados en la carpeta de partidas. ✅ lista con nombres oficiales; 🖥️ aviso en pantalla. Nombres oficiales con `tools/logros_steam.py`. Comprobado forzando uno; ninguno se ha ganado jugando. 🖥️ Iconos oficiales en la lista y en el aviso (el aviso con icono no se ha visto todavía).
- ✅ «Logros» es una opción del menú principal y de la pausa (antes de salir); abre y cierra la lista en la .79. El aviso emergente sale arriba al centro (🖥️). El port inserta el texto en las listas del juego y pasa el caso «salir» del 5 al 6 en memoria; en modo speedrun la pausa no lo lleva.
- ✅ Probado y descartado (.75, 23-12, 71 salas): no dibujar la profundidad del paisaje, `obg_draw` ni las sombras de catacumbas no gana (50,4 → 49,9 imágenes por segundo). `obg_render_test` y la hierba no se pueden quitar: en las salas de fuera dibujan las paredes.
- ✅ Pantalla dibujada a 720×408 en la Vita (`PW`/`PH` en `comun/plat.h`; la consola la estira). Medido en la .75 el 23-12, 71 salas: de 50,4 a 52,5 imágenes por segundo y de 27 a 38 salas con 55 o más. Las salas más lentas casi no cambian (+1 a +3): su freno no está en la pasada final. ⬜ Falta que alguien vea la imagen en la consola. Probado sin ganancia: `vglSetupRenderTargetScenesNum(1,4)` (50,4 → 49,8).
- ✅ Recortes: mitad de partículas de adorno (MODS → Adornos) y dos funciones muy repetidas hechas en el motor. Con un perfil nuevo, la media en 17 salas pasa de 40,6 a 43,2 fps (33–55). El salto de dibujo se descartó: los jefes calculan vida y estados al dibujarse.
- ✅ Menú MODS (SELECT + START), abierto en la Vita sobre el menú principal; 🖥️ cambiar y guardar sus opciones: logros, iconos PS Vita/Xbox, zonas táctiles de los gatillos, FPS y mods del juego. El juego se queda parado detrás.
- Iconos de la Vita en «Vincular controles» (✅) y en las ayudas (🖥️), con dibujo propio para el panel trasero (L2/R2).
- 🖥️ Mods del propio juego (carpeta `mods`): el de ejemplo, orejas de conejo a los francotiradores, se ve en 3 salas sin avisos.
- Memoria: las 27 páginas de textura ocupan 84 MiB en DXT5 (la 25 y la 26 van exactas). Se preparan en la consola la primera vez.

- ✅ Atasco tras el segundo guardado: resuelto, confirmado por el usuario jugando en la consola. Esa sala, `rm_test_4_alt_3`, solo se pasa con el gancho, que estaba en el panel trasero. Ahora el gancho va en L y el salto en X (✅ visto en la .79; se cambia en MODS). Queda el vigilante `[vigia]` en `registro.txt`.
- ✅ La pantalla de datos de la partida iba a 3 cuadros por segundo en la consola: el juego llama a `file_exists` 7 veces por cuadro y se leía el archivo entero. Ahora se recuerda la respuesta: dibujo de 71 a 10 ms.

## Qué falta, en orden
1. ⬜ Oír el sonido en la consola.
2. ✅ Velocidad (.79, 23-12-2026): 71 salas a 59,9 pasos por segundo de media (antes 55,5) y 49 imágenes por segundo (antes 37). Las nueve más pesadas: 59,2 a 60,3. En las pesadas la imagen baja a 23–45 por segundo («Dibujo a la mitad», MODS). Los tirones de unos 200 ms son la pausa de impacto del propio juego (`scr_hitlag`, al recibir golpes o morir): visto en PC el 23-12; no se toca. Lo que sí queda es el cambio de sala: en la .79 tarda 0,2–0,5 s y en las salas `rext_` grandes 1,1–2,7 s (medido saltando de sala con el recorrido, sin mirar aún cruzando puertas). En las `rext_` lo gastaba un script del juego, `gml_Script_room_generator_alt`, que comparaba cada casilla contra unos 230 casos uno por uno. ✅ PC y Vita3K (23-12): el motor salta directo al caso (`runner/vm.cpp`, vale para cualquier `switch` largo): de 18 millones de instrucciones a 835.000; en Vita3K `rext_h35` pasa de 532 a 114 ms y `rext_a45` de 217 a 63 ms. ⬜ Medido en la .75 (abajo). Cada cuadro de más de 60 ms deja una línea `[tiron]` en `registro.txt`. Sin medir: jefes y las demás salas.
   - ✅ Qué cuesta en las salas lentas (.75, 23-12, 11 salas, apagando cosas una a una; base 35,3 y 35,2 imágenes por segundo). Fondo de `rext`/`revt`/`rvt` (`obg_render_test`): sin él, `revt_g4`, `revt_f1`, `revt_f2` y `rvt_c2` pasan de 31–34 a 48–60; pinta 1–2 millones de píxeles por cuadro en su superficie. Dibujarlo sin el efecto que recorta colores (`--quita plano:shd_downsample`, en PC casi igual a la vista) solo da de 2 a 4 más en esas salas. `ovoid_render`: sin él, `rm_catacombs_0_2`, `rm_catacombs_boss` y `rm_moss_top_hidden_3` pasan de 36–42 a 55–60 con pocos píxeles: falta ver qué parte es. Tinte final: como mucho +3,4 de media. Sin explicar: `rext_c70` (27), `rm_lake_under_17`, `rm_lake_under_11` y `rm_moss_6`. Nada recortado todavía.
   - 🔧 Dos abaratamientos sin cambio de imagen (.75, 23-12, 11 salas lentas; base 36,2 imágenes por segundo). Pintar las nubes del fondo solo donde mira la cámara (activado, `--sin fondo` lo apaga): 37,5 de media, de 1 a 4 más en `revt`/`rvt`/`rm_moss_6`; en PC idéntico y en fotos de la consola igual. Calcular una vez el efecto de vacío en lugar de cinco: 35,6, no gana (apagado; `--sin unvacio` lo enciende). ⬜ La pasada con los dos a la vez no terminó y la consola dejó de responder: causa sin aclarar.
   - ✅ La gráfica se maneja desde otro núcleo (`runner/gfx.cpp`): el juego apunta las órdenes del cuadro y otro hilo las ejecuta. El dibujo baja un 30 %. `gfx::calla()` antes de hablar directamente con la gráfica.
   - ✅ Un lote solo se corta si al dibujar cambia algo de verdad (sala 42: de 281 a 124 envíos).
   - 🔧 Atajos en `runner/atajos.cpp`: 15 scripts del juego (14 de los controles y el choque con muros) hechos en el motor. En PC, el código de 4 salas flojas baja de 1070 a unos 810 µs por paso. Comparados con el original en unos 5 millones de llamadas: 0 diferencias. En la .79 (17 salas) la lógica baja de 9,2 a 6,5 ms: 58,6 pasos por segundo de media, 12 salas a 60 y unas 40 imágenes por segundo (28–60). Por debajo de 60: `rrobin_alt_6` 46 (con un tirón de 122 ms), `rext_d12` 54, `rm_snow_4` 57, `rvt_a4` 58, `rlib_right_wing_07` 59. Ojo: el medidor viejo promediaba por imagen y con dibujo a la mitad daba menos de lo real (57,4 con el mismo motor), así que las cifras anteriores no se comparan directamente.
   - ✅ Cambio de sala (.75, PCH-1101, 23-12-2026, con los `switch` por tabla y medidas PGO nuevas): 68 salas distintas, de 826 a 213 ms de media; las 19 `rext_` de 1696 a 213 ms (la peor, de 3564 a 351 ms). Pasos (60) e imágenes (48) por segundo, sin cambios. La medida de antes era en la .79 (PCH-2000): la comparación es orientativa. Quedan picos de dibujo de 100 a 250 ms en algunas salas (`rm_sea_mid_0`, `rext_c02`, `rext_a45`, `rm_forest_branch_4_3`): son la pausa de impacto del juego; en el PC desaparecen al anularla (`lag_mult` = 0), comprobado el 23-12 en las cuatro salas.
   - ✅ Tinte a la resolución del juego (activado; `--lutbajo 0` lo apaga): el juego calculaba el color (`shd_lutmap`) a 960×544 sobre una imagen de 444×250, hasta tres veces por cuadro; ahora se calcula a 444×250 y se amplía. En PC sale idéntico byte a byte. Medido en la .75 (23-12, 71 salas, dos pasadas con y dos sin, mismo motor): imágenes por segundo de 47,7 a 50,5 de media; en las 40 salas que no llegaban a 50, de 41,2 a 44,5; cuadros de más de 25 ms de 186 a 122 por pasada. Pasos por segundo y lógica, sin cambios. Con foto en una sala pesada, se ve igual. Visto de paso: ~30 % de los triángulos de las salas pesadas cae fuera de cámara (sin tocar).
3. 🖥️ Recorrido de las 1374 salas con la jugadora saltando y disparando: arreglados los bloques de 108 salas `rext_`, el fondo de 159 salas, los fondos pintados del Templo (81 salas) y el menú de pausa. Los errores que quedan son de salas de desarrollo o del primer cuadro de la prueba. `oboss_clone` aclarado: ni él ni su objeto padre crean `walk_sound_played`, y su sala (`rm_desert_boss`) no está en el mapa del juego; parece contenido sin terminar, no un fallo del motor.
   - 🖥️ Seis jefes aparecen, hablan y pelean; morir y volver funciona. ⬜ Tiendas, finales y sonido sin probar.
   - 🖥️ 23-12, con mando automático: cruzar la primera puerta (`rm_start_0` → `rm_start_1`) y guardar en el punto de guardado (cruceta abajo: «Juego guardado», archivo escrito, menú de abalorios con cuadrado).
   - 🖥️ 23-12: guardar, cerrar, continuar y morir, en tres puntos de guardado (`rm_moss_3`, `rm_mount_3`, `rm_snow_0`). Al continuar vuelve al mismo sitio con la vida llena. Al morir sale la pantalla de muerte, recarga y reaparece en el punto de guardado. Que antes cargara la sala inicial era de la prueba: el salto de sala no movía la posición del mapa, que es lo que guarda el juego. Un golpe mortal con 5 o más de vida deja a 1: es regla del juego.
   - ✅ .75 (23-12): guardar en `rm_mount_3`, cerrar el juego, continuar y morir: vuelve al punto de guardado con 7 de vida y sale la pantalla de muerte, vista en fotos. La colocó la prueba y los golpes fueron forzados.
4. ⬜ Jugar más allá del principio: gancho, enemigos, jefes, mapa, pausa, tiendas.
5. ⬜ LiveArea propio: el paquete lo lleva, pero la consola enseña el genérico. La primera instalación no lo tenía; reinstalar encima, copiarlo a `ur0:appmeta` y reiniciar no bastó. Falta borrar la burbuja e instalar de nuevo (partidas y datos están aparte). ✅ Imagen de inicio. ⬜ Gatillos táctiles y aviso de logro en la Vita.

## Consolas
Compartidas por turnos con otros ports. Pedir permiso al usuario y turno a la sesión que la tenga. Primera prueba hecha el 22-12-2026.

Pruebas: [TESTING.md](TESTING.md).
