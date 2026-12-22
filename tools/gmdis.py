# Desensamblador minimo de bytecode 17 para diagnosticar el runner. Uso: python -I gmdis.py data.win NOMBRE [max] | --ini
import struct,sys
d=open(sys.argv[1],'rb').read()
u=lambda o:struct.unpack_from('<I',d,o)[0]; s32=lambda o:struct.unpack_from('<i',d,o)[0]
C={};o=8
while o<len(d): C[d[o:o+4].decode()]=(o+8,u(o+4));o+=8+u(o+4)
S=lambda p:d[p:p+u(p-4)].decode('utf8','replace') if 0<p<len(d) else '?'
def lista(k): b=C[k][0]; return [u(b+4+4*i) for i in range(u(b))]
ref={}
b,s=C['VARI'];V=[]
for i in range((s-12)//20):
    p=b+12+20*i;V.append((S(u(p)),s32(p+4),s32(p+8),s32(p+12),s32(p+16)))
b,s=C['FUNC'];F=[(S(u(b+4+12*i)),s32(b+8+12*i),s32(b+12+12*i)) for i in range(u(b))]
for t,k in((V,'v'),(F,'f')):
    for i,x in enumerate(t):
        n,a=x[-2],x[-1]
        if k=='f': a-=4
        for _ in range(max(0,n)):
            ref[a]=(k,i); a+=u(a+4)&0x7ffffff
N={7:'conv',8:'mul',9:'div',10:'rem',11:'mod',12:'add',13:'sub',14:'and',15:'or',16:'xor',17:'neg',18:'not',19:'shl',20:'shr',21:'cmp',0x45:'pop',0x84:'pushi',0x86:'dup',0x99:'callv',0x9c:'ret',0x9d:'exit',0x9e:'popz',0xb6:'b',0xb7:'bt',0xb8:'bf',0xba:'pushenv',0xbb:'popenv',0xc0:'push',0xc1:'pushloc',0xc2:'pushglb',0xc3:'pushbltn',0xd9:'call',0xff:'break'}
if __name__=='__main__':
    if sys.argv[2]=='--ini':
        print('VARI cab',[u(C['VARI'][0]+4*i) for i in range(3)],V[:4]);print('FUNC',F[:3]);b=C['GLOB'][0];print('GLOB',[u(b+4*i) for i in range(8)])
        b=C['SCPT'][0];print('SCPT',[(S(u(e)),hex(u(e+4))) for e in lista('SCPT')[:6]])
        for k,n in(('OBJT',30),('ROOM',34),('SPRT',30),('TPAG',6),('FONT',20),('SHDR',12),('BGND',20)):
            L=lista(k);e=L[1];print(k,hex(e),'sig',hex(L[2]),[s32(e+4*i) for i in range(n)],S(u(e)))
        L=lista('ROOM');print('salas',[S(u(e)) for e in L[:12]])
        sys.exit()
    mx=int(sys.argv[3]) if len(sys.argv)>3 else 120
    for e in lista('CODE'):
        if S(u(e))==sys.argv[2]:
            print('largo',u(e+4),'loc',struct.unpack_from('<HH',d,e+8),'desp',u(e+16));p=e+12+s32(e+12)+u(e+16);f=p+u(e+4)-0
            i0=p
            while p<f and mx:
                mx-=1;w=u(p);k=w>>24;t1=(w>>16)&15;t2=(w>>20)&15;lo=struct.unpack('<h',struct.pack('<H',w&0xffff))[0];x='';q=p;p+=4
                if k in(0xc0,0xc1,0xc2,0xc3,0x45,0xd9) or(k==0xff and t1==2):
                    if k==0xd9 or(k==0xff): r=ref.get(q);x=F[r[1]][0] if r else hex(u(p));p+=4
                    elif t1==15 and k!=0x45: x=lo
                    elif t1==5 or k==0x45: r=ref.get(q);x=(V[r[1]][:3] if r else '?',hex(u(p)>>24));p+=4
                    elif t1 in(0,3): x=struct.unpack_from('<d' if t1==0 else '<q',d,p)[0];p+=8
                    elif t1==6: x=repr(S(u(C['STRG'][0]+4+4*u(p))+4)[:50]);p+=4
                    else: r=ref.get(q);x=F[r[1]][0] if r and r[0]=='f' else s32(p);p+=4
                elif 0xb6<=k<=0xbb: v=w&0x7fffff;v=v-0x800000 if v&0x400000 else v;x=hex(q-i0+4*v)
                print(f'{q-i0:6x} {N.get(k,hex(k))}.{t1}.{t2} {lo} {x}')
