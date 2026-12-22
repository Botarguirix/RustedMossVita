# RustedMossVita

Runner para PS Vita que ejecuta el `data.win` **original** de Rusted Moss (Steam, App 1772830). Hace falta tu propia copia legal.
No es oficial ni está afiliado con los autores del juego. **En pruebas**: en una Vita arranca y se juega el principio; no se ha jugado entero. Ver [docs/ROADMAP.md](docs/ROADMAP.md).

El repositorio y el VPK contienen solo el motor: ni datos, ni código, ni arte, ni música del juego.

## Copiar los archivos (tal cual, sin convertir)
De `Steam/steamapps/common/Mose/` a `ux0:data/rustedmoss/`: `data.win`, `options.ini`, `sdl2.txt`, `controllertypes.csv`, `controllerblacklist.csv` y las carpetas `languages`, `fonts`, `light_data`, `rooms` y `Fern_custom`. También los `snd_*.ogg` (sonido y música).
En la Vita: HENkaku/Ensō y `ur0:data/libshacccg.suprx`.

## Compilar
- PC (MSYS2 UCRT64, SDL2, bzip2): `cmake -S . -B build/pc -G Ninja && ninja -C build/pc`
- Vita (VitaSDK, vitaGL): `cmake -S . -B build/vita -G Ninja -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake && ninja -C build/vita` → `musgo.vpk`

## Probar en PC
`build/pc/musgo "<ruta>/data.win" [--sala N] [--pasos N] [--captura f.bmp]` · `build/pc/visor "<ruta>/data.win" [sala] [f.bmp]`

*English: engine-only PS Vita runner that loads your own original Steam files. In testing: the opening runs on real hardware. No game content is included.*
