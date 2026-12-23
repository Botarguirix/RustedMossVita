#include <map>
// Runner: ejecuta el data.win original del usuario.
#include "gfx.h"
#include "../comun/plat.h"
#include "extra.h"
#include <algorithm>
#include <cstdlib>
extern bool gSalto;
using namespace plat; void presentaJuego(); void presentaQuieto(bool primera); void ponMando(const Mando&); void pasoTemporizadores();
// Guion de pruebas: "60=CRUZ,90=ABA:20" pulsa el boton en ese paso (y lo mantiene N pasos)
void sonidoFuera(); void perfil(bool);
// Vigia (solo Vita): si el juego deja de avanzar, anota en que codigo esta para poder arreglarlo
#ifdef __vita__
static void vigia(){ int64_t antes=-1,in0=0; int quieto=0; for(;;){ plat::duerme(1000); int64_t p=R.pasos; if(p!=antes||p==0){ antes=p; quieto=0; in0=R.instr; continue; } if(++quieto%5==0&&quieto<=30){ int c=R.codAct; registro("[vigia] %d s sin avanzar: sala %d, codigo %s, %lld instrucciones desde que paro\n",quieto,R.sala,c>=0&&c<(int)R.D.cod.size()?R.D.cod[c].n.c_str():"(motor)",(long long)(R.instr-in0)); } } }
#endif
static void mirar(const std::string& q){ static std::map<std::string,std::string> antes; size_t p=0; while(p<q.size()){ size_t f=q.find(',',p); if(f==std::string::npos) f=q.size(); std::string s=q.substr(p,f-p); p=f+1; size_t d=s.find('.'); if(d==std::string::npos) continue; std::string o=s.substr(0,d),n=s.substr(d+1); Obj* z=nullptr; if(o=="global") z=R.global.obj(); else for(auto& i:R.insts) if(R.D.obj[((Inst*)i.b)->o].n==o){ z=(Obj*)i.b; break; } std::string t="-"; if(z) try{ t=R.leer(z,R.id(n),true).str().substr(0,160); }catch(...){ t="?"; } if(antes[s]!=t){ antes[s]=t; registro("[mira] paso %d %s = %s\n",(int)R.pasos,s.c_str(),t.c_str()); } } }
static void guiado(const std::string& g,int paso,Mando& m){ static uint32_t antes=0; if(g.empty()) return; static const std::pair<const char*,uint32_t> B[]={{"ARR",ARR},{"ABA",ABA},{"IZQ",IZQ},{"DER",DER},{"CRUZ",CRUZ},{"CIRC",CIRC},{"CUAD",CUAD},{"TRI",TRI},{"L",BOT_L},{"R",BOT_R},{"START",START},{"SELECT",SELECT},{"L2",GAT_L},{"R2",GAT_R}}; uint32_t b=0; size_t p=0; m.rx=m.ry=0; m.mb=0; while(p<g.size()){ size_t f=g.find(',',p); if(f==std::string::npos) f=g.size(); std::string s=g.substr(p,f-p); p=f+1; size_t e=s.find('='),d=s.find(':'); if(e==std::string::npos) continue; int i=atoi(s.c_str()),n=d==std::string::npos?3:atoi(s.c_str()+d+1); std::string k=s.substr(e+1,(d==std::string::npos?s.size():d)-e-1); { size_t r=s.find('*'); if(r!=std::string::npos){ int v=atoi(s.c_str()+r+1),c=std::max(1,atoi(s.c_str()+s.find('/',r)+1)); if(paso>=i&&paso<i+v*c) i+=(paso-i)/c*c; } } if(paso>=i&&paso<i+n){ for(auto& x:B) if(k==x.first) b|=x.second; if(k[0]=='@'){ m.mx=(float)atof(k.c_str()+1); size_t y=k.find('x'); if(y!=std::string::npos) m.my=(float)atof(k.c_str()+y+1); m.mb=1; } if(k=="RDER") m.rx=1; if(k=="RIZQ") m.rx=-1; if(k=="RARR") m.ry=-1; if(k=="RABA") m.ry=1; if(k=="LDER") m.lx=1; if(k=="LIZQ") m.lx=-1; } } m.pulsado=b&~antes; m.b=b; antes=b; }
// Recorrido de salas (guia comun de VitaComun): desde el paso INI entra en cada sala, descarta 60 cuadros, mide N y escribe una linea [recorrido]
struct Recorre{ int nPasos=0; double pausa=0,oculto=0; int nOculto=0; double retraso=0; int pant=0; int ini=0,n=60,i=0,c=-1,perdidos=0; double t0=0,antes=0,carga=0,suma=0,peor=0,logica=0,dibujo=0;
    std::map<std::string,int> av0; std::vector<int> lista; /* --salas a,b,c: solo esas */
    // pone al jugador en el cuadro del mapa de esa sala: el juego decide con el que zona es (map_data_[sala][0].xx/yy)
    static void mapa(int i){ Obj* g=R.global.obj(); auto q=g->v.find(R.id("map_data_")); if(q==g->v.end()||!q->second.arr()) return; auto& f=q->second.arr()->v; if(i>=(int)f.size()||!f[i].arr()||f[i].arr()->v.empty()) return; Obj* o=f[i].arr()->v[0].obj(); if(!o) return; auto x=o->v.find(R.id("xx")),y=o->v.find(R.id("yy")); if(x==o->v.end()||y==o->v.end()) return; g->v[R.id("player_map_x_")]=x->second.num(); g->v[R.id("player_map_y_")]=y->second.num(); }
    // --pon 1: al saltar de sala el juego no trae a la jugadora; se crea junto a la primera puerta, hacia dentro
    bool pon=false; void ponla(){ Inst* d=nullptr; for(auto& z:R.insts){ auto* i=(Inst*)z.b; if(!i->viva) continue; const std::string& n=R.D.obj[i->o].n; if(n=="oplayer") return; if(!d&&(n=="oroom_transition"||n=="oroom_goer"||n=="ospawn_point"||n=="obossrush_player_spawn"||n=="par_door")) d=i; } int o=-1; for(size_t k=0;k<R.D.obj.size();k++) if(R.D.obj[k].n=="oplayer") o=(int)k; if(o<0) return; double x=d?d->x:R.S.w/2,y=d?d->y:R.S.h/2; x=std::min(std::max(x,40.0),R.S.w-40.0); y=std::min(std::max(y,40.0),R.S.h-60.0); { Inst* q=R.crear(o,x,y,0); Val vq(T_OBJ,q); R.evento(q,14,0); R.evento(q,0,0); } plat::registro("[pon] %s en %.0f,%.0f (%s)\n",R.S.n.c_str(),x,y,d?R.D.obj[d->o].n.c_str():"centro"); }
    // errores nuevos de esta sala, con cuantas veces
    void fallos(){ for(auto& z:R.falta){ auto a=av0.find(z.first); int d=z.second-(a==av0.end()?0:a->second); if(d>0) plat::registro("[fallo] %s x%d %s\n",R.S.n.c_str(),d,z.first.c_str()); } }
    bool paso(int p){ if(!ini||p<ini) return true; double ah=plat::segundos(); int total=lista.empty()?(int)R.D.salaPos.size():(int)lista.size(); if(c<0){ if(i>=total){ plat::registro("[recorrido] fin\n"); return false; } { int q=lista.empty()?i:lista[i]; R.irA=q; mapa(q); } av0=R.falta; t0=ah; c=0; suma=peor=logica=dibujo=0; perdidos=nPasos=0; } return true; }
    void cuadro(int p,double l,double d){ if(!ini||p<ini||c<0) return; double ah=plat::segundos(),ms=(ah-antes)*1000-pausa; pausa=0; antes=ah; c++; int np=std::max(1,p-pant); pant=p; double todo=ms; if(np>1) ms/=np; if(c==1){ carga=(ah-t0)*1000; if(pon) ponla(); return; } if(c<=61){ gTGl=gTFbo=gTLim=0; gNGl=gNFbo=gNEng=gNLim=0; oculto=0; nOculto=0; return; } suma+=todo; nPasos+=np; /* por paso, no por imagen: si no, con dibujo a la mitad sale menos de lo real */ if(ms>peor) peor=ms; if(ms>25) perdidos++; logica+=l*1000; dibujo+=d*1000; if(c<61+n) return;
        double m=suma/std::max(1,nPasos),fps=m>0?1000/m:0; if(gMideGl) plat::registro("[gl] por imagen: enviar %.2f ms (%.0f), cambiar superficie %.2f ms (%.0f, enganches %.0f), limpiar %.2f ms (%.0f)\n",gTGl*1000/n,(double)gNGl/n,gTFbo*1000/n,(double)gNFbo/n,(double)gNEng/n,gTLim*1000/n,(double)gNLim/n); plat::registro("[recorrido] %d/%d sala %s: carga %.0f ms, %.1f fps, media %.2f ms, peor %.2f ms, %d frames perdidos (>25 ms), logica %.2f ms, dibujo %.2f ms, %d dibujos, oculto %.2f ms (%d, retraso %.0f), %.1f imagenes/s [%s]\n",i+1,lista.empty()?(int)R.D.salaPos.size():(int)lista.size(),R.S.n.c_str(),carga,fps,m,peor,perdidos,logica/n,dibujo/n,gfx::gDib,nOculto?oculto*1000/nOculto:0.,nOculto,retraso,suma>0?n*1000./suma:0.,fps>=55?"ok":"lenta"); fallos(); i++; c=-1; } };
static bool foto(const char* f){ gfx::paraCaptura(); return captura(f); }
int main(int n,char** v){ int ventana=600; /* pasos que mide el perfil antes de acabar */ std::string ruta,e; Recorre rec; int pasos=0,sala=0; const char* cap=nullptr; int cada=0,espia=-1; std::string guion,mira,llama; int gp=0,g0=0,g1=0,gn=4; (void)cada;
std::vector<std::string> ar;
#ifdef __vita__
    // prueba.txt (opcional): las mismas opciones que en PC, una por linea
    (void)n;(void)v; ruta=guardado("data.win"); if(FILE* f=fopen(guardado("prueba.txt").c_str(),"r")){ char l[1024]; while(fgets(l,sizeof l,f)){ std::string s=l; while(!s.empty()&&(unsigned char)s.back()<=32) s.pop_back(); if(!s.empty()) ar.push_back(s); } fclose(f); }
#else
    if(n<2){ puts("uso: musgo data.win [--pasos N] [--sala N] [--captura f.bmp]"); return 2; } ruta=v[1]; for(int i=2;i<n;i++) ar.push_back(v[i]);
#endif
    for(size_t i=0;i+1<ar.size();i+=2){ std::string o=ar[i]; const char* w=ar[i+1].c_str(); if(o=="--pasos") pasos=atoi(w); if(o=="--sala") sala=atoi(w); if(o=="--captura") cap=w; if(o=="--cada") cada=atoi(w); if(o=="--espia") espia=atoi(w); if(o=="--mando") guion=w; if(o=="--mira") mira=w; if(o=="--llama") llama=w; if(o=="--recorrido") sscanf(w,"%d,%d",&rec.ini,&rec.n); if(o=="--desde") rec.i=atoi(w); if(o=="--salas") for(const char* q=w;*q;){ rec.lista.push_back(atoi(q)); while(*q&&*q!=',') q++; if(*q) q++; } if(o=="--pon") rec.pon=atoi(w)!=0; if(o=="--mide") gMideGl=atoi(w)!=0; if(o=="--ventana") ventana=atoi(w); if(o=="--sin"){ std::string q=w; gSinVbo=q.find("vbo")!=std::string::npos; gSinHilo=q.find("hilo")!=std::string::npos; gSinUni=q.find("uni")!=std::string::npos; gSinSimple=q.find("simple")!=std::string::npos; } if(o=="--gira") sscanf(w,"%d,%d,%d,%d",&gp,&g0,&g1,&gn); }
#ifndef __vita__
    if(pasos) sinEspera();
#endif
    if(!iniciar("Runner")) return 1; if(!gfx::iniciar()){ registro("[error] sin graficos\n"); cerrar(); return 1; } gfx::inicio(); double t=segundos(); if(!R.abrir(ruta,e)){ registro("[error] %s\n",e.c_str()); Mando m; for(int i=0;i<300&&cuadro(m);i++){ limpiar(.4f,.05f,.05f); presentar(); } cerrar(); return 1; } registro("[datos] abierto en %.2f s\n",segundos()-t);
#ifdef PERFIL
    perfil(false);
#endif
    gfx::prepara(); t=segundos(); extra::antes(); ponAtajos(); R.globales(); registro("[vm] globales en %.2f s\n",segundos()-t); extra::iniciar(rec.ini!=0);
#ifdef __vita__
    hilo(vigia,2);
#endif
    R.entrar(sala); Mando m; int64_t pausa=0; bool parado=false; double tAnt=segundos(); double tl=0,td=0,tp=0; int64_t i0=R.instr;
    
    while(!R.fin&&cuadro(m)){
#ifdef PERFIL
        if(R.pasos==pasos-ventana) perfil(false); if(R.pasos==pasos-1) perfil(true);
#endif
        double ahora=segundos(),ms=(ahora-tAnt)*1000; tAnt=ahora; /* tirones: que parte del cuadro anterior tardo */ static double uL=0,uD=0; if(ms>60&&R.pasos>2) registro("[tiron] paso %lld sala %s: %.0f ms (logica %.0f, de ella sala nueva %.0f; dibujo %.0f)\n",(long long)R.pasos,R.S.n.c_str(),ms,uL*1000,R.msSala,uD*1000); R.msSala=0; uD=0; guiado(guion,(int)(R.pasos+pausa),m); if(extra::paso(m,ms)){ pausa++; presentaQuieto(!parado); parado=true; extra::dibuja(); if(cada&&(R.pasos+pausa)%cada==0){ char z[32]; snprintf(z,32,"_%05d.bmp",(int)(R.pasos+pausa)); foto((std::string(cap?cap:"cap")+z).c_str()); } gfx::presenta(); if(pasos&&pausa>20000) break; continue; } parado=false; if(gp&&R.pasos>=gp&&(R.pasos-gp)%gn==0){ int q=g0+(int)(R.pasos-gp)/gn; if(q>=g1) break; R.irA=q; } if(!rec.paso((int)R.pasos)) break; t=segundos(); ponMando(m); pasoTemporizadores(); R.paso(); huella(); if(!mira.empty()) mirar(mira); if(!llama.empty()&&R.pasos==atoi(llama.c_str())){ std::string q=llama.substr(llama.find(',')+1); auto f=R.funN.find("gml_Script_"+q); Val y; for(auto& z:R.insts) if(((Inst*)z.b)->viva&&R.D.obj[((Inst*)z.b)->o].n=="oplayer") y=z; if(f==R.funN.end()) registro("[llama] no existe %s\n",q.c_str()); else try{ std::vector<Val> v; Val w=R.llamar(Val::fun(f->second),y,y,v); registro("[llama] %s -> %s\n",q.c_str(),w.str().substr(0,200).c_str()); }catch(Excep& x){ Obj* e=x.v.obj(); registro("[llama] %s falla: %s\n",q.c_str(),(e?e->v[R.id("message")]:x.v).str().c_str()); } } double dl=segundos()-t; tl+=dl; uL=dl; gfx::espia=pasos&&R.pasos==espia; /* Dibujo a la mitad. "deuda": ms de retraso contra 60 pasos por segundo. Con retraso, el paso no se ensena; con adelanto (dos pasos caben de sobra) se espera, para que el juego no vaya rapido */
        static const bool fuerza=getenv("RM_SALTA")!=nullptr; static int salto2=0; static double deuda=0; deuda=std::max(-17.,std::min(50.,deuda+ms-gPausa-1000./60)); rec.pausa+=gPausa; rec.retraso=deuda; gPausa=0;
#ifdef __vita__
        if(extra::mitad()&&deuda<-2&&!rec.ini){ duerme((int)(-deuda)); }
#endif
        if((fuerza||(extra::mitad()&&deuda>4))&&(!gSalto||(deuda>20&&salto2<1))){ salto2=gSalto?salto2+1:0; /* con mucho retraso se saltan dos seguidos: el juego va antes que la imagen */ gSalto=gfx::mudo=true; double to=segundos(); presentaJuego(); gfx::mudo=false; rec.oculto+=segundos()-to; rec.nOculto++; extra::trasDibujo(m); continue; } gSalto=false; t=segundos(); presentaJuego(); extra::trasDibujo(m); extra::dibuja(); double dd=segundos()-t; td+=dd; uD=dd; if(cada&&R.pasos%cada==0){ char z[32]; snprintf(z,32,"_%05d.bmp",(int)R.pasos); foto((std::string(cap?cap:"cap")+z).c_str()); } if(pasos&&R.pasos>=pasos){ if(cap) foto(cap); break; } t=segundos(); gfx::presenta(); tp+=segundos()-t; rec.cuadro((int)R.pasos,dl,dd); if(R.pasos%300==0){ if(gMideGl){ registro("[gl] enviar %.2f ms\n",gTGl*1000/300); gTGl=0; } registro("[tiempo] sala %s, %d instancias, logica %.2f + dibujo %.2f + espera %.2f ms, %d dibujos, %lld instr/paso\n",R.S.n.c_str(),(int)R.insts.size(),tl*1000/300,td*1000/300,tp*1000/300,gfx::gDib,(long long)((R.instr-i0)/300)); tl=td=tp=0; i0=R.instr; } }
#ifdef PGO_GEN
    plat::pgoVuelca();
#endif
    finCompara();
    std::vector<std::pair<int,std::string>> f; for(auto& x:R.falta) f.push_back({x.second,x.first}); std::sort(f.rbegin(),f.rend()); if(pasos) for(auto& z:R.insts){ auto* i=(Inst*)z.b; registro("[inst] %s x=%.0f y=%.0f vis=%d act=%d prof=%.0f spr=%d\n",R.D.obj[i->o].n.c_str(),i->x,i->y,i->vis,i->activa,i->prof,i->spr); if(R.insts.size()>80) break; } registro("[gpu] %d dibujos, %d vertices, %d MiB de paginas\n",gfx::gDib,gfx::gVert,(int)(gfx::memTex()>>20)); registro("[resumen] sala %d %s, %d instancias, %lld pasos, %d avisos distintos\n",R.sala,R.S.n.c_str(),(int)R.insts.size(),(long long)R.pasos,(int)f.size()); for(size_t i=0;i<f.size()&&i<60;i++) registro("  %6d  %s\n",f[i].first,f[i].second.c_str()); fflush(stdout); sonidoFuera(); cerrar(); _Exit(0); }
