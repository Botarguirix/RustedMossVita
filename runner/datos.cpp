#include "datos.h"
#include <bzlib.h>
#include <algorithm>
static uint32_t le(FILE* f){ uint32_t v=0; if(fread(&v,1,4,f)!=4) return 0; return v; }
bool Datos::abrir(const std::string& r,std::string& err){
    ruta=r; FILE* f=fopen(r.c_str(),"rb"); if(!f){ err="no encuentro "+r; return false; }
    char m[5]={}; if(fread(m,1,4,f)!=4||strcmp(m,"FORM")){ fclose(f); err="no es un data.win"; return false; }
    uint32_t fin=le(f)+8,p=8,tope=0; while(p<fin){ fseek(f,p,SEEK_SET); if(fread(m,1,4,f)!=4) break; uint32_t n=le(f); C[m]={p+8,n}; if(!strcmp(m,"TXTR")) tope=p; p+=8+n; }
    for(auto k:{"GEN8","CODE","VARI","FUNC","STRG","TXTR","ROOM","OBJT","SPRT","SCPT","GLOB","BGND"}) if(!C.count(k)){ fclose(f); err=std::string("falta la seccion ")+k; return false; }
    // Texturas y sonidos se quedan en el archivo: solo se cargan ~33 MB
    d.resize(tope); fseek(f,0,SEEK_SET); if(fread(d.data(),1,tope,f)!=tope){ fclose(f); err="lectura incompleta"; return false; }
    if(d[C["GEN8"].first+1]!=17){ fclose(f); err="solo se admite bytecode 17"; return false; }
    uint32_t b=C["TXTR"].first; fseek(f,b,SEEK_SET); uint32_t n=le(f); std::vector<uint32_t> q(n); for(auto& x:q) x=le(f);
    for(uint32_t x:q){ fseek(f,x,SEEK_SET); uint32_t v[7]; for(auto& y:v) y=le(f); tex.push_back({v[6],v[2],v[3],v[4]}); } fclose(f);
    for(uint32_t e:lista(C["SPRT"].first)){ SpriteD z; z.n=txt(u(e)); z.w=s(e+4); z.h=s(e+8); z.ml=s(e+12); z.mr=s(e+16); z.mb=s(e+20); z.mt=s(e+24); z.ox=s(e+48); z.oy=s(e+52); z.vel=this->f(e+68); z.tipoVel=s(e+72); if(s(e+56)==-1&&s(e+64)==0) { uint32_t q=e+(s(e+60)>=3?84:s(e+60)>=2?80:76); z.cuadros=lista(q); q+=4+4*u(q); z.sep=s(e+44); z.nmasc=u(q); z.masc=q+4; if(s(e+60)>=3&&u(e+80)) for(int i=0;i<10;i++) z.ns[i]=s(u(e+80)+4*i); } spr.push_back(z); }
    for(uint32_t e:lista(C["OBJT"].first)){ ObjetoD o; o.n=txt(u(e)); o.spr=s(e+4); o.vis=s(e+8); o.sol=s(e+16); o.prof=s(e+20); o.pers=s(e+24); o.padre=s(e+28); o.mask=s(e+32); int nv=s(e+68); uint32_t l=e+84+nv*8; int t=0;
        // vertices de fisica (nv), rozamiento, despierto y cinematico van antes de la lista de eventos
        for(uint32_t g:lista(l)){ for(uint32_t v:lista(g)) { auto a=lista(v+4); if(!a.empty()) o.ev.push_back({t,s(v),s(a[0]+32)}); } t++; } obj.push_back(o); }
    for(uint32_t e:lista(C["BGND"].first)) tset.push_back({txt(u(e)),u(e+16),s(e+24),s(e+28),s(e+32),s(e+36),s(e+40),s(e+44),s(e+48)});
    salaPos=lista(C["ROOM"].first); for(uint32_t e:salaPos) salaN.push_back(txt(u(e)));
    for(uint32_t e:lista(C["CODE"].first)) cod.push_back({txt(u(e)),e+12+s(e+12),u(e+4),u(e+16)});
    for(uint32_t e:lista(C["SCPT"].first)){ uint32_t c=u(e+4); scr.push_back({txt(u(e)),c==0xffffffffu?-1:(int)(c&0x7fffffff),c!=0xffffffffu&&(c>>31)}); }
    for(uint32_t e:lista(C["GLOB"].first)) glob.push_back((int)e);
    for(uint32_t e:lista(C["SOND"].first)) son.push_back(txt(u(e)));
    for(uint32_t e:lista(C["SHDR"].first)) sha.push_back(txt(u(e)));
    for(uint32_t e:lista(C["FONT"].first)) fue.push_back(txt(u(e)));
    // Referencias de variables y funciones: cadenas enlazadas -> indice directo en el operando
    b=C["VARI"].first; n=(C["VARI"].second-12)/20; for(uint32_t i=0;i<n;i++){ uint32_t e=b+12+20*i; var.push_back({txt(u(e)),s(e+4),s(e+8)}); int k=s(e+12); uint32_t a=u(e+16); while(k-->0&&a+8<=d.size()){ uint32_t w=u(a+4),z=(w&0xf8000000u)|i; memcpy(&d[a+4],&z,4); a+=w&0x7ffffff; } }
    b=C["FUNC"].first; n=u(b); for(uint32_t i=0;i<n;i++){ uint32_t e=b+4+12*i; fun.push_back(txt(u(e))); int k=s(e+4); uint32_t a=u(e+8); while(k-->0&&a+4<=d.size()){ uint32_t w=u(a); memcpy(&d[a],&i,4); marca.push_back(a); a+=w&0x7ffffff; } }
    std::sort(marca.begin(),marca.end()); return true; }
SalaD Datos::sala(int i) const{ SalaD r; int el=0; uint32_t e=salaPos[i]; r.n=txt(u(e)); r.w=s(e+8); r.h=s(e+12); r.pers=s(e+20); r.fondo=u(e+24); r.cod=s(e+32);
    for(uint32_t q:lista(u(e+48))) r.inst.push_back({s(q),s(q+4),s(q+8),s(q+12),s(q+16),f(q+20),f(q+24),f(q+28),s(q+32),u(q+36),f(q+40),s(q+44)});
    for(uint32_t q:lista(u(e+88))){ CapaD c; c.n=txt(u(q)); c.id=s(q+4); c.tipo=s(q+8); c.prof=s(q+12); c.x=f(q+16); c.y=f(q+20); c.hv=f(q+24); c.vv=f(q+28); c.vis=s(q+32); uint32_t p=q+36; if(efectos){ p+=8; p+=4+12*u(p); }
        if(c.tipo==1){ c.fondo=true; c.fvis=s(p)!=0; c.fimg=f(p+28); c.fvel=f(p+32); c.spr=s(p+8); c.hrep=s(p+12); c.vrep=s(p+16); c.estira=s(p+20); c.col=u(p+24); }
        else if(c.tipo==2) for(uint32_t x:lista(p)) c.ids.push_back((int)x);
        else if(c.tipo==4){ c.tset=s(p); c.tw=s(p+4); c.th=s(p+8); if(c.tw>0&&c.th>0&&p+12+4ull*c.tw*c.th<=d.size()) { c.tiles.resize((size_t)c.tw*c.th); memcpy(c.tiles.data(),&d[p+12],c.tiles.size()*4); } }
        else if(c.tipo==3) for(uint32_t x:lista(u(p+4))) c.spr2.push_back({s(x+4),(float)s(x+8),(float)s(x+12),f(x+16),f(x+20),u(x+24),f(x+36),f(x+40),0,f(x+28)});
        for(auto& a:c.spr2) a.id=++el; c.idF=++el; c.idT=++el; r.capas.push_back(c); } return r; }
bool Datos::textura(int i,std::vector<uint8_t>& o,int& w,int& h) const{
    const TexD& t=tex[i]; FILE* f=fopen(ruta.c_str(),"rb"); if(!f) return false; std::vector<uint8_t> z(t.largo); fseek(f,t.pos,SEEK_SET); size_t n=fread(z.data(),1,t.largo,f); fclose(f); if(n<16) return false;
    std::vector<uint8_t> q; const uint8_t* p=z.data(); size_t m=n;
    if(!memcmp(p,"2zoq",4)){ size_t c=(p[8]=='B'&&p[9]=='Z')?8:12; uint16_t a,b; memcpy(&a,p+4,2); memcpy(&b,p+6,2); q.resize(12+(size_t)a*b*5); unsigned k=(unsigned)q.size(); if(BZ2_bzBuffToBuffDecompress((char*)q.data(),&k,(char*)p+c,(unsigned)(n-c),0,0)!=BZ_OK) return false; p=q.data(); m=k; }
    if(memcmp(p,"fioq",4)) return false; uint16_t a,b; memcpy(&a,p+4,2); memcpy(&b,p+6,2); w=a; h=b; o.resize((size_t)w*h*4); size_t j=12; int R=0,G=0,B=0,A=255,run=0; uint8_t ix[64][4]={};
    for(size_t k=0;k<o.size();k+=4){ if(run) run--; else if(j<m){ int c=p[j++];
            if((c&0xc0)==0){ R=ix[c][0];G=ix[c][1];B=ix[c][2];A=ix[c][3]; } else if((c&0xe0)==0x40) run=c&31; else if((c&0xe0)==0x60) run=(((c&31)<<8)|p[j++])+32;
            else if((c&0xc0)==0x80){ R+=((c>>4&3)^2)-2; G+=((c>>2&3)^2)-2; B+=((c&3)^2)-2; } else if((c&0xe0)==0xc0){ int v=c<<8|p[j++]; R+=((v>>8&31)^16)-16; G+=((v>>4&15)^8)-8; B+=((v&15)^8)-8; }
            else if((c&0xf0)==0xe0){ int v=c<<16|p[j]<<8|p[j+1]; j+=2; R+=((v>>15&31)^16)-16; G+=((v>>10&31)^16)-16; B+=((v>>5&31)^16)-16; A+=((v&31)^16)-16; }
            else { if(c&8) R=p[j++]; if(c&4) G=p[j++]; if(c&2) B=p[j++]; if(c&1) A=p[j++]; }
            R&=255;G&=255;B&=255;A&=255; uint8_t* x=ix[(R^G^B^A)&63]; x[0]=R;x[1]=G;x[2]=B;x[3]=A; }
        o[k]=R;o[k+1]=G;o[k+2]=B;o[k+3]=A; }
    return true; }
