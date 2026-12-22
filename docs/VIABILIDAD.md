# Viabilidad: Rusted Moss en PS Vita

| Dato | Valor |
|---|---|
| Tienda, App ID, build | Steam · 1772830 · 21324001 |
| `data.win` | 126 119 296 bytes · SHA-256 `84461215cf4b24421d86c4f6359e0f235703848f6e3d05b1f09026891306ec7b` |
| Motor | GameMaker 2.3+ (Studio 2022), **bytecode 17, no YYC** |
| Código | 8189 entradas (3749 raíz), 943 093 instrucciones |
| Contenido | 1374 salas, 828 objetos, 2146 sprites, 71 shaders, 523 sonidos |
| Texturas | 27 páginas BZ2+QOI, casi todas de 2048×2048: hasta ~410 MiB en RGBA y ~100 MiB en DXT5; el límite es 112 MiB de VRAM |
| Resolución | 444×250 → 960×544 |
| DLL | Steamworks, bloqueo del ratón y sustitución de shaders: se sustituyen por respuestas neutras |

## Caminos
| Camino | Trabajo | Riesgo |
|---|---|---|
| **Runner propio que lee los originales (elegido)** | Alto | Velocidad del intérprete, shaders y luces |
| Reutilizar el motor de Sea Salt | Medio | No tiene structs, métodos ni excepciones, y arrastra parches de otros juegos |
| Rehacer el juego desde cero | — | Descartado |

Con bytecode, el VPK no lleva nada del juego. Si la velocidad no alcanza, el paso siguiente es traducir en la propia consola (AOT), que tampoco reparte código del juego.
Reserva honesta: no hay todavía ninguna medida en una Vita, así que no se puede prometer 60 fps.
