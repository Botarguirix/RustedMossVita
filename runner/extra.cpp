#include "extra.h"
#include "gfx.h"
#include <algorithm>
#include <cstring>
#include <set>
using namespace plat;
void letra(double x,double y,const std::string& s,double esc,uint32_t col,double alfa,int hal); double letraAncho(const std::string& s,double esc);
std::string leeJuego(const std::string& n,bool& ok); bool escribeJuego(const std::string& n,const std::string& t);
namespace extra {
// id y descripcion propia de reserva. Con tools/logros_steam.py se usan los textos oficiales de la copia del jugador (logros_nombres.txt).
struct Lg{ std::string id,nom,des; bool oculto; };
static std::vector<Lg> L={
 {"achi_won_1","Final A","Llegar al final A",true},{"achi_won_2","Final B","Llegar al final B",true},{"achi_won_3","Final C","Llegar al final C",true},{"achi_won_4","Final D","Llegar al final D",true},{"achi_ending_5","Final con pocas piezas","Terminar con 4 piezas de Titania o menos",false},
 {"achi_first_lore","Primera nota","Encontrar una nota escondida",false},{"achi_all_lore","Todas las notas","Leer todas las notas",false},{"achi_all_guns","Todas las armas","Conseguir todas las armas",false},{"achi_silver","Arma al máximo","Mejorar un arma por completo",false},{"achi_all_trinkets","Todos los abalorios","Conseguir todos los abalorios",false},{"achi_all_upgrades","Todas las mejoras","Conseguir todas las mejoras",false},{"achi_all_map","Mapa completo","Descubrir todo el mapa",false},{"achi_all_everything","Juego al 100 %","Completar todo",false},{"achi_full","Todos los logros","Conseguir los demás logros",false},
 {"achi_boss_maya_1","Primer choque con Maya","Recibir el gran láser de Maya",false},{"achi_boss_bonnie","Vencer a Bonnie","",false},{"achi_boss_ameli","Vencer a Ameli","",false},{"achi_boss_elicia","Vencer a Elicia","",false},{"achi_boss_freia","Vencer a Freia","",false},{"achi_boss_cara","Vencer a Guerra","",false},{"achi_boss_theo","Vencer a Pestilencia","",false},{"achi_boss_worm","Vencer al gusano del vacío","",false},{"achi_boss_lenore","Vencer a Lenore","",false},{"achi_boss_spirella","Vencer a Spirella","",false},{"achi_boss_maya_2","Vencer a Maya","",false},{"achi_boss_famine","Vencer a Hambruna","",false},{"achi_boss_face","Vencer al robacaras","",false},{"achi_boss_eli_nell","Eli y Nell","Sobrevivir a su pelea",false},{"achi_all_bosses","Todos los jefes","Vencer a todos los jefes",false},
 {"achi_topclimb_seer","Escalada de la vidente","",false},{"achi_topclimb_ameli","Escalada de Ameli","",false},{"achi_topclimb_sleep","Escalada de Fern","",false},{"achi_topclimb_forest","Escalada del bosque","",false},{"achi_topclimb_final","Escalada de Juni","",false},{"achi_trails","Todas las escaladas","Superar todos los retos de escalada",false},
 {"achi_speedrun_basic","En dos horas","Terminar en menos de 2 horas",false},{"achi_speedrun_hard","En quince minutos","Llegar a lo más hondo en 15 minutos",false},{"achi_speedrun_0","Contrarreloj A","Final A en contrarreloj, bajo el tiempo",false},{"achi_speedrun_1","Contrarreloj C","Final C en contrarreloj, bajo el tiempo",false},{"achi_speedrun_2","Contrarreloj D","Final D en contrarreloj, sin dar piezas",false},
 {"achi_non_linear","Por otro camino","Primera pieza de Titania con Maya",false},{"achi_shortcut","Sin hablar","Terminar sin hablar con la vidente",false},{"achi_tea_party","Hora del té","Unirse a la fiesta del té",true},{"achi_resurected","La reina vuelve","Reconstruir a Titania",true},{"achi_quest_abby","Regalo de Abby","Recibir su regalo",false},{"achi_face_box","La cara","Devolver la cara",false}};
static std::set<std::string> ganados; static bool noGuarda=false;
static int iconos=0,panel=1,verFps=0,modsJuego=0;                 // iconos 0 Vita 1 Xbox; panel 0 no 1 arriba 2 entero 3 delante
static bool abierto=false,lista=false,suelta=false,modsCambio=false; static int cur=0,arriba=0; static double avisoT=0,msM=16.7; static std::vector<std::string> avisos;
static std::vector<uint32_t> oriX,oriV; static int sX=-1;

static std::vector<std::string> trozos(const std::string& s,char c){ std::vector<std::string> r; size_t p=0; for(;;){ size_t q=s.find(c,p); r.push_back(s.substr(p,q==std::string::npos?q:q-p)); if(q==std::string::npos) return r; p=q+1; } }
static void guarda(){ if(noGuarda) return; char b[160]; snprintf(b,160,"iconos=%d\npanel=%d\nfps=%d\n",iconos,panel,verFps); escribeJuego("mods.ini",b); }
static void guardaLogros(){ if(noGuarda) return; std::string t; for(auto& x:ganados) t+=x+"\n"; if(!escribeJuego("logros.txt",t)) registro("[logro] no se pudo guardar\n"); }
// El panel trasero de la consola visto por detras, con la mitad que hace de gatillo rellena
static uint32_t panelIcono(bool der){ static const char* D[16]={"................","................","................","..############..",".#............#.","#..aaaa..bbbb..#","#..aaaa..bbbb..#","#..aaaa..bbbb..#","#..aaaa..bbbb..#","#..............#",".#............#.","..############..","................","................","................","................"};
    std::vector<uint8_t> p(16*16*4,0); for(int y=0;y<16;y++) for(int x=0;x<16;x++){ char c=D[y][x]; bool borde=(c=='a'||c=='b')&&(x==3||x==6||x==9||x==12||y==5||y==8); if(c=='#'||(c==(der?'b':'a'))||((c=='a'||c=='b')&&borde&&(x+y)%2==0)) memset(&p[(y*16+x)*4],255,4); }
    Trozo t{}; t.w=t.tw=t.bw=t.h=t.th=t.bh=16; t.tex=(int16_t)gfx::nueva(16,16,p.data()); R.D.extra.push_back(t); return 0xF0000000u+(uint32_t)R.D.extra.size()-1; }
static void aplica(){ if(sX>=0) R.D.spr[sX].cuadros=iconos?oriX:oriV; ponTactil(panel); }

void iniciar(bool prueba){ noGuarda=prueba; bool ok; std::string t=leeJuego("logros.txt",ok); if(ok) for(auto& x:trozos(t,'\n')){ std::string s=x; while(!s.empty()&&s.back()<=32) s.pop_back(); if(!s.empty()) ganados.insert(s); }
    t=leeJuego("logros_nombres.txt",ok); if(ok) for(auto& x:trozos(t,'\n')){ auto c=trozos(x,'\t'); if(c.size()<3) continue; for(auto& l:L) if(l.id==c[0]){ l.nom=c[1]; l.des=c[2]; if(c.size()>3) l.oculto=c[3][0]=='1'; } }
    t=leeJuego("mods.ini",ok); if(ok) for(auto& x:trozos(t,'\n')){ size_t q=x.find('='); if(q==std::string::npos) continue; std::string k=x.substr(0,q); int v=atoi(x.c_str()+q+1); if(k=="iconos") iconos=v==1; if(k=="panel"&&v>=0&&v<4) panel=v; if(k=="fps") verFps=v==1; }
    t=leeJuego("mods/meta_info.ini",ok); size_t q=t.find("mod_enabled"); if(!ok) modsJuego=-1; else if(q!=std::string::npos&&(q=t.find('=',q))!=std::string::npos){ q++; while(q<t.size()&&(t[q]==' '||t[q]=='"')) q++; modsJuego=q<t.size()&&t[q]=='1'; }
    int sV=-1; for(size_t i=0;i<R.D.spr.size();i++){ if(R.D.spr[i].n=="sgamepad_input") sX=(int)i; if(R.D.spr[i].n=="sgamepad_input_ps4") sV=(int)i; }
    if(sX>=0&&sV>=0&&R.D.spr[sX].cuadros.size()==22&&R.D.spr[sV].cuadros.size()==22){ oriX=R.D.spr[sX].cuadros; oriV=R.D.spr[sV].cuadros; oriV[5]=panelIcono(false); oriV[7]=panelIcono(true); } else sX=-1;
    aplica(); registro("[extra] %d de %d logros, iconos %d, panel %d, mods del juego %d\n",(int)ganados.size(),(int)L.size(),iconos,panel,modsJuego); }
bool logro(const std::string& id){ return ganados.count(id)>0; }
void gana(const std::string& id){ if(!ganados.insert(id).second) return; guardaLogros(); std::string n=id; for(auto& l:L) if(l.id==id) n=l.nom; avisos.push_back(n); registro("[logro] %s\n",id.c_str()); }

static void cambiaMods(){ bool ok; std::string t=leeJuego("mods/meta_info.ini",ok); size_t q=t.find("mod_enabled"); if(!ok||q==std::string::npos) return; size_t f=t.find('\n',q); if(f==std::string::npos) f=t.size(); t.replace(q,f-q,std::string("mod_enabled = ")+(modsJuego?"0":"1")+(f&&t[f-1]=='\r'?"\r":"")); if(!noGuarda&&escribeJuego("mods/meta_info.ini",t)){ modsJuego=!modsJuego; modsCambio=!modsCambio; } }
static const int OPC=6;
static void toca(int o,int d){ if(o==0){ if(d==0){ lista=true; arriba=0; } return; } int s=d<0?-1:1; if(o==1) iconos=!iconos; if(o==2) panel=(panel+s+4)%4; if(o==3) verFps=!verFps; if(o==4){ if(modsJuego>=0) cambiaMods(); return; } if(o==5){ if(d==0) abierto=false; return; } aplica(); guarda(); }
bool paso(Mando& m,double ms){ static double rep=0; static uint32_t ult=0; msM+=(std::min(ms,200.)-msM)*.05; if(!avisos.empty()){ avisoT+=ms/1000; if(avisoT>4){ avisos.erase(avisos.begin()); avisoT=0; } }
    if(!abierto){ if(suelta){ if(m.b) { m.b=m.pulsado=0; m.mb=0; return false; } suelta=false; } if((m.b&SELECT)&&(m.b&START)&&(m.pulsado&(SELECT|START))){ abierto=true; lista=false; cur=0; m.pulsado=0; ult=m.b; rep=0; return true; } return false; }
    uint32_t p=m.b&~ult; if(m.ly<-.6f) p|=0; uint32_t dir=m.b&(ARR|ABA|IZQ|DER); if(dir&&dir==(ult&(ARR|ABA|IZQ|DER))){ rep+=ms; if(rep>350){ p|=dir&(ARR|ABA); rep-=90; } } else rep=0; ult=m.b;
    if(lista){ int N=(int)L.size(),V=7; if(p&ARR) arriba--; if(p&ABA) arriba++; if(p&(IZQ|BOT_L)) arriba-=V; if(p&(DER|BOT_R)) arriba+=V; arriba=std::max(0,std::min(arriba,N-V)); if(p&(CIRC|CRUZ)) lista=false; }
    else{ if(p&ARR) cur=(cur+OPC-1)%OPC; if(p&ABA) cur=(cur+1)%OPC; if(p&IZQ) toca(cur,-1); if(p&DER) toca(cur,1); if(p&CRUZ) toca(cur,0); if((p&CIRC)||((p&(SELECT|START))&&(m.b&SELECT)&&(m.b&START))) abierto=false; }
    if(!abierto) suelta=true; m.b=m.pulsado=0; m.mb=0; return true; }

static void caja(float x,float y,float w,float h,uint32_t c,int al){ uint8_t r=c&255,g=c>>8&255,b=c>>16&255,a=(uint8_t)al; gfx::V v[6]={{x,y,0,0,0,r,g,b,a},{x+w,y,0,1,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y,0,0,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y+h,0,0,1,r,g,b,a}}; gfx::tri(-1,v,6); }
static void marco(float x,float y,float w,float h){ caja(x,y,w,h,0x5f6b52,255); caja(x+3,y+3,w-6,h-6,0x100d0a,245); }
static const uint32_t ORO=0x40a0ff,CLARO=0xe0f0f0,GRIS=0x808a88;   // color en BGR, como GameMaker
void dibuja(){ if(!abierto&&avisos.empty()&&!verFps) return; using namespace gfx; vaciar(); shader(-1); tocado(); E=Estado(); tocado(); float id[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}; matriz(2,id); orto(0,0,960,544);
    if(verFps){ char b[40]; snprintf(b,40,"%.0f FPS",msM>0?1000/msM:0); caja(4,4,(float)letraAncho(b,2)+16,30,0,170); letra(12,6,b,2,CLARO,1,0); }
    if(!avisos.empty()){ float w=std::max(300.f,(float)letraAncho(avisos[0],3)+48),x=960-w-16,y=16; if(avisoT<.25) y-=(float)(.25-avisoT)*400; if(avisoT>3.75) y-=(float)(avisoT-3.75)*400; marco(x,y,w,84); letra(x+w/2,y+8,"Logro conseguido",2,ORO,1,1); letra(x+w/2,y+36,avisos[0],3,CLARO,1,1); }
    if(abierto){ caja(0,0,960,544,0,150); marco(90,40,780,464); char b[120]; int N=(int)L.size(),g=0; for(auto& l:L) g+=ganados.count(l.id)>0;
        if(lista){ snprintf(b,120,"Logros: %d de %d",g,N); letra(480,54,b,3,ORO,1,1); for(int i=0;i<7&&arriba+i<N;i++){ auto& l=L[arriba+i]; bool si=ganados.count(l.id)>0; float y=104.f+i*52; caja(118,y+4,20,20,si?ORO:0x404844,255); if(!si) caja(121,y+7,14,14,0x100d0a,255); letra(156,y-4,l.oculto&&!si?"Logro oculto":l.nom,2.5,si?CLARO:GRIS,1,0); std::string d=l.oculto&&!si?"Sigue jugando para descubrirlo":l.des; if(letraAncho(d,2)<=680) letra(156,y+22,d,2,GRIS,1,0); else{ size_t c=d.rfind(' ',d.size()/2+6); if(c==std::string::npos) c=d.size()/2; letra(156,y+20,d.substr(0,c),1.5,GRIS,1,0); letra(156,y+34,d.substr(c+1),1.5,GRIS,1,0); } } caja(848,104,6,364,0x303632,255); caja(848,104+364.f*arriba/N,6,364.f*7/N,ORO,255); letra(480,472,"Arriba / abajo: mover     Círculo: volver",2,GRIS,1,1); }
        else{ static const char* P[]={"apagado","solo arriba","entero","pantalla de delante"}; letra(480,54,"MODS",4,ORO,1,1); snprintf(b,120,"Logros: %d de %d",g,N); std::string T[OPC]={b,std::string("Iconos de botones: ")+(iconos?"Xbox":"PS Vita"),std::string("Gatillos táctiles: ")+P[panel],std::string("Mostrar FPS: ")+(verFps?"sí":"no"),std::string("Mods del juego: ")+(modsJuego<0?"no están copiados":modsJuego?"sí":"no"),"Volver al juego"};
            static const char* A[OPC]={"Ver la lista de logros","Los dibujos que enseña el juego en sus ayudas","Izquierda: granada     Derecha: gancho","Cuadros por segundo, arriba a la izquierda","Los de la carpeta mods. Se aplica al volver a abrir el juego","SELECT + START también cierra este menú"};
            for(int i=0;i<OPC;i++){ float y=124.f+i*50; if(i==cur) caja(112,y-4,736,42,0x2a3a30,255); letra(136,y,T[i],3,i==cur?ORO:CLARO,1,0); } letra(480,440,modsCambio&&cur==4?"Cierra y vuelve a abrir el juego para aplicarlo":A[cur],2,GRIS,1,1); letra(480,470,"Izq. / der.: cambiar    Cruz: elegir    Círculo: volver",2,GRIS,1,1); } }
    vaciar(); tocado(); }
}
