#!/usr/bin/env python3
"""Maneja la Vita con vita-agent en UNA sola orden (corre dentro de WSL; en Windows usar tools/vita_rapido.sh).
Pasos, en orden:
  instala            cambia el motor (eboot.bin del VPK) en el juego ya instalado; sin VitaShell
  paquete            instala el VPK entero con el agente (en algunas consolas falla: 0x80024302)
  abre | cierra      lanza (guarda antes el registro anterior y espera a verlo en primer plano) o cierra el juego
  hasta:TEXTO        espera a que el registro del juego contenga TEXTO (expresion regular), max. 90 s
  w2.5               espera segundos
  (L y R no llegan a los juegos: usar prueba: con --mando)
  CROSS DOWN ...     pulsa un boton 140 ms;  LEFT:1500 lo mantiene 1500 ms;  SELECT+START  a la vez
  rs=128,0+L:1500    apunta con la palanca derecha (0-255), pulsa L y sigue apuntando 1500 ms
  prueba:RUTA        sube un guion (opciones del motor, una por linea) para la proxima vez que se abra; sinprueba lo aparta
  cap:NOMBRE         foto en work/fotos/NOMBRE.jpg
  log:NOMBRE         baja el registro a work/fotos/NOMBRE.txt (tambien con el juego abierto)
  baja:NOMBRE        descarga un archivo de la carpeta del juego (p. ej. imagenes de --captura)
  pantalla           enciende la pantalla (sin ella no hay capturas)
  partida            copia de las partidas de la consola en work/partidas_vita/<hora>/
"""
import json,os,re,subprocess,sys,tempfile,time,zipfile
T='RMSS00001'; D='ux0:data/rustedmoss'; HOME=os.path.expanduser('~')
RAIZ=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); FOTOS=RAIZ+'/work/fotos'; os.makedirs(FOTOS,exist_ok=True)
VPK=os.environ.get('VPK') or RAIZ+'/build/pgov/musgo.vpk'
ENV=dict(os.environ,VITA_AGENT_CONFIG_DIR=HOME+'/vita-agent-config-'+os.environ.get('VITA','79'))
CLI=[HOME+'/va-venv/bin/python','client/vita_agent.py']; T0=time.time()
def va(*a,t=180):
    try: r=subprocess.run(CLI+list(a),cwd=HOME+'/vita-agent-use',env=ENV,stdin=subprocess.DEVNULL,capture_output=True,text=True,timeout=t)
    except subprocess.TimeoutExpired: return {'status':'tiempo agotado'}
    for l in reversed((r.stdout+'\n'+r.stderr).strip().splitlines()):
        try: return json.loads(l)
        except ValueError: pass
    return {'status':'sin respuesta','message':(r.stdout+r.stderr)[-200:]}
def dice(p,bien,x=''): print(f"{time.time()-T0:6.1f} s  {'ok ' if bien else 'MAL'} {p} {x}",flush=True); return bien
def falla(r): return re.sub(r'(\d+\.){3}\d+','<ip>',json.dumps(r))[:300]
def esta(r): return r.get('status')=='ok' or (r.get('complete') is True and r.get('code')==0)
def lista(c): r=va('fs','list',c); return (r.get('result') or {}).get('entries') if esta(r) else None
def tam(c,n):
    for e in lista(c) or []:
        if e.get('name')==n: return int(e.get('bytes',e.get('size',-1)))
    return None
def registro(dest):
    r=va('fs','download',D+'/registro.txt',dest,'--live'); return esta(r),r
def paso(s):
    if s=='instala':
        z=zipfile.ZipFile(VPK).read('eboot.bin'); h=time.strftime('%H%M%S'); n=f'motor-{h}.bin'
        with tempfile.TemporaryDirectory() as d:
            open(d+'/'+n,'wb').write(z); va('app','close',T)
            r=va('fs','upload','--yes',d+'/'+n,f'{D}/{n}')
        if not esta(r): return dice('subir motor',False,falla(r))
        a=va('fs','move','--yes',f'ux0:app/{T}/eboot.bin',f'{D}/viejo-{h}.bin'); b=va('fs','move','--yes',f'{D}/{n}',f'ux0:app/{T}/eboot.bin')
        if not esta(b):
            va('fs','move','--yes',f'{D}/viejo-{h}.bin',f'ux0:app/{T}/eboot.bin'); return dice('cambiar motor',False,'se devolvio el anterior; '+falla(b))
        q=tam(f'ux0:app/{T}','eboot.bin'); return dice('motor cambiado',q==len(z),f'{q} bytes')
    if s=='paquete':
        n=f"rm-{time.strftime('%H%M%S')}.vpk"; r=va('fs','upload','--yes',VPK,f'{D}/{n}')
        if esta(r): r=va('app','install',f'{D}/{n}','--yes','--timeout','170')
        q=r.get('result') or {}; return dice('paquete',bool(q.get('installed')),'' if q.get('installed') else f"codigo {q.get('native_result',0)&0xffffffff:#x}" if q else falla(r))
    if s=='abre':  # el registro anterior se guarda: asi 'hasta' no lee el viejo y no se pierde ninguno
        va('app','close',T); time.sleep(1); va('fs','move','--yes',D+'/registro.txt',f"{D}/registro-{time.strftime('%m%d-%H%M%S')}.txt")
        r=va('app','launch',T); return dice('abrir',esta(r) and (r.get('result') or {}).get('confirmed') is True,'' if esta(r) else falla(r))
    if s.startswith('prueba:'):  # nombre nuevo cada vez: el agente da por hecha una subida repetida y no copia nada
        n=f"g-{time.strftime('%m%d-%H%M%S')}.txt"; r=va('fs','upload','--yes',RAIZ+'/'+s[7:],f'{D}/{n}')
        if esta(r):
            if tam(D,'prueba.txt') is not None: va('fs','move','--yes',D+'/prueba.txt',f'{D}/p-{n}')
            r=va('fs','move','--yes',f'{D}/{n}',D+'/prueba.txt')
        bien=esta(r) and tam(D,'prueba.txt')==os.path.getsize(RAIZ+'/'+s[7:]); return dice(s,bien,'' if bien else falla(r))
    if s=='sinprueba': r=va('fs','move','--yes',D+'/prueba.txt',f"{D}/p-{time.strftime('%m%d-%H%M%S')}.txt"); return dice(s,esta(r),'' if esta(r) else falla(r))
    if s=='cierra': r=va('app','close',T); return dice('cerrar',esta(r) or r.get('status')=='accepted')
    if s.startswith('baja:'):  # archivo de la carpeta del juego a work/fotos
        r=va('fs','download',D+'/'+s[5:],f'{FOTOS}/{s[5:]}','--live'); return dice(s,esta(r),'' if esta(r) else falla(r))
    if s=='pantalla': r=va('screen','on'); b=esta(r) or r.get('status')=='accepted'; return dice(s,b,'' if b else falla(r))
    if s.startswith('hasta:'):
        f=tempfile.mktemp(); x=re.compile(s[6:]); fin=time.time()+90
        while time.time()<fin:
            registro(f)
            if os.path.exists(f) and x.search(open(f,errors='replace').read()): return dice(s,True)
            time.sleep(1)
        return dice(s,False,'no salio en 90 s')
    if re.fullmatch(r'w[\d.]+',s): time.sleep(float(s[1:])); return True
    if s.startswith('cap:'): r=va('screen','capture','--output',f'{FOTOS}/{s[4:]}.jpg'); return dice(s,esta(r),'' if esta(r) else falla(r))
    if s.startswith('log:'): b,r=registro(f'{FOTOS}/{s[4:]}.txt'); return dice(s,b,'' if b else falla(r))
    if s=='partida':
        o=f"{RAIZ}/work/partidas_vita/{time.strftime('%Y%m%d-%H%M%S')}"; os.makedirs(o); l=lista(D+'/partidas'); k=0
        if l is None: return dice('partida',False,'no pude leer la carpeta')
        for e in l:
            if e.get('kind')!='directory': k+=esta(va('fs','download',f"{D}/partidas/{e['name']}",f"{o}/{e['name']}"))
        return dice('partida',k>0,f'{k} archivos')
    m=re.fullmatch(r'rs=(\d+),(\d+)\+([A-Z]+)(?::(\d+))?',s)
    if m:
        e=[int(m[1]),int(m[2])]; u=int(m[4] or 1500)*1000
        with tempfile.NamedTemporaryFile('w',suffix='.json') as f:
            json.dump({'duration_us':u+700000,'events':[{'at_us':0,'buttons':[],'right_stick':e},{'at_us':400000,'buttons':[m[3]],'right_stick':e},{'at_us':540000,'buttons':[],'right_stick':e},{'at_us':u+600000,'buttons':[],'right_stick':[128,128]}]},f); f.flush(); r=va('input','submit',f.name)
        return dice(s,esta(r),'' if esta(r) else falla(r))
    m=re.fullmatch(r'((?:SELECT|START|UP|RIGHT|DOWN|LEFT|L|R|TRIANGLE|CIRCLE|CROSS|SQUARE)(?:\+(?:SELECT|START|UP|RIGHT|DOWN|LEFT|L|R|TRIANGLE|CIRCLE|CROSS|SQUARE))*)(?::(\d+))?',s)
    if not m: return dice(s,False,'paso desconocido')
    u=int(m[2] or 140)*1000
    with tempfile.NamedTemporaryFile('w',suffix='.json') as f:
        json.dump({'duration_us':u+20000,'events':[{'at_us':0,'buttons':m[1].split('+')},{'at_us':u,'buttons':[]}]},f); f.flush(); r=va('input','submit',f.name)
    return dice(s,esta(r),'' if esta(r) else falla(r))
def reservada():  # las consolas se comparten: sin reserva de este proyecto no se manda ninguna orden
    base=os.path.dirname(RAIZ)+'/_VitaComun/reservas_local'
    if not os.path.isdir(base): return True
    try: n=json.load(open(ENV['VITA_AGENT_CONFIG_DIR']+'/config.json'))['vita_ip'].split('.')[-1]
    except (OSError,KeyError,ValueError): return dice('reserva',False,'no pude leer la configuracion de la consola')
    try: q=open(f'{base}/{n}/dueno',encoding='utf-8',errors='replace').read().strip()
    except OSError: q=''
    if q.split('|')[0].strip()=='RustedMossVita': return True
    return dice('reserva',False,f'.{n} '+(f'es de {q}' if q else 'esta sin reservar: tomala antes con vita_reserva.sh'))
def libre():
    z=va('system','snapshot')
    if not esta(z) and not os.environ.get('FORZAR'): return dice('consola',False,'no contesta que hay abierto; '+falla(z))
    r=(z.get('result') or {}); q=json.dumps(r.get('foreground') or (r.get('snapshot') or {}).get('foreground') or {}); m=re.search(r'"title_id": "(\w+)"',q)
    if m and m[1]!=T and not os.environ.get('FORZAR'): return dice('consola',False,f'esta abierta {m[1]}: puede haber alguien usandola (FORZAR=1 para seguir)')
    return True
if len(sys.argv)<2: print(__doc__); sys.exit(2)
if not reservada() or ({'instala','abre','paquete'}&set(sys.argv[1:]) and not libre()): sys.exit(1)
for s in sys.argv[1:]:
    if not reservada() or not paso(s): sys.exit(1)
