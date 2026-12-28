# Rusted Moss PSVITA

**`ULTRA IA VIBECODED!`** · [Español](#español) · [English](#english)

![Mapa de controles de PS Vita / PS Vita control map](docs/controls.png)

## Español
Motor propio para PS Vita (no es un emulador) que ejecuta el `data.win` **original** de *Rusted Moss*. Los datos salen de **tu copia de Steam**, tal cual y sin convertir nada en el PC.

**Versión 1.0** · Title ID `RMSS00001` · En la consola se juega el principio y se guarda y continúa la partida. **No se ha jugado entero**, y no están comprobados los jefes completos, las tiendas ni los finales. Las 626 salas se recorrieron sin cierres; antes de la última mejora de velocidad, 464 de 580 salas iban a 55 imágenes por segundo o más. Detalles en el [ROADMAP](docs/ROADMAP.md).

### 🤖 Proyecto 100 % "vibecoded"
Todo el código, las herramientas, las pruebas y la documentación los ha escrito una IA. El usuario dirige, prueba en la Vita real y da su opinión. Puede haber errores que nadie ha revisado a mano.

| Modelo de IA (con Claude Code) | Uso |
|---|---|
| **Claude Opus 5.6** (Anthropic) | Diseño, código, depuración en la Vita y documentación |
| **Claude Sonnet 5.6** (Anthropic) | Parte de las sesiones de trabajo |

### ⚠️ Aviso legal
- **Este proyecto no apoya, promueve ni facilita la piratería.** Hace falta **tu propia copia legal** de Steam. No pidas ni compartas archivos del juego.
- El repositorio **no incluye nada del juego**: ni código, gráficos, música, textos ni ejecutable. El VPK trae solo el motor y no funciona solo; su icono y sus imágenes de LiveArea sí muestran arte del juego, que es de sus autores.
- *Rusted Moss* pertenece a sus autores. Proyecto de aficionados, sin ánimo de lucro y sin relación con ellos, con Steam ni con Sony. Tener una copia no da permiso para redistribuirla.

### Versión de Steam necesaria
| Dato | Valor |
|---|---|
| App ID | 1772830 |
| Build probada | 21324001 |
| `data.win` | 126.119.296 bytes |
| SHA-256 | `84461215cf4b24421d86c4f6359e0f235703848f6e3d05b1f09026891306ec7b` |

```powershell
Get-FileHash "C:\Program Files (x86)\Steam\steamapps\common\Mose\data.win" -Algorithm SHA256
```

### Requisitos
- PS Vita con HENkaku o Ensō, VitaShell y `libshacccg.suprx` en `ur0:data/`.
- Unos 550 MB libres en `ux0:`.
- **Relojes:** el port pide 444 MHz de procesador y 222 MHz de gráficos. Subirlos más es decisión tuya: más calor y desgaste.

### Instalación
1. Descarga `RustedMossVita.vpk` de [Releases](https://github.com/Botarguirix/RustedMossVita/releases) e instálalo con VitaShell. En la consola aparece como «Rusted Moss».
2. Forma fácil (Windows): descarga `RustedMossVita-herramientas.zip`, ejecuta `PREPARAR.bat` y copia a `ux0:data/` la carpeta `rustedmoss` que crea. A mano: copia de `Steam/steamapps/common/Mose/` a `ux0:data/rustedmoss/`:
   - `data.win`, `options.ini`, `sdl2.txt`, `controllertypes.csv` y `controllerblacklist.csv`
   - todos los `snd_*.ogg` (sonido y música)
   - las carpetas `languages`, `fonts`, `light_data`, `rooms` y `Fern_custom`
3. Abre el juego. La primera vez tarda unos minutos, porque prepara los gráficos; después, alrededor de medio minuto.

Opcional:
- La carpeta `mods`, con los mods del propio juego.
- Los nombres e iconos oficiales de los logros: `python tools/logros_steam.py` (necesita Pillow) crea `logros_nombres.txt` y `logros_iconos.bin`. Cópialos a la misma carpeta.

**VPK personal (opcional).** El VPK de Releases ya funciona con tus datos. Si quieres tus propias imágenes de icono y LiveArea, pon `RustedMossVita.vpk` junto a las herramientas, tus PNG en una carpeta `imagenes` (`icon0.png` 128×128, `pic0.png` 960×544, `bg.png` 840×500, `startup.png` 280×158) y ejecuta `VPK_PERSONAL.bat` (Python y Pillow). Se detiene si tu `data.win` no es la versión admitida y deja `personal/RustedMossVita-personal.vpk`, con el mismo motor, sin atajos ni datos del juego. Desde el repositorio: `python tools/vpk_personal.py`, que deja el VPK en `build/personal/`.

Para actualizar, instala el VPK encima. Las partidas están en `ux0:data/rustedmoss/partidas`.

### Controles
| Botón | Acción |
|---|---|
| Cruceta o palanca izquierda | Mover |
| Palanca derecha | Apuntar |
| ✕ | Saltar |
| L | Lanzar y soltar el gancho |
| R | Disparar |
| □ | Usar; guardar en un punto de guardado (también cruceta abajo) |
| △ | Curarse |
| ○ | Elegir arma |
| Panel trasero, arriba a la izquierda | Granada |
| Pantalla táctil | Hace de ratón |
| SELECT / START | Mapa / Pausa |
| SELECT + START | Menú MODS |

El juego de PC salta con L y lanza el gancho con R2, que la Vita no tiene. Aquí se cambian, y en MODS se vuelve al reparto original. Las demás teclas se cambian en «Vincular teclas». La imagen se regenera con `python -I tools/make_controls.py vX.Y.Z-alpha`.

### Menús MODS y Logros
Están en el menú principal y en la pausa, con el estilo del juego.
- **Logros:** los 46 del juego, guardados en la consola y con aviso al ganarlos. No se envían a Steam.
- **Velocidad:** adornos reducidos, dibujo a la mitad y fondo de las catacumbas. Los tres se pueden cambiar.
- **Otros:** iconos de botones, zonas táctiles de los gatillos, FPS, reparto del gancho y mods del juego.

### Compilar
```bash
# PC (MSYS2 UCRT64, SDL2, bzip2)
cmake -S . -B build/pc -G Ninja && ninja -C build/pc
# Vita (VitaSDK, vitaGL): crea musgo.vpk
cmake -S . -B build/vita -G Ninja -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake && ninja -C build/vita
```
Probar en PC: `build/pc/musgo "<ruta>/data.win" [--sala N] [--pasos N] [--captura f.bmp]`. El resto, en [TESTING](docs/TESTING.md).

### Créditos
*Rusted Moss* es de sus autores. Hecho con [VitaSDK](https://vitasdk.org), [vitaGL](https://github.com/Rinnegatamante/vitaGL), vitaShaRK, mathneon, libpng, zlib, bzip2 y libvorbis/libogg; SDL2 en PC. Lo propio de este repositorio tiene licencia [MIT](docs/LICENCIA.md).

### Documentación
[Estado y medidas](docs/ROADMAP.md) · [Pruebas](docs/TESTING.md) · [Publicar](docs/PUBLICAR.md) · [Viabilidad](docs/VIABILIDAD.md) · [Licencia](docs/LICENCIA.md)

## English
A custom PS Vita engine (not an emulator) that runs the **original** `data.win` of *Rusted Moss* from **your own Steam copy**, with no conversion on the PC.

**Version 1.0** · Title ID `RMSS00001` · The opening is playable on real hardware, and saving and continuing work. **It has not been played through**; full boss fights, shops and endings are unverified. All 626 rooms were toured without crashes; before the last speed fix, 464 of 580 rooms drew 55 frames per second or more.

- **100 % vibecoded:** all code, tools, tests and docs were written by AI with Claude Code: **Claude Opus 5.6** (design, code, debugging on the Vita, docs) and **Claude Sonnet 5.6** (part of the work sessions), both from Anthropic. The user directs and tests on real hardware. Expect bugs nobody has reviewed by hand.
- **Legal:** this project does not support, promote or enable piracy. You need **your own legal copy**. The repository contains nothing from the game. The VPK is engine-only and does not run by itself; its icon and LiveArea images do show game art, which belongs to its authors. Non-profit fan project, not affiliated with the authors, Steam or Sony.
- **Required version:** Steam App ID 1772830, build 21324001. `data.win` is 126,119,296 bytes (SHA-256 and check command above).
- **Requirements:** HENkaku or Ensō, VitaShell, `ur0:data/libshacccg.suprx` and about 550 MB free on `ux0:`. The port requests 444 MHz CPU and 222 MHz GPU; going higher is your choice and means more heat and wear.
- **Install:** install `RustedMossVita.vpk` from [Releases](https://github.com/Botarguirix/RustedMossVita/releases). Then run `PREPARAR.bat` from `RustedMossVita-herramientas.zip` and copy the resulting `rustedmoss` folder to `ux0:data/`, or copy by hand `data.win`, `options.ini`, `sdl2.txt`, `controllertypes.csv`, `controllerblacklist.csv`, every `snd_*.ogg` and the folders `languages`, `fonts`, `light_data`, `rooms` and `Fern_custom` from `Steam/steamapps/common/Mose/` to `ux0:data/rustedmoss/`. The first launch takes a few minutes. Optional: `VPK_PERSONAL.bat` (Python + Pillow) checks your game version and repacks the public VPK with your own icon and LiveArea images; same engine, no game data.
- **Controls:** see the image above. ✕ jumps, L fires and releases the grapple, R shoots, right stick aims, □ interacts and saves, △ heals, ○ picks a weapon, the upper left of the rear touchpad throws a grenade. SELECT + START opens MODS, where the original grapple and jump layout can be restored.
- **Achievements:** all 46 are tracked locally and never sent to Steam.
- **License:** original work here is [MIT](docs/LICENCIA.md). It does not cover the game or third-party libraries.
