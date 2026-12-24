# logros_steam.py [SALIDA]: saca de la copia de Steam del jugador los nombres de los logros -> logros_nombres.txt
# Se copia junto a los datos del juego (ux0:data/rustedmoss/). No se sube al repositorio.
import sys,os
P=os.environ.get('STEAM','C:/Program Files (x86)/Steam')+'/appcache/stats/UserGameStatsSchema_1772830.bin'; d=open(P,'rb').read()
def lee(i):
    r={}
    while True:
        t=d[i]; i+=1
        if t==8: return r,i
        j=d.index(b'\0',i); k=d[i:j].decode('utf8','replace'); i=j+1
        if t==0: r[k],i=lee(i)
        elif t==1: j=d.index(b'\0',i); r[k]=d[i:j].decode('utf8','replace'); i=j+1
        elif t==2: r[k]=d[i:i+4]; i+=4
        elif t==7: r[k]=d[i:i+8]; i+=8
        else: raise SystemExit('formato desconocido')
def txt(x):
    if not isinstance(x,dict): return x
    m={k.lower():v for k,v in x.items()}
    return next((m[k] for k in ('latam','spanish','english') if m.get(k)),'')
s=list(lee(0)[0].values())[0]; o=[]
for b in s['stats'].values():
    for a in (b.get('bits') or {}).values():
        q=a['display']; h=q.get('hidden',b'\0'); o.append('\t'.join([a['name'],txt(q['name']).strip(),txt(q['desc']).strip(),'1' if h in ('1',b'\1\0\0\0') else '0']))
f=sys.argv[1] if len(sys.argv)>1 else 'work/logros_nombres.txt'; open(f,'w',encoding='utf-8',newline='\n').write('\n'.join(o)+'\n'); print(len(o),'logros ->',f)

# Iconos: se bajan de los servidores de Steam (son arte del juego: van con los datos del jugador, no al repositorio).
# Archivo: por logro, 64 bytes con el id, el icono en color 64x64 RGBA y el apagado.
import io,urllib.request
from PIL import Image
def icono(n):
    u='https://cdn.cloudflare.steamstatic.com/steamcommunity/public/images/apps/1772830/'+n
    return Image.open(io.BytesIO(urllib.request.urlopen(u,timeout=30).read())).convert('RGBA').resize((64,64),Image.LANCZOS).tobytes()
g=os.path.join(os.path.dirname(f) or '.','logros_iconos.bin'); n=0
with open(g,'wb') as z:
    for b in s['stats'].values():
        for a in (b.get('bits') or {}).values():
            q=a['display']; z.write(a['name'].encode()[:63].ljust(64,b'\0')+icono(q['icon'])+icono(q['icon_gray'])); n+=1
print(n,'iconos ->',g)
