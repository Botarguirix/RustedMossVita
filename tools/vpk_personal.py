# vpk_personal.py [CARPETA_DEL_JUEGO] [--vpk RustedMossVita.vpk] [--imagenes CARPETA]
# Hace TU VPK personal: comprueba tu version del juego, toma el VPK publico y le pone tus imagenes de icono y LiveArea.
# Necesita Python 3 y Pillow (pip install pillow). No compila nada ni mete datos del juego en el VPK.
import sys, os, io, hashlib, zipfile, argparse, re
SHA = '84461215cf4b24421d86c4f6359e0f235703848f6e3d05b1f09026891306ec7b'
# nombre en tu carpeta de imagenes -> (ruta dentro del VPK, tamano)
IMG = {'icon0.png': ('sce_sys/icon0.png', (128, 128)), 'pic0.png': ('sce_sys/pic0.png', (960, 544)),
       'bg.png': ('sce_sys/livearea/contents/bg.png', (840, 500)), 'startup.png': ('sce_sys/livearea/contents/startup.png', (280, 158))}
AQUI = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.dirname(AQUI) if os.path.isfile(os.path.join(AQUI, '..', 'CMakeLists.txt')) else None


def busca_juego():
    steam = os.environ.get('STEAM')
    if not steam:
        try:
            import winreg
            steam = winreg.QueryValueEx(winreg.OpenKey(winreg.HKEY_CURRENT_USER, r'Software\Valve\Steam'), 'SteamPath')[0]
        except (ImportError, OSError):
            steam = r'C:\Program Files (x86)\Steam'
    bibliotecas = [steam]
    v = os.path.join(steam, 'steamapps', 'libraryfolders.vdf')
    if os.path.isfile(v):
        bibliotecas += [p.replace('\\\\', '\\') for p in re.findall(r'"path"\s+"([^"]+)"', open(v, encoding='utf-8', errors='replace').read())]
    for b in bibliotecas:
        c = os.path.join(b, 'steamapps', 'common', 'Mose')
        if os.path.isfile(os.path.join(c, 'data.win')):
            return c


def main():
    a = argparse.ArgumentParser()
    a.add_argument('juego', nargs='?')
    a.add_argument('--vpk')
    a.add_argument('--imagenes')
    a = a.parse_args()
    juego = a.juego or busca_juego()
    if not juego or not os.path.isfile(os.path.join(juego, 'data.win')):
        sys.exit('No encuentro el juego. Indica la carpeta: VPK_PERSONAL.bat "D:\\...\\steamapps\\common\\Mose"')
    print('Comprobando la version del juego:', juego)
    h = hashlib.sha256()
    with open(os.path.join(juego, 'data.win'), 'rb') as f:
        for t in iter(lambda: f.read(1 << 20), b''):
            h.update(t)
    if h.hexdigest() != SHA:
        sys.exit('PARADO: tu data.win no es el de la version admitida (Steam, build 21324001).')
    candidatos = [a.vpk] if a.vpk else [os.path.join(AQUI, 'RustedMossVita.vpk')] + ([os.path.join(RAIZ, 'build', 'pgov', 'musgo.vpk'), os.path.join(RAIZ, 'build', 'vita', 'musgo.vpk')] if RAIZ else [])
    base = next((c for c in candidatos if c and os.path.isfile(c)), None)
    if not base:
        sys.exit('Falta el VPK publico: descarga RustedMossVita.vpk de Releases y ponlo en la carpeta ' + AQUI)
    carpeta = a.imagenes or os.path.join(AQUI, 'imagenes')
    nuevas = {}
    try:
        from PIL import Image, ImageOps
    except ImportError:
        Image = None
    for nombre, (dentro, tam) in IMG.items():
        f = os.path.join(carpeta, nombre)
        if not os.path.isfile(f):
            continue
        if Image is None:
            sys.exit('Para usar tus imagenes falta Pillow: pip install pillow')
        # la Vita solo instala PNG de 8 bits con paleta: se recorta al tamano justo y se reduce a 256 colores
        im = ImageOps.fit(Image.open(f).convert('RGB'), tam, Image.LANCZOS)
        s = io.BytesIO()
        q = im.quantize(256)
        pal = q.getpalette()
        q.putpalette(pal + [0] * (768 - len(pal)))  # paleta completa: con pocos colores Pillow guardaria 1, 2 o 4 bits
        q.save(s, 'PNG')
        nuevas[dentro] = s.getvalue()
    salida = os.path.join(RAIZ, 'build', 'personal') if RAIZ else os.path.join(AQUI, 'personal')
    os.makedirs(salida, exist_ok=True)
    out = os.path.join(salida, 'RustedMossVita-personal.vpk')
    if os.path.abspath(out) == os.path.abspath(base):
        sys.exit('El VPK de partida y el de salida no pueden ser el mismo archivo.')
    with zipfile.ZipFile(base) as z, zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED) as o:
        dentro = z.namelist()
        faltan = [n for n in nuevas if n not in dentro]
        for n in dentro:
            o.writestr(n, nuevas.get(n) or z.read(n))
        for n in faltan:
            o.writestr(n, nuevas[n])
        if faltan and 'sce_sys/livearea/contents/template.xml' not in dentro:
            print('AVISO: el VPK de partida no trae plantilla de LiveArea; las imagenes de LiveArea no se veran.')
    print('\nVPK personal:', out)
    print('Que lleva:')
    print('  - El motor del VPK', os.path.basename(base), '(sin cambios). No hay atajos privados.')
    print('  - Imagenes tuyas: ' + (', '.join(os.path.basename(n) for n in nuevas) if nuevas else 'ninguna (carpeta "%s" vacia o sin archivos icon0/pic0/bg/startup .png)' % carpeta))
    print('  - Ningun dato del juego: esos se copian aparte con PREPARAR.bat.')


main()
