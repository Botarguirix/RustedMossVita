"""Salas que contienen un objeto: python -X utf8 -I quien_sala.py data.win osave_point"""
import struct,sys
d=open(sys.argv[1],'rb').read(); u=lambda o:struct.unpack_from('<I',d,o)[0]; s=lambda o:struct.unpack_from('<i',d,o)[0]
C={}; o=8
while o<len(d): C[d[o:o+4]]=o+8; o+=8+u(o+4)
L=lambda b:[u(b+4+4*i) for i in range(u(b))]; S=lambda p:d[p:p+u(p-4)].decode('utf8','replace')
ob=[S(u(e)) for e in L(C[b'OBJT'])]; q=ob.index(sys.argv[2])
for i,e in enumerate(L(C[b'ROOM'])):
    for p in L(u(e+48)):
        if s(p+8)==q: print(i,S(u(e)),s(p),s(p+4))
