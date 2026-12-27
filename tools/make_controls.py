"""docs/controls.png: mapa de controles de Rusted Moss en PS Vita (espanol / ingles). Dibujo propio, sin arte del juego.
Uso: python -I tools/make_controls.py VERSION   (acciones: valores de fabrica del juego + el cambio de runner/extra.cpp)"""
import os, sys
from PIL import Image, ImageDraw, ImageFont
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'docs', 'controls.png')
W, H = 1800, 1120
BG, INK, SUB, LINE = (238, 242, 247), (24, 34, 30), (78, 92, 86), (176, 128, 20)
BODY, EDGE, DARK, SCR = (28, 40, 48), (96, 116, 120), (12, 20, 22), (24, 58, 52)
P = 'C:/Windows/Fonts/'
def F(n, b=False): return ImageFont.truetype(P + ('segoeuib.ttf' if b else 'segoeui.ttf'), n)
def Y(n): return ImageFont.truetype(P + 'seguisym.ttf', n)
im = Image.new('RGB', (W, H), BG); d = ImageDraw.Draw(im)
d.text((70, 50), 'Rusted Moss', font=F(54, True), fill=INK)
d.text((70, 122), 'PS VITA  •  CONTROLES / CONTROLS', font=F(26), fill=SUB)
d.text((W - 70, 85), sys.argv[1] if len(sys.argv) > 1 else '', font=F(28, True), fill=INK, anchor='rm')
for x in (380, 1220): d.rounded_rectangle((x, 275, x + 200, 320), radius=22, fill=EDGE)
d.rounded_rectangle((330, 300, 1470, 825), radius=190, fill=BODY, outline=EDGE, width=4)
d.rounded_rectangle((570, 345, 1230, 755), radius=22, fill=DARK, outline=EDGE, width=3)
d.rounded_rectangle((590, 365, 1210, 715), radius=12, fill=SCR)
for i, (t, n, b) in enumerate((('PANTALLA TÁCTIL / TOUCH SCREEN', 25, True), ('Hace de ratón: apuntar y tocar', 23, False), ('Works as the mouse: aim and tap', 23, False))): d.text((900, 495 + i * 42), t, font=F(n, b), fill='white', anchor='mm')
d.text((900, 736), 'PS VITA', font=F(20), fill=(215, 225, 222), anchor='mm')
d.rounded_rectangle((427, 395, 473, 525), radius=6, fill=DARK, outline=EDGE, width=2); d.rounded_rectangle((385, 437, 515, 483), radius=6, fill=DARK, outline=EDGE, width=2)
for cx in (450, 1350): d.ellipse((cx - 46, 598, cx + 46, 690), fill=DARK, outline=EDGE, width=3); d.ellipse((cx - 30, 614, cx + 30, 674), fill=BODY, outline=EDGE, width=2)
C = {'t': (1350, 402, (70, 170, 140), '△'), 's': (1285, 465, (205, 100, 180), '□'), 'o': (1415, 465, (225, 80, 80), '○'), 'x': (1350, 528, (90, 130, 225), '✕')}
for x, y, c, s in C.values(): d.ellipse((x - 29, y - 29, x + 29, y + 29), fill=DARK, outline=EDGE, width=3); d.text((x, y + 1), s, font=Y(32), fill=c, anchor='mm')
for x, t in ((1305, 'SELECT'), (1390, 'START')): d.rounded_rectangle((x - 28, 735, x + 28, 749), radius=7, fill=EDGE); d.text((x, 770), t, font=F(14), fill=(215, 225, 222), anchor='mm')
def eti(x, y, t, s=None, a='l', k=None):
    f = F(27, True); w = d.textlength(t, font=f) + (40 if k else 0); x0 = x if a == 'l' else x - w
    if k: d.text((x0 + 14, y + 17), C[k][3], font=Y(28), fill=C[k][2], anchor='mm'); x0 += 40
    d.text((x0, y), t, font=f, fill=INK)
    if s: d.text((x if a == 'l' else x - d.textlength(s, font=F(23)), y + 38), s, font=F(23), fill=SUB)
def lin(*p): d.line(p, fill=LINE, width=3)
eti(330, 213, 'L  ·  Gancho / Grapple'); lin((480, 255), (480, 290))
eti(1470, 213, 'R  ·  Disparar / Shoot', None, 'r'); lin((1320, 255), (1320, 290))
eti(55, 345, 'Cruceta / D-pad', 'Mover / Move'); lin((60, 425), (350, 440), (385, 460))
eti(55, 560, 'Palanca izq. / L-stick', 'Mover / Move'); lin((60, 640), (350, 640), (404, 646))
eti(1510, 330, 'Curarse / Heal', None, k='t'); lin((1379, 395), (1460, 350), (1500, 350))
eti(1510, 450, 'Armas / Weapons', None, k='o'); lin((1444, 467), (1500, 470))
eti(1510, 570, 'Saltar / Jump', None, k='x'); lin((1379, 535), (1460, 590), (1500, 590))
eti(1510, 690, 'Palanca der. / R-stick', 'Apuntar / Aim'); lin((1396, 646), (1500, 700))
eti(1110, 850, 'Usar, guardar / Use, save', None, 'r', k='s'); lin((1256, 465), (1243, 465), (1243, 870), (1120, 870))
eti(1290, 850, 'SELECT · Mapa / Map'); lin((1305, 782), (1305, 845))
eti(1290, 900, 'START · Pausa / Pause'); lin((1390, 782), (1390, 830), (1740, 830), (1740, 918), (1580, 918))
eti(55, 850, 'Panel trasero / Rear touchpad', 'Arriba a la izquierda = granada')
d.text((55, 925), 'Upper left = grenade', font=F(23), fill=SUB)
d.rounded_rectangle((40, 985, W - 40, 1090), radius=18, fill=BODY)
d.text((W / 2, 1018), 'SELECT + START  =  MODS (también en el menú principal y en la pausa / also in the main menu and pause menu)', font=F(24, True), fill='white', anchor='mm')
d.text((W / 2, 1058), 'El reparto se cambia en «Vincular teclas»; gancho y salto originales, en MODS  /  Remap in the game options; original grapple and jump in MODS', font=F(21), fill=(240, 200, 100), anchor='mm')
im.save(OUT, optimize=True)
