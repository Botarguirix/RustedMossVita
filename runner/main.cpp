#include <map>
// Runner: ejecuta el data.win original del usuario.
#include "gfx.h"
#include "../comun/plat.h"
#include <algorithm>
#include <cstdlib>
using namespace plat; void presentaJuego(); void ponMando(const Mando&); void pasoTemporizadores();
// Guion de pruebas: "60=CRUZ,90=ABA:20" pulsa el boton en ese paso (y lo mantiene N pasos)
void sonidoFuera(); void perfil(bool);
static void mirar(const std::string& q){ static std::map<std::string,std::string> antes; size_t p=0; while(p<q.size()){ size_t f=q.find(',',p); if(f==std::string::npos) f=q.size(); std::string s=q.substr(p,f-p); p=f+1; size_t d=s.find('.'); if(d==std::string::npos) continue; std::string o=s.substr(0,d),n=s.substr(d+1); Obj* z=nullptr; if(o=="global") z=R.global.obj(); else for(auto& i:R.insts) if(R.D.obj[((Inst*)i.b)->o].n==o){ z=(Obj*)i.b; break; } std::string t="-"; if(z) try{ t=R.leer(z,R.id(n),true).str().substr(0,160); }catch(...){ t="?"; } if(antes[s]!=t){ antes[s]=t; registro("[mira] paso %d %s = %s\n",(int)R.pasos,s.c_str(),t.c_str()); } } }
static void guiado(const std::string& g,int paso,Mando& m){ static uint32_t antes=0; if(g.empty()) return; static const std::pair<const char*,uint32_t> B[]={{"ARR",ARR},{"ABA",ABA},{"IZQ",IZQ},{"DER",DER},{"CRUZ",CRUZ},{"CIRC",CIRC},{"CUAD",CUAD},{"TRI",TRI},{"L",BOT_L},{"R",BOT_R},{"START",START},{"SELECT",SELECT},{"L2",GAT_L},{"R2",GAT_R}}; uint32_t b=0; size_t p=0; m.rx=m.ry=0; m.mb=0; while(p<g.size()){ size_t f=g.find(',',p); if(f==std::string::npos) f=g.size(); std::string s=g.substr(p,f-p); p=f+1; size_t e=s.find('='),d=s.find(':'); if(e==std::string::npos) continue; int i=atoi(s.c_str()),n=d==std::string::npos?3:atoi(s.c_str()+d+1); std::string k=s.substr(e+1,(d==std::string::npos?s.size():d)-e-1); { size_t r=s.find('*'); if(r!=std::string::npos){ int v=atoi(s.c_str()+r+1),c=std::max(1,atoi(s.c_str()+s.find('/',r)+1)); if(paso>=i&&paso<i+v*c) i+=(paso-i)/c*c; } } if(paso>=i&&paso<i+n){ for(auto& x:B) if(k==x.first) b|=x.second; if(k[0]=='@'){ m.mx=(float)atof(k.c_str()+1); size_t y=k.find('x'); if(y!=std::string::npos) m.my=(float)atof(k.c_str()+y+1); m.mb=1; } if(k=="RDER") m.rx=1; if(k=="RIZQ") m.rx=-1; if(k=="RARR") m.ry=-1; if(k=="RABA") m.ry=1; if(k=="LDER") m.lx=1; if(k=="LIZQ") m.lx=-1; } } m.pulsado=b&~antes; m.b=b; antes=b; }
// Recorrido de salas (guia comun de VitaComun): desde el paso INI entra en cada sala, descarta 60 cuadros, mide N y escribe una linea [recorrido]
struct Recorre{ int ini=0,n=60,i=0,c=-1,perdidos=0; double t0=0,antes=0,carga=0,suma=0,peor=0,logica=0,dibujo=0;
    bool paso(int p){ if(!ini||p<ini) return true; double ah=plat::segundos(); int total=(int)R.D.salaPos.size(); if(c<0){ if(i>=total){ plat::registro("[recorrido] fin\n"); return false; } R.irA=i; t0=ah; c=0; suma=peor=logica=dibujo=0; perdidos=0; } return true; }
    void cuadro(int p,double l,double d){ if(!ini||p<ini||c<0) return; double ah=plat::segundos(),ms=(ah-antes)*1000; antes=ah; c++; if(c==1){ carga=(ah-t0)*1000; return; } if(c<=61) return; suma+=ms; if(ms>peor) peor=ms; if(ms>25) perdidos++; logica+=l*1000; dibujo+=d*1000; if(c<61+n) return;
        double m=suma/n,fps=m>0?1000/m:0; plat::registro("[recorrido] %d/%d sala %s: carga %.0f ms, %.1f fps, media %.2f ms, peor %.2f ms, %d frames perdidos (>25 ms), logica %.2f ms, dibujo %.2f ms, %d dibujos [%s]\n",i+1,(int)R.D.salaPos.size(),R.S.n.c_str(),carga,fps,m,peor,perdidos,logica/n,dibujo/n,gfx::gDib,fps>=55?"ok":"lenta"); i++; c=-1; } };
int main(int n,char** v){ std::string ruta,e; Recorre rec; int pasos=0,sala=0; const char* cap=nullptr; int cada=0,espia=-1; std::string guion,mira,llama; int gp=0,g0=0,g1=0,gn=4; (void)cada;
std::vector<std::string> ar;
#ifdef __vita__
    // prueba.txt (opcional): las mismas opciones que en PC, una por linea
    (void)n;(void)v; ruta=guardado("data.win"); if(FILE* f=fopen(guardado("prueba.txt").c_str(),"r")){ char l[1024]; while(fgets(l,sizeof l,f)){ std::string s=l; while(!s.empty()&&(unsigned char)s.back()<=32) s.pop_back(); if(!s.empty()) ar.push_back(s); } fclose(f); }
#else
    if(n<2){ puts("uso: musgo data.win [--pasos N] [--sala N] [--captura f.bmp]"); return 2; } ruta=v[1]; for(int i=2;i<n;i++) ar.push_back(v[i]);
#endif
    for(size_t i=0;i+1<ar.size();i+=2){ std::string o=ar[i]; const char* w=ar[i+1].c_str(); if(o=="--pasos") pasos=atoi(w); if(o=="--sala") sala=atoi(w); if(o=="--captura") cap=w; if(o=="--cada") cada=atoi(w); if(o=="--espia") espia=atoi(w); if(o=="--mando") guion=w; if(o=="--mira") mira=w; if(o=="--llama") llama=w; if(o=="--recorrido") sscanf(w,"%d,%d",&rec.ini,&rec.n); if(o=="--desde") rec.i=atoi(w); if(o=="--mide") gMideGl=atoi(w)!=0; if(o=="--sin"){ std::string q=w; gSinVbo=q.find("vbo")!=std::string::npos; gSinUni=q.find("uni")!=std::string::npos; gSinSimple=q.find("simple")!=std::string::npos; } if(o=="--gira") sscanf(w,"%d,%d,%d,%d",&gp,&g0,&g1,&gn); }
#ifndef __vita__
    if(pasos) sinEspera();
#endif
    if(!iniciar("Runner")) return 1; double t=segundos(); if(!R.abrir(ruta,e)){ registro("[error] %s\n",e.c_str()); Mando m; for(int i=0;i<300&&cuadro(m);i++){ limpiar(.4f,.05f,.05f); presentar(); } cerrar(); return 1; } registro("[datos] abierto en %.2f s\n",segundos()-t);
#ifdef PERFIL
    perfil(false);
#endif
    if(!gfx::iniciar()){ registro("[error] sin graficos\n"); cerrar(); return 1; } gfx::prepara(); t=segundos(); R.globales(); registro("[vm] globales en %.2f s\n",segundos()-t); R.entrar(sala); Mando m; double tl=0,td=0,tp=0; int64_t i0=R.instr;
    
    while(!R.fin&&cuadro(m)){
#ifdef PERFIL
        if(R.pasos==pasos-600) perfil(false); if(R.pasos==pasos-1) perfil(true);
#endif
        guiado(guion,(int)R.pasos,m); if(gp&&R.pasos>=gp&&(R.pasos-gp)%gn==0){ int q=g0+(int)(R.pasos-gp)/gn; if(q>=g1) break; R.irA=q; } if(!rec.paso((int)R.pasos)) break; t=segundos(); ponMando(m); pasoTemporizadores(); R.paso(); if(!mira.empty()) mirar(mira); if(!llama.empty()&&R.pasos==atoi(llama.c_str())){ std::string q=llama.substr(llama.find(',')+1); auto f=R.funN.find("gml_Script_"+q); Val y; for(auto& z:R.insts) if(((Inst*)z.b)->viva&&R.D.obj[((Inst*)z.b)->o].n=="oplayer") y=z; if(f==R.funN.end()) registro("[llama] no existe %s\n",q.c_str()); else try{ std::vector<Val> v; Val w=R.llamar(Val::fun(f->second),y,y,v); registro("[llama] %s -> %s\n",q.c_str(),w.str().substr(0,200).c_str()); }catch(Excep& x){ Obj* e=x.v.obj(); registro("[llama] %s falla: %s\n",q.c_str(),(e?e->v[R.id("message")]:x.v).str().c_str()); } } double dl=segundos()-t; tl+=dl; gfx::espia=pasos&&R.pasos==espia; t=segundos(); presentaJuego(); double dd=segundos()-t; td+=dd; if(cada&&R.pasos%cada==0){ char z[32]; snprintf(z,32,"_%05d.bmp",(int)R.pasos); captura((std::string(cap?cap:"cap")+z).c_str()); } if(pasos&&R.pasos>=pasos){ if(cap) captura(cap); break; } t=segundos(); presentar(); tp+=segundos()-t; rec.cuadro((int)R.pasos,dl,dd); if(R.pasos%300==0){ if(gMideGl){ registro("[gl] enviar %.2f ms\n",gTGl*1000/300); gTGl=0; } registro("[tiempo] sala %s, %d instancias, logica %.2f + dibujo %.2f + espera %.2f ms, %d dibujos, %lld instr/paso\n",R.S.n.c_str(),(int)R.insts.size(),tl*1000/300,td*1000/300,tp*1000/300,gfx::gDib,(long long)((R.instr-i0)/300)); tl=td=tp=0; i0=R.instr; } }
    std::vector<std::pair<int,std::string>> f; for(auto& x:R.falta) f.push_back({x.second,x.first}); std::sort(f.rbegin(),f.rend()); if(pasos) for(auto& z:R.insts){ auto* i=(Inst*)z.b; registro("[inst] %s x=%.0f y=%.0f vis=%d act=%d prof=%.0f spr=%d\n",R.D.obj[i->o].n.c_str(),i->x,i->y,i->vis,i->activa,i->prof,i->spr); if(R.insts.size()>80) break; } registro("[gpu] %d dibujos, %d vertices, %d MiB de paginas\n",gfx::gDib,gfx::gVert,(int)(gfx::memTex()>>20)); registro("[resumen] sala %d %s, %d instancias, %lld pasos, %d avisos distintos\n",R.sala,R.S.n.c_str(),(int)R.insts.size(),(long long)R.pasos,(int)f.size()); for(size_t i=0;i<f.size()&&i<60;i++) registro("  %6d  %s\n",f[i].first,f[i].second.c_str()); fflush(stdout); sonidoFuera(); cerrar(); _Exit(0); }
