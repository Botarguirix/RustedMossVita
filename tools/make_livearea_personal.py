# make_livearea_personal.py LOGO.png ICONO.png FONDO.png INICIO.png -> vita/sce_sys_personal/ (fuera de git)
# El logo va solo en el boton Iniciar; INICIO se ve al abrir la aplicacion.
import sys,os
from PIL import Image,ImageEnhance
D=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','vita','sce_sys_personal'); os.makedirs(D+'/livearea/contents',exist_ok=True)
def guarda(i,n):
    q=i.convert('RGB').quantize(256,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.FLOYDSTEINBERG); p=q.getpalette()[:768]; q.putpalette(p+[0]*(768-len(p))); q.save(D+'/'+n,optimize=True,bits=8)
    z=Image.open(D+'/'+n); f=open(D+'/'+n,'rb').read(26); assert z.mode=='P' and f[24]==8 and len(z.getpalette())==768,n; print(n,z.size,os.path.getsize(D+'/'+n))
logo,ico,fon,ini=[Image.open(a) for a in sys.argv[1:5]]; L=Image.Resampling.LANCZOS
guarda(ico.convert('RGB').resize((128,128),L),'icon0.png'); guarda(ini.convert('RGB').resize((960,544),L),'pic0.png')
f=fon.convert('RGB'); w,h=f.size; n=round(h*840/500); x=(w-n)*2//3; bg=f.crop((x,0,x+n,h)).resize((840,500),L); guarda(bg,'livearea/contents/bg.png')
b=ImageEnhance.Brightness(bg.crop((280,139,560,297))).enhance(.45).convert('RGBA'); g=logo.convert('RGBA'); g=g.crop(g.getchannel('A').point(lambda v:255 if v>40 else 0).getbbox()); k=min(264/g.width,114/g.height); g=g.resize((round(g.width*k),round(g.height*k)),L)
b.alpha_composite(g,((280-g.width)//2,4)); guarda(b,'livearea/contents/startup.png')
open(D+'/livearea/contents/template.xml','w',newline='\n').write('<?xml version="1.0" encoding="utf-8"?>\n<livearea style="a1" format-ver="01.00" content-rev="1">\n  <livearea-background>\n    <image>bg.png</image>\n  </livearea-background>\n  <gate>\n    <startup-image>startup.png</startup-image>\n  </gate>\n</livearea>\n')
