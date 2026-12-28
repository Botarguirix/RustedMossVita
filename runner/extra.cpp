#include "extra.h"
#include "gfx.h"
#include <algorithm>
#include <cstring>
#include <map>
#include <set>
using namespace plat;
void letra(double x,double y,const std::string& s,double esc,uint32_t col,double alfa,int hal); double letraAncho(const std::string& s,double esc); void dibujoJuego(const char* n,int cuadro,double x,double y,double esc,uint32_t c,double al);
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
static int vacioSi=1,fondo=0; /* fondo: 0 completo, 1 sin niebla, 2 minimo */ static int gancho=1,ganchoIni=1; static int rapido=1; static int recorte=1; static int iconos=0,panel=1,verFps=0,modsJuego=0;                 // iconos 0 Vita 1 Xbox; panel 0 no 1 arriba 2 entero 3 delante
static uint32_t ult=0; static bool soloLista=false; static bool abierto=false,lista=false,suelta=false,modsCambio=false; static int cur=0,arriba=0; static double avisoT=0,msM=16.7; static std::vector<std::string> avisos;
static std::vector<std::string> idsAviso; static std::vector<uint32_t> oriX,oriV; static int sX=-1;

static std::vector<std::string> trozos(const std::string& s,char c){ std::vector<std::string> r; size_t p=0; for(;;){ size_t q=s.find(c,p); r.push_back(s.substr(p,q==std::string::npos?q:q-p)); if(q==std::string::npos) return r; p=q+1; } }
static void guarda(){ if(noGuarda) return; char b[200]; snprintf(b,200,"iconos=%d\npanel=%d\nfps=%d\nrecorte=%d\nrapido=%d\ngancho=%d\nvacio=%d\nfondo=%d\n",iconos,panel,verFps,recorte,rapido,gancho,vacioSi,fondo); escribeJuego("mods.ini",b); }
static void guardaLogros(){ if(noGuarda) return; std::string t; for(auto& x:ganados) t+=x+"\n"; if(!escribeJuego("logros.txt",t)) registro("[logro] no se pudo guardar\n"); }
// El panel trasero de la consola visto por detras, con la mitad que hace de gatillo rellena
static uint32_t panelIcono(bool der){ static const char* D[16]={"................","................","................","..############..",".#............#.","#..aaaa..bbbb..#","#..aaaa..bbbb..#","#..aaaa..bbbb..#","#..aaaa..bbbb..#","#..............#",".#............#.","..############..","................","................","................","................"};
    std::vector<uint8_t> p(16*16*4,0); for(int y=0;y<16;y++) for(int x=0;x<16;x++){ char c=D[y][x]; bool borde=(c=='a'||c=='b')&&(x==3||x==6||x==9||x==12||y==5||y==8); if(c=='#'||(c==(der?'b':'a'))||((c=='a'||c=='b')&&borde&&(x+y)%2==0)) memset(&p[(y*16+x)*4],255,4); }
    Trozo t{}; t.w=t.tw=t.bw=t.h=t.th=t.bh=16; t.tex=(int16_t)gfx::nueva(16,16,p.data()); R.D.extra.push_back(t); return 0xF0000000u+(uint32_t)R.D.extra.size()-1; }
// Iconos oficiales de los logros (tools/logros_steam.py): color y apagado, 64x64
static std::map<std::string,std::pair<int,int>> iconosLogro;
static void cargaIconos(){ bool ok; std::string t=leeJuego("logros_iconos.bin",ok); const size_t I=64*64*4,N=64+2*I; if(!ok) return;
    for(size_t p=0;p+N<=t.size();p+=N){ const uint8_t* q=(const uint8_t*)t.data()+p+64; iconosLogro[std::string(t.data()+p,strnlen(t.data()+p,63))]={gfx::nueva(64,64,q),gfx::nueva(64,64,q+I)}; } }
static bool icono(const std::string& id,bool ganado,float x,float y,float t){ auto q=iconosLogro.find(id); if(q==iconosLogro.end()) return false;
    gfx::V v[6]={{x,y,0,0,0,255,255,255,255},{x+t,y,0,1,0,255,255,255,255},{x+t,y+t,0,1,1,255,255,255,255},{x,y,0,0,0,255,255,255,255},{x+t,y+t,0,1,1,255,255,255,255},{x,y+t,0,0,1,255,255,255,255}}; gfx::tri(ganado?q->second.first:q->second.second,v,6); return true; }
static void aplica(){ if(sX>=0) R.D.spr[sX].cuadros=iconos?oriX:oriV; ponTactil(panel); }

static void parcheaMenus();
bool mitad(){ return rapido; }
void iniciar(bool prueba){ parcheaMenus(); noGuarda=prueba; bool ok; std::string t=leeJuego("logros.txt",ok); if(ok) for(auto& x:trozos(t,'\n')){ std::string s=x; while(!s.empty()&&s.back()<=32) s.pop_back(); if(!s.empty()) ganados.insert(s); }
    t=leeJuego("logros_nombres.txt",ok); if(ok) for(auto& x:trozos(t,'\n')){ auto c=trozos(x,'\t'); if(c.size()<3) continue; for(auto& l:L) if(l.id==c[0]){ l.nom=c[1]; l.des=c[2]; if(c.size()>3) l.oculto=c[3][0]=='1'; } }
    t=leeJuego("mods.ini",ok); if(ok) for(auto& x:trozos(t,'\n')){ size_t q=x.find('='); if(q==std::string::npos) continue; std::string k=x.substr(0,q); int v=atoi(x.c_str()+q+1); if(k=="iconos") iconos=v==1; if(k=="panel"&&v>=0&&v<4) panel=v; if(k=="fps") verFps=v==1; if(k=="recorte") recorte=v==1; if(k=="rapido") rapido=v==1; if(k=="vacio") vacioSi=v==1; if(k=="fondo"&&v>=0&&v<3) fondo=v; }
    t=leeJuego("mods/meta_info.ini",ok); size_t q=t.find("mod_enabled"); if(!ok) modsJuego=-1; else if(q!=std::string::npos&&(q=t.find('=',q))!=std::string::npos){ q++; while(q<t.size()&&(t[q]==' '||t[q]=='"')) q++; modsJuego=q<t.size()&&t[q]=='1'; }
    int sV=-1; for(size_t i=0;i<R.D.spr.size();i++){ if(R.D.spr[i].n=="sgamepad_input") sX=(int)i; if(R.D.spr[i].n=="sgamepad_input_ps4") sV=(int)i; }
    if(sX>=0&&sV>=0&&R.D.spr[sX].cuadros.size()==22&&R.D.spr[sV].cuadros.size()==22){ oriX=R.D.spr[sX].cuadros; oriV=R.D.spr[sV].cuadros; oriV[5]=panelIcono(false); oriV[7]=panelIcono(true); } else sX=-1;
    aplica(); cargaIconos(); registro("[extra] %d iconos de logro\n",(int)iconosLogro.size()); registro("[extra] %d de %d logros, iconos %d, panel %d, mods del juego %d\n",(int)ganados.size(),(int)L.size(),iconos,panel,modsJuego); }
bool logro(const std::string& id){ return ganados.count(id)>0; }
void gana(const std::string& id){ if(!ganados.insert(id).second) return; guardaLogros(); std::string n=id; for(auto& l:L) if(l.id==id) n=l.nom; avisos.push_back(n); idsAviso.push_back(id); registro("[logro] %s\n",id.c_str()); }

static void cambiaMods(){ bool ok; std::string t=leeJuego("mods/meta_info.ini",ok); size_t q=t.find("mod_enabled"); if(!ok||q==std::string::npos) return; size_t f=t.find('\n',q); if(f==std::string::npos) f=t.size(); t.replace(q,f-q,std::string("mod_enabled = ")+(modsJuego?"0":"1")+(f&&t[f-1]=='\r'?"\r":"")); if(!noGuarda&&escribeJuego("mods/meta_info.ini",t)){ modsJuego=!modsJuego; modsCambio=!modsCambio; } }
static const int OPC=11; static const int PAUSA=2;
static void toca(int o,int d){ if(o==0){ if(d==0){ lista=true; arriba=0; } return; } int s=d<0?-1:1; if(o==1) iconos=!iconos; if(o==2) panel=(panel+s+4)%4; if(o==3) verFps=!verFps; if(o==4){ if(modsJuego>=0) cambiaMods(); return; } if(o==5) recorte=!recorte; if(o==6) rapido=!rapido; if(o==7) gancho=!gancho; if(o==8) vacioSi=!vacioSi; if(o==9) fondo=(fondo+s+3)%3; if(o==10){ if(d==0) abierto=false; return; } aplica(); guarda(); }
bool paso(Mando& m,double ms){ static double rep=0; msM+=(std::min(ms,200.)-msM)*.05; if(!avisos.empty()){ avisoT+=ms/1000; if(avisoT>4){ avisos.erase(avisos.begin()); if(!idsAviso.empty()) idsAviso.erase(idsAviso.begin()); avisoT=0; } }
    if(!abierto){ if(suelta){ if(m.b) { m.b=m.pulsado=0; m.mb=0; return false; } suelta=false; } if((m.b&SELECT)&&(m.b&START)&&(m.pulsado&(SELECT|START))){ abierto=true; lista=false; cur=0; m.pulsado=0; ult=m.b; rep=0; return true; } return false; }
    uint32_t p=m.b&~ult; if(m.ly<-.6f) p|=0; uint32_t dir=m.b&(ARR|ABA|IZQ|DER); if(dir&&dir==(ult&(ARR|ABA|IZQ|DER))){ rep+=ms; if(rep>350){ p|=dir&(ARR|ABA); rep-=90; } } else rep=0; ult=m.b;
    if(lista){ int N=(int)L.size(),V=7; if(p&ARR) arriba--; if(p&ABA) arriba++; if(p&(IZQ|BOT_L)) arriba-=V; if(p&(DER|BOT_R)) arriba+=V; arriba=std::max(0,std::min(arriba,N-V)); if(p&(CIRC|CRUZ)){ lista=false; if(soloLista) abierto=soloLista=false; } }
    else{ if(p&ARR) cur=(cur+OPC-1)%OPC; if(p&ABA) cur=(cur+1)%OPC; if(p&IZQ) toca(cur,-1); if(p&DER) toca(cur,1); if(p&CRUZ) toca(cur,0); if((p&CIRC)||((p&(SELECT|START))&&(m.b&SELECT)&&(m.b&START))) abierto=false; }
    if(!abierto) suelta=true; m.b=m.pulsado=0; m.mb=0; return true; }

// Efectos que se pueden apagar en MODS: el vacio de las catacumbas, y la niebla con el paisaje lejano
bool sinVacio(int o){ static std::vector<signed char> es; if(es.empty()){ es.assign(R.D.obj.size(),0); for(size_t i=0;i<es.size();i++){ auto& n=R.D.obj[i].n; es[i]=n=="ovoid_render"?1:n=="ofog_generator"||n=="obg_render_alt"?2:n=="obg_render"?3:0; } } if(o<0||o>=(int)es.size()) return false; return (es[o]==1&&!vacioSi)||(es[o]==2&&fondo>=1)||(es[o]==3&&fondo>=2); }
bool recortando(){ return recorte; }
// Particulas que solo se mueven y se ven: con el recorte se quita una de cada dos
bool sobra(int o){ static std::vector<signed char> es; static unsigned n=0; if(!recorte||o<0) return false; if(es.empty()){ es.assign(R.D.obj.size(),0); for(size_t i=0;i<es.size();i++){ auto& x=R.D.obj[i].n; es[i]=x=="oparticle"||x=="ograss_particle"||x=="ophy_dot"||x=="orain_drop"; } } return o<(int)es.size()&&es[o]&&(++n&1); }

static void caja(float x,float y,float w,float h,uint32_t c,int al){ uint8_t r=c&255,g=c>>8&255,b=c>>16&255,a=(uint8_t)al; gfx::V v[6]={{x,y,0,0,0,r,g,b,a},{x+w,y,0,1,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y,0,0,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y+h,0,0,1,r,g,b,a}}; gfx::tri(-1,v,6); }
static void marco(float x,float y,float w,float h){ caja(x,y,w,h,0x4a5158,255); caja(x+3,y+3,w-6,h-6,0x080a08,245); }
static const uint32_t ORO=0x40a0ff,CLARO=0xe0f0f0,GRIS=0x808a88,MARRON=0x4a5158;   // color en BGR, como GameMaker
static void copa(float x,float y,float t){ float u=t/46; uint32_t c=0x20b8f0; caja(x,y,t,t,0x1a2226,255); caja(x+13*u,y+8*u,20*u,16*u,c,255); caja(x+8*u,y+10*u,5*u,8*u,c,255); caja(x+33*u,y+10*u,5*u,8*u,c,255); caja(x+20*u,y+24*u,6*u,8*u,c,255); caja(x+14*u,y+32*u,18*u,5*u,c,255); }
void dibuja(){ if(!abierto&&avisos.empty()&&!verFps) return; using namespace gfx; vaciar(); shader(-1); tocado(); E=Estado(); tocado(); float id[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}; matriz(2,id); orto(0,0,960,544);
    if(verFps){ char b[40]; snprintf(b,40,"%.0f FPS",msM>0?1000/msM:0); caja(4,4,(float)letraAncho(b,2)+16,30,0,170); letra(12,6,b,2,CLARO,1,0); }
    if(!avisos.empty()){ float w=std::max(460.f,(float)letraAncho(avisos[0],3)+108),x=(960-w)/2,y=12; if(avisoT<.3) y-=(float)(.3-avisoT)*340; if(avisoT>3.7) y-=(float)(avisoT-3.7)*340; marco(x,y,w,84); if(idsAviso.empty()||!icono(idsAviso[0],true,x+14,y+14,56)) copa(x+14,y+14,56); letra(x+84,y+8,"¡Logro desbloqueado!",2,ORO,1,0); letra(x+84,y+38,avisos[0],3,CLARO,1,0); }
    if(abierto){ caja(0,0,960,544,0x080a08,242); char b[120]; int N=(int)L.size(),g=0; for(auto& l:L) g+=ganados.count(l.id)>0;
        auto cabeza=[&](const char* t,const std::string& der){ letra(78,10,t,4,ORO,1,0); letra(886,24,der,2.5,GRIS,1,2); caja(78,64,808,3,MARRON,255); };
        if(lista){ snprintf(b,120,"%d de %d",g,N); cabeza("Logros",b); for(int i=0;i<7&&arriba+i<N;i++){ auto& l=L[arriba+i]; bool si=ganados.count(l.id)>0; float y=80.f+i*58; if(!icono(l.id,si,78,y,50)){ caja(78,y,50,50,MARRON,255); copa(80,y+2,46); if(!si) caja(78,y,50,50,0x080a08,170); }
                letra(146,y-5,l.oculto&&!si?"Logro oculto":l.nom,3,si?ORO:CLARO,1,0); std::string d=l.oculto&&!si?"Sigue jugando para descubrirlo":l.des; double e=std::min(2.,720/std::max(1.,letraAncho(d,1))); letra(146,y+33,d,e,GRIS,1,0); }
            caja(900,80,6,398,MARRON,255); caja(900,80+398.f*arriba/N,6,398.f*7/N,ORO,255); letra(480,500,"Arriba / abajo: mover     Círculo: volver",2,GRIS,1,1); }
        else{ static const char* P[]={"apagado","solo arriba","entero","pantalla de delante"}; static const char* F[]={"completos","sin niebla","mínimos"}; snprintf(b,120,"%d de %d",g,N); cabeza("MODS","Rusted Moss Vita");
            const char* T[OPC]={"Logros","Iconos de botones","Gatillos táctiles","Mostrar FPS","Mods del juego","Adornos","Dibujo a la mitad","Gancho","Vacío de catacumbas","Fondo y niebla","Volver al juego"}; static const int IC[OPC]={5,3,3,1,1,1,1,2,1,1,0};
            std::string W[OPC]={b,iconos?"Xbox":"PS Vita",P[panel],verFps?"sí":"no",modsJuego<0?"no están copiados":modsJuego?"sí":"no",recorte?"reducidos":"completos",rapido?"sí":"no",std::string(gancho?"L":"panel trasero")+(gancho!=ganchoIni?" *":""),vacioSi?"sí":"no",F[fondo],""};
            const char* A[OPC]={"Ver la lista de logros","Los dibujos que enseña el juego en sus ayudas",ganchoIni?"Izquierda: granada     Derecha: libre":"Izquierda: granada     Derecha: gancho","Cuadros por segundo, arriba a la izquierda","Los de la carpeta mods. Se aplica al volver a abrir el juego","Lluvia, chispas, hojas y hierba cortada. Reducidos: más rápido","Si no llega a 60, pinta menos cuadros y el juego no va lento","Con L se salta con X; con el panel, se salta con L. Se aplica al volver a abrir","Apagado: catacumbas a 60, sin su fondo animado",fondo==2?"Mucho más rápido en el agua, pero desaparecen agua y paredes del fondo":"Sin niebla: algo más rápido. Mínimos: sin paisaje ni agua de fondo","SELECT + START también abre y cierra este menú"};
            for(int i=0;i<OPC;i++){ float y=74.f+i*35.5f; bool e=i==cur; uint32_t c=e?ORO:GRIS; dibujoJuego("smenu_bar",IC[i],96,y+19,2,c,1); letra(130+(e?6:0),y,T[i],3,c,1,0); if(W[i].empty()) continue; bool fl=e&&i&&!(i==4&&modsJuego<0); letra(fl?860:886,y,W[i],3,e?ORO:CLARO,1,2); if(fl){ letra(886,y,">",3,ORO,1,2); letra(860-letraAncho(W[i],3)-10,y,"<",3,ORO,1,2); } }
            letra(480,474,modsCambio&&cur==4?"Cierra y vuelve a abrir el juego para aplicarlo":A[cur],2,CLARO,1,1); letra(480,504,"Izq. / der.: cambiar    Cruz: elegir    Círculo: volver",2,GRIS,1,1); } }
    vaciar(); tocado(); }

// ---- "Logros" y "MODS" como dos opciones mas del menu principal y de la pausa, antes de salir. El juego elige por numero: el "caso 5"
// (salir) pasa a ser el 7 en la memoria, asi el 5 y el 6 quedan libres y los atiende el port.
// En el juego de PC el gancho va en el gatillo R2 y se salta con L; la Vita no tiene R2 y X queda sin usar. Se cambian los
// controles de fabrica (gancho L, salto X) en el propio juego, asi los iconos y "Vincular controles" salen bien solos.
void antes(){ bool ok; std::string t=leeJuego("mods.ini",ok); if(ok&&t.find("gancho=0")!=std::string::npos) gancho=0; ganchoIni=gancho; if(!gancho) return; int hechos=0; auto& D=R.D;
    for(auto& C:D.cod) if(C.n=="gml_GlobalScript___input_config_verbs"){ uint8_t* B=&D.d[C.ini]; for(uint32_t p=C.desp;p+16<=C.largo;p+=4){ uint32_t w[4]; memcpy(w,B+p,16); if(w[0]>>16!=0xc002||(w[2]>>16!=0xd902&&!(w[2]>>24==7&&w[3]>>16==0xd902))) continue; uint32_t n=w[1]==32773?32769:w[1]==32776?32773:0; if(n){ memcpy(B+p+4,&n,4); hechos++; } } }
    registro("[extra] gancho en L y salto en X: %d de 2 cambios\n",hechos); }
static void parcheaMenus(){ auto& D=R.D; int hechos=0; for(auto& C:D.cod){ bool menu=C.n=="gml_Object_omenu_new_Draw_0",pausa=C.n=="gml_Script_gamestate_pause"; if(!menu&&!pausa) continue;
    uint8_t* B=&D.d[C.ini]; auto W=[&](uint32_t o){ uint32_t v; memcpy(&v,B+o,4); return v; }; const char* sel=menu?"menu_select":"state_select"; std::string ultima; uint32_t p=C.desp,fin=C.largo,ant=0,cinco=0; bool enCaso=false;
    while(p<fin){ uint32_t w=W(p),q=p; int k=w>>24,t1=w>>16&15; p+=4;
        if(k==0xc0||k==0xc1||k==0xc2||k==0xc3){ if(t1==0||t1==3) p+=8; else if(t1!=15){ uint32_t r=W(p); p+=4; if(t1==5) ultima=D.var[r&0x7ffffff].n; else if(t1==6&&cinco&&D.txt(D.u(D.C["STRG"].first+4+4*r)+4)==std::string("pause_options")){ B[cinco]=7; hechos++; } } }
        else if(k==0x45||(k==0xd9)||(k==0xff&&t1==2)) p+=4;
        if(k==0x15&&enCaso&&ultima==sel){ B[cinco]=7; hechos++; }
        if(k==0x84&&(int16_t)w==5){ cinco=q; enCaso=(ant>>24)==0x86; } else if(k!=0x07){ cinco=0; enCaso=false; }   /* 0x07: conv */
        ant=w; } }
    for(auto& x:D.spr) if(x.n=="smenu_bar"&&x.cuadros.size()>6){ registro("[extra] %d iconos de menu\n",(int)x.cuadros.size()); auto sal=x.cuadros[5],nota=x.cuadros[6]; x.cuadros.resize(5); x.cuadros.push_back(nota); x.cuadros.push_back(x.cuadros[1]); x.cuadros.push_back(sal); }   /* iconos de la pausa: la flecha sigue en salir */
    registro("[extra] menus del juego: %d cambios para la opcion Logros\n",hechos); }
// La palabra segun el idioma del juego, mirando como llama a "salir"
static std::string palabra(const std::string& salir){ if(salir=="Exit"||salir=="Go to menu"||salir.empty()||(unsigned char)salir[0]>127) return "Achievements"; if(salir.find("Sair")!=std::string::npos||salir.find("para o")!=std::string::npos) return "Conquistas"; return "Logros"; }
// Anade "Logros" a las dos listas de textos del juego (se rehacen al cambiar de idioma)
static void ponTexto(){ static const int iUi=R.id("ui_map_"),iAlto=R.id("menu_main_height"),iDatos=R.id("menu_main_data"); auto* g=R.global.obj(); auto q=g->v.find(iUi); if(q==g->v.end()) return;
    for(const char* c:{"menu_main","pause_options"}){ Val* v=enMapa(q->second,c); if(!v||!v->arr()) continue; auto& a=v->arr()->v; if(a.size()!=6) continue; { Val lg(palabra(a[5].s())); a.insert(a.begin()+5,Val("MODS")); a.insert(a.begin()+5,lg); }
        for(auto& i:R.insts) if(Obj* o=i.obj()){ auto d=o->v.find(iDatos); if(d!=o->v.end()&&d->second.arr()==v->arr()) o->v[iAlto]=(double)a.size(); } } }
static int elige(const char* var){ const int id=R.id(var),iEst=R.id("state"); for(auto& i:R.insts) if(Obj* o=i.obj()){ auto q=o->v.find(id); if(q==o->v.end()) continue; int k=(int)q->second.num(); if(k!=5&&k!=6) continue; if(std::string(var)=="menu_select"){ auto e=o->v.find(iEst); if(e==o->v.end()||(int)e->second.num()!=14) continue; } return k; } return 0; }
void trasDibujo(const Mando& m){ ponTexto(); static uint32_t mbAnt=0; bool pulsa=(m.pulsado&CRUZ)||((m.mb&1)&&!(mbAnt&1)); mbAnt=m.mb; if(abierto) return;
    static const int iGs=R.id("gamestate"); auto* g=R.global.obj(); auto q=g->v.find(iGs); int gs=q==g->v.end()?-1:(int)q->second.num(); static int gsAnt=-1; bool enPausa=gs==gsAnt&&gs==PAUSA; gsAnt=gs;
    if(!pulsa) return; int k=enPausa?elige("state_select"):0; if(!k) k=elige("menu_select"); if(k){ abierto=true; lista=soloLista=k==5; arriba=cur=0; ult=m.b; } }
}

