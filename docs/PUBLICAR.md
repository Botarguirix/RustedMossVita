# Publicar una versión

Guía común: [ESTRUCTURA_REPOS](https://github.com/Botarguirix/VitaComun4Claude/blob/main/guias/ESTRUCTURA_REPOS.md).

1. Cambiar la versión en el README (español e inglés) y regenerar `docs/controls.png`.
2. Compilar con `tools/vita_pgo.sh use <pgo.bin>` y mirar el VPK con `unzip -l`: solo `eboot.bin` y `sce_sys/`.
3. Instalar esa misma compilación en una Vita y probarla. Si algo no se probó, decirlo en las notas.
4. Revisar privacidad en lo nuevo: sin IP, rutas de usuario ni correo; autor *noreply*.
5. Etiqueta `vX.Y` (o `vX.Y.Z-alpha` como *pre-release*). Adjuntos: `RustedMossVita.vpk` y `RustedMossVita-herramientas.zip` (`tools/PREPARAR.bat`, `tools/preparar_datos.ps1`, `tools/logros_steam.py`, `tools/VPK_PERSONAL.bat`, `tools/vpk_personal.py`, la licencia y un LEEME; nada del juego).
6. Rehacer el zip para otra Vita. Lleva archivos del juego: se queda en el PC y nunca se sube.

El icono y el LiveArea del VPK usan arte del juego por decisión del usuario; las imágenes no están en el repositorio (`vita/sce_sys_personal/`, ignorada).
