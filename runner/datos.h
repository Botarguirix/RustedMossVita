// Lee el data.win original (GameMaker, bytecode 17). No modifica ni contiene nada del juego.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
struct Trozo{ uint16_t x,y,w,h,tx,ty,tw,th,bw,bh; int16_t tex; };
struct SpriteD{ std::string n; int w,h,ox,oy,ml,mr,mb,mt; float vel; int tipoVel; std::vector<uint32_t> cuadros; int sep=0; uint32_t masc=0,nmasc=0; int ns[10]={}; std::vector<std::vector<uint8_t>> mpropia; };
struct EventoD{ int tipo,sub,cod; };
struct ObjetoD{ std::string n; int spr,vis,sol,prof,pers,padre,mask; std::vector<EventoD> ev; };
struct InstD{ int x,y,obj,id,cod; float sx,sy,vimg; int img; uint32_t col; float rot; int pre; };
struct TilesetD{ std::string n; uint32_t tpag; int tw,th,bx,by,cols,porTile,cuenta; };
struct AsSpr{ int spr; float x,y; float sx,sy; uint32_t col; float frame,rot; int id=0; float vel=0; bool vis=true; };
struct CapaD{ std::string n; int id,tipo,prof; float x,y,hv,vv; int vis; int spr=-1,hrep=0,vrep=0,estira=0; uint32_t col=0xffffffff; std::vector<int> ids; int tset=-1,tw=0,th=0; std::vector<uint32_t> tiles; int idF=0,idT=0; bool fondo=false,fvis=true; float fimg=0,fvel=0,fex=1,fey=1,tx=0,ty=0; bool tvis=true; std::vector<AsSpr> spr2; };
struct SalaD{ std::string n; int w,h,cod,pers; uint32_t fondo; std::vector<InstD> inst; std::vector<CapaD> capas; };
struct CodigoD{ std::string n; uint32_t ini,largo,desp; };
struct TexD{ uint32_t pos,largo,w,h; };
struct ScriptD{ std::string n; int cod; bool ctor; };
struct VarD{ std::string n; int inst,id; };
struct Datos{
    bool efectos=true; std::vector<uint32_t> marca; // operandos que son funciones
    std::vector<uint8_t> d; std::map<std::string,std::pair<uint32_t,uint32_t>> C; std::string ruta;
    std::vector<SpriteD> spr; std::vector<ObjetoD> obj; std::vector<TilesetD> tset; std::vector<uint32_t> salaPos; std::vector<std::string> salaN; std::vector<CodigoD> cod; std::vector<TexD> tex; std::vector<ScriptD> scr; std::vector<VarD> var; std::vector<std::string> fun; std::vector<int> glob; std::vector<std::string> son,sha,fue;
    uint32_t u(uint32_t o) const{ uint32_t v=0; if(o+4<=d.size()) memcpy(&v,&d[o],4); return v; }
    int s(uint32_t o) const{ return (int)u(o); } float f(uint32_t o) const{ float v=0; if(o+4<=d.size()) memcpy(&v,&d[o],4); return v; }
    std::string txt(uint32_t p) const{ if(p<4||p>=d.size()) return ""; uint32_t n=u(p-4); return p+n<=d.size()?std::string((const char*)&d[p],n):""; }
    std::vector<uint32_t> lista(uint32_t b) const{ std::vector<uint32_t> r; if(!b) return r; uint32_t n=u(b); if(n>200000) return r; for(uint32_t i=0;i<n;i++) r.push_back(u(b+4+4*i)); return r; }
    bool abrir(const std::string& ruta,std::string& err);
    SalaD sala(int i) const;
    std::vector<Trozo> extra; Trozo trozo(uint32_t p) const{ Trozo t{}; if(p>=0xF0000000u){ p-=0xF0000000u; if(p<extra.size()) return extra[p]; t.tex=-1; return t; } if(p&&p+22<=d.size()) memcpy(&t,&d[p],22); return t; }
    bool textura(int i,std::vector<uint8_t>& rgba,int& w,int& h) const;   // BZ2 + QOI de GameMaker
};
