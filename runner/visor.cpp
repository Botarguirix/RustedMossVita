// Visor de salas: comprueba el lector dibujando capas, tiles y objetos desde los archivos originales.
#include "datos.h"
#include "../comun/plat.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
using namespace plat;
static Datos D; static std::map<int,unsigned> gt; static std::vector<Vert> LO; static int lt=-1;
static void vaciar(){ if(LO.empty()) return; if(!gt.count(lt)){ std::vector<uint8_t> p; int w,h; double t=segundos(); if(gt.size()>=8){ for(auto& x:gt) borrarTextura(x.second); gt.clear(); } bool ok=D.textura(lt,p,w,h); gt[lt]=ok?textura(w,h,p.data()):0; registro("[textura] %d %s %.0f ms\n",lt,ok?"ok":"ERROR",(segundos()-t)*1000); } triangulos(LO.data(),(int)LO.size(),gt[lt]); LO.clear(); }
static void quad(int t,const float* x,const float* y,float u0,float v0,float u1,float v1,uint32_t c){ if(t!=lt){ vaciar(); lt=t; } float W=D.tex[t].w,H=D.tex[t].h; if(!W||!H) return; float u[4]={u0,u1,u1,u0},v[4]={v0,v0,v1,v1}; for(int i:{0,1,2,0,2,3}) LO.push_back({x[i],y[i],u[i]/W,v[i]/H,(uint8_t)c,(uint8_t)(c>>8),(uint8_t)(c>>16),(uint8_t)(c>>24)}); }
static void sprite(int s,int f,float x,float y,float sx,float sy,float rot,uint32_t c,float z){ if(s<0||s>=(int)D.spr.size()||D.spr[s].cuadros.empty()) return; auto& S=D.spr[s]; Trozo t=D.trozo(S.cuadros[(unsigned)f%S.cuadros.size()]); if(t.tex<0||t.tex>=(int)D.tex.size()) return;
    float a=-rot*0.0174533f,co=cosf(a),si=sinf(a),l=(t.tx-S.ox)*sx,r=(t.tx+t.tw-S.ox)*sx,u=(t.ty-S.oy)*sy,d=(t.ty+t.th-S.oy)*sy,px[4]={l,r,r,l},py[4]={u,u,d,d},X[4],Y[4]; for(int i=0;i<4;i++){ X[i]=(x+px[i]*co-py[i]*si)*z; Y[i]=(y+px[i]*si+py[i]*co)*z; } quad(t.tex,X,Y,t.x,t.y,t.x+t.w,t.y+t.h,c); }
static void dibujar(const SalaD& s,float cx,float cy,float z){ std::vector<const CapaD*> o; for(auto& c:s.capas) if(c.vis) o.push_back(&c); std::stable_sort(o.begin(),o.end(),[](auto a,auto b){ return a->prof>b->prof; }); std::map<int,const InstD*> in; for(auto& i:s.inst) in[i.id]=&i;
    for(auto c:o){ if(c->tipo==1&&c->spr>=0) sprite(c->spr,0,c->x-cx,c->y-cy,1,1,0,c->col,z);
        if(c->tipo==4&&!c->tiles.empty()&&c->tset>=0){ auto& T=D.tset[c->tset]; Trozo t=D.trozo(T.tpag); if(T.tw&&T.cols&&t.tex>=0) for(int j=0;j<c->th;j++) for(int i=0;i<c->tw;i++){ uint32_t v=c->tiles[j*c->tw+i],k=v&0x7ffff; if(!k) continue; float x=(i*T.tw+c->x-cx)*z,y=(j*T.th+c->y-cy)*z,w=T.tw*z,h=T.th*z; if(x>960||y>544||x+w<0||y+h<0) continue; float u=t.x-t.tx+(k%T.cols)*(T.tw+2*T.bx)+T.bx,q=t.y-t.ty+(k/T.cols)*(T.th+2*T.by)+T.by; float X[4]={x,x+w,x+w,x},Y[4]={y,y,y+h,y+h}; if(v&0x40000000){ float a=X[3],b=Y[3]; for(int m=3;m;m--){ X[m]=X[m-1]; Y[m]=Y[m-1]; } X[0]=a;Y[0]=b; float A=X[0],B=Y[0]; (void)A;(void)B; }
                    float u0=u,u1=u+T.tw,v0=q,v1=q+T.th; if(v&0x10000000) std::swap(u0,u1); if(v&0x20000000) std::swap(v0,v1); quad(t.tex,X,Y,u0,v0,u1,v1,0xffffffff); } }
        if(c->tipo==3) for(auto& a:c->spr2) sprite(a.spr,(int)a.frame,a.x-cx,a.y-cy,a.sx,a.sy,a.rot,a.col,z);
        if(c->tipo==2) for(int id:c->ids) if(in.count(id)){ auto& i=*in[id]; if(i.obj>=0&&D.obj[i.obj].vis) sprite(D.obj[i.obj].spr,i.img,i.x-cx,i.y-cy,i.sx,i.sy,i.rot,i.col,z); } }
    vaciar(); }
int visor(const std::string& ruta,int sala,const char* cap){ std::string e; double t=segundos(); if(!D.abrir(ruta,e)){ registro("[error] %s\n",e.c_str()); return 1; }
    registro("[datos] %d sprites, %d objetos, %d salas, %d codigos, %d texturas; %.0f MB en memoria, %.2f s\n",(int)D.spr.size(),(int)D.obj.size(),(int)D.salaPos.size(),(int)D.cod.size(),(int)D.tex.size(),D.d.size()/1048576.,segundos()-t);
    SalaD s=D.sala(sala); auto info=[&]{ int nt=0; for(auto& c:s.capas) nt+=!c.tiles.empty(); registro("[sala] %d %s %dx%d, %d instancias, %d capas (%d de tiles)\n",sala,s.n.c_str(),s.w,s.h,(int)s.inst.size(),(int)s.capas.size(),nt); }; info();
    if(!iniciar("Runner - visor")) return 1; float cx=0,cy=0,z=2; Mando m; int n=0;
    while(cuadro(m)){ if(m.pulsado&(BOT_L|BOT_R)){ sala=(sala+(m.pulsado&BOT_R?1:(int)D.salaPos.size()-1))%D.salaPos.size(); s=D.sala(sala); cx=cy=0; info(); } if(m.pulsado&TRI) z=z==2?1:2;
        float v=m.b&CUAD?14:5; if(m.b&IZQ) cx-=v; if(m.b&DER) cx+=v; if(m.b&ARR) cy-=v; if(m.b&ABA) cy+=v; cx=std::max(0.f,std::min(cx,(float)s.w)); cy=std::max(0.f,std::min(cy,(float)s.h));
        limpiar((s.fondo&255)/255.f,(s.fondo>>8&255)/255.f,(s.fondo>>16&255)/255.f); dibujar(s,cx,cy,cap?std::min(2.f,std::max(960.f/s.w,.25f)):z); if(cap&&n++>1){ captura(cap); break; } presentar(); }
    cerrar(); return 0; }
#ifdef VISOR_MAIN
int main(int a,char** v){
#ifdef __vita__
    (void)a;(void)v; return visor(guardado("data.win"),3,nullptr);
#else
    if(a<2){ puts("uso: visor data.win [sala] [captura.bmp]"); return 2; } return visor(v[1],a>2?atoi(v[2]):3,a>3?v[3]:nullptr);
#endif
}
#endif
