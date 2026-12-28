#include <memory>
#include "gfx.h"
#include "../comun/gl.h"
#include "../comun/plat.h"
#include "dxt.h"
#include <png.h>
#include <algorithm>
using plat::registro;
#ifndef __vita__
#define X(t,n) t p_##n;
#undef glCreateShader
GLX(X)
#undef X
#define glCreateShader p_glCreateShader
#endif
bool gSinVbo=false,gSinUni=false,gSinSimple=false,gMideGl=false,gSinHilo=false; double gTGl=0,gTFbo=0,gTLim=0; int gNGl=0,gNFbo=0,gNEng=0,gNLim=0;
namespace gfx{
bool espia=false;
Estado E; int gDib=0,gVert=0; float M[3][16]; static Estado pu; static bool puOk=false;
struct Tex{ GLuint id=0; int w=0,h=0; int lin=-1,rep=-1; int64_t uso=0; size_t mem=0; };
struct Sup{ Tex t; int k=1; };   /* k: la textura real es k veces mas pequena que el tamano que ve el juego */ static std::map<int,Tex> pag,din; static std::map<int,Sup> sup; static GLuint blanca=0; static int64_t cuadroN=0; static size_t memP=0;
#ifdef __vita__
static const size_t TOPE=92u<<20;
#else
static const size_t TOPE=512u<<20;
#endif
static std::vector<V> lote; static int loteT=-2,loteSh=-1; static Estado loteE; static int act=-1; struct Guarda{ int s; float v[16],p[16]; }; static std::vector<Guarda> pila; static int etapaT[8]={-1,-1,-1,-1,-1,-1,-1,-1};
struct Prog{ int estado=0; GLuint id=0; GLint mat=-1,luz=-1,nv=-1,np=-1,ncol=-1,at=-1,ref=-1,ini=-1,rcp=-1; std::vector<std::pair<std::string,GLint>> mu; float ult[80]={}; bool hayM=false; }; static std::vector<Prog> prog; static Prog base; static int shAct=-1; static GLuint enUso=0;
// ---- lista de ordenes de un cuadro: el juego la escribe y otro nucleo la ejecuta mientras tanto
struct Fmt{ int nc=0,paso=0; Campo c[5]; }; struct Foto{ Estado E; float M[3][16]; int sh,et[8],rec[4]; }; enum{ O_DIBUJA,O_LIMPIA,O_UNI };
struct Orden{ int op=0,foto=0,act=-1,tex=-1,n=0,prim=4; unsigned vbo=0; float ref=0; bool masc[4]={}; size_t des=0; Fmt fmt; }; struct Lista{ std::vector<Orden> o; std::vector<Foto> f; std::vector<uint8_t> d; };
static Lista listas[2],*lis=&listas[0],*otra=&listas[1]; static plat::Senal hay,libre; static bool ocupado=false,listoHilo=false; static int bAct=-9; static int64_t bCuadro=0;
bool sinFuera=true;
double gTEspera=0,gTOrden=0,gTMostrar=0;
static void esperaHilo(){ if(ocupado){ const double t=plat::segundos(); libre.espera(); gTEspera+=plat::segundos()-t; ocupado=false; } }
static Orden& nuevaOrden(int op){ lis->o.emplace_back(); lis->o.back().op=op; return lis->o.back(); }
static void mete(Orden& o,const void* p,size_t n){ auto& d=lis->d; o.des=d.size(); d.resize(o.des+((n+15)&~(size_t)15)); memcpy(d.data()+o.des,p,n); }
static void enlazaFbo(Sup* s); void calla();
struct Uni{ int sh; GLint loc; std::string n; int comp; std::vector<float> ult; int tipo=-1; }; static std::vector<Uni> uni; static std::map<std::pair<int,std::string>,int> uniN;
static const char* VS="attribute vec3 in_Position; attribute vec4 in_Colour; attribute vec2 in_TextureCoord; varying vec2 v_t; varying vec4 v_c; uniform mat4 gm_Matrices[5];\nvoid main(){ gl_Position=gm_Matrices[4]*vec4(in_Position,1.0); v_t=in_TextureCoord; v_c=in_Colour; }\n";
static const char* FS="precision mediump float; varying vec2 v_t; varying vec4 v_c; uniform sampler2D gm_BaseTexture; uniform float niebla; uniform vec4 gm_FogColour; uniform float corte;\nvoid main(){ vec4 c=v_c*texture2D(gm_BaseTexture,v_t); if(c.a<=corte) discard; c.rgb=mix(c.rgb,gm_FogColour.rgb,niebla); gl_FragColor=c; }\n";
static GLint bNie,bCor; static Prog simple; /* el base sin niebla ni discard: el discard frena mucho a la GPU de la Vita */
static GLuint compila(GLenum t,const std::string& s,std::string& e){ GLuint h=glCreateShader(t); const char* p=s.c_str(); glShaderSource(h,1,&p,nullptr); glCompileShader(h); GLint ok=0; glGetShaderiv(h,GL_COMPILE_STATUS,&ok); if(!ok){ char b[1500]="sin mensaje"; GLsizei n=0; glGetShaderInfoLog(h,sizeof b,&n,b); e+=b; return 0; } return h; }
#ifdef __vita__
static std::string shk; static void shkLog(const char* m,shark_log_level l,int n){ if(l==SHARK_LOG_ERROR&&shk.size()<1500) shk+="linea "+std::to_string(n)+": "+(m?m:"")+"\n"; }
// Traductor de vitaGL: quiere cada instruccion en una linea y sin comentarios; "texture" es reservada en Cg
static std::string adapta(const std::string& s){ std::string a; for(size_t i=0;i<s.size();){ if(s[i]=='/'&&i+1<s.size()&&s[i+1]=='/'){ while(i<s.size()&&s[i]!='\n') i++; } else if(s[i]=='/'&&i+1<s.size()&&s[i+1]=='*'){ i=s.find("*/",i+2); if(i==std::string::npos) break; i+=2; } else { if(s[i]!='\r') a+=s[i]=='\t'?' ':s[i]; i++; } }
    auto let=[](char c){ return isalnum((unsigned char)c)||c=='_'; }; for(const char* re:{"texture","vector","matrix","sample","half","fixed","pass","string","technique","compile","linear","point","in_","out_"}){ size_t n=strlen(re); for(size_t q=0;(q=a.find(re,q))!=std::string::npos;q+=n){ if((q&&let(a[q-1]))||(q+n<a.size()&&let(a[q+n]))) continue; a.insert(q+n,"_rm"); } }
    // Scribble: parametros con nombre de funcion
    for(auto& q:std::vector<std::pair<std::string,std::string>>{{"float scale)","float esc)"},{"vec2 scale)","vec2 esc)"},{"centre + scale*(","centre + esc*("}}) for(size_t i=0;(i=a.find(q.first,i))!=std::string::npos;i+=q.second.size()) a.replace(i,q.first.size(),q.second);
    if(a.find("flagArray[MAX_EFFECTS]")!=std::string::npos){ auto cam=[&](const std::string& x,const std::string& y){ for(size_t i=0;(i=a.find(x,i))!=std::string::npos;i+=y.size()) a.replace(i,x.size(),y); }; cam("float flagArray[MAX_EFFECTS];","float flag_0;\nfloat flag_1;\nfloat flag_2;\nfloat flag_3;\nfloat flag_4;\nfloat flag_5;\nfloat flag_6;\nfloat flag_7;\nfloat flag_8;\nfloat flag_9;\nfloat flag_10;"); for(int i=0;i<11;i++){ std::string n=std::to_string(i); cam("flagArray["+n+"]","flag_"+n); cam("flagArray[ "+n+"]","flag_"+n); } { size_t i=a.find("int ih = int(h);"),j=a.find("vec3 rgbA",i); if(i!=std::string::npos&&j!=std::string::npos) a.replace(i,j-i,"float ha = floor(h);\nfloat hb = floor(mod(h + 1.0, max_h));\nfloat c1 = dot(colour, vec4(1.0-step(0.5,ha), step(0.5,ha)-step(1.5,ha), step(1.5,ha)-step(2.5,ha), step(2.5,ha)));\nfloat c2 = dot(colour, vec4(1.0-step(0.5,hb), step(0.5,hb)-step(1.5,hb), step(1.5,hb)-step(2.5,hb), step(2.5,hb)));\n"); } /* elegir con if/else rompe el compilador de la Vita */ cam("float windowArray[2*WINDOW_COUNT], ",""); cam("fade(u_fTypewriterWindowArray, ","fade("); cam("windowArray[","u_fTypewriterWindowArray["); }
    // variables globales que el shader modifica: en Cg serian constantes si no se marcan static
    { int pr=0; size_t ini=0; for(size_t i=0;i<a.size();i++){ char z=a[i]; if(z=='{'||z=='(') pr++; else if(z=='}'||z==')'){ pr--; if(z=='}'&&!pr) ini=i+1; } else if(z=='\n'&&a.find_first_not_of(" \n",ini)<i&&a[a.find_first_not_of(" \n",ini)]=='#') ini=i+1; else if(z==';'&&!pr){ size_t j=a.find_first_not_of(" \n",ini); for(const char* t:{"float ","vec2 ","vec3 ","vec4 ","int ","mat4 ","bool "}) if(!a.compare(j,strlen(t),t)&&a.substr(j,i-j).find('(')==std::string::npos){ a.insert(j,"static "); i+=7; break; } ini=i+1; } } }
    std::string o,c; int par=0; size_t p=0; while(p<a.size()){ size_t f=a.find('\n',p); if(f==std::string::npos) f=a.size(); std::string l=a.substr(p,f-p); p=f+1; size_t i=l.find_first_not_of(' '); if(i==std::string::npos) continue; l=l.substr(i,l.find_last_not_of(' ')-i+1); if(l[0]=='#'){ if(!c.empty()){ o+=c+"\n"; c.clear(); par=0; } o+=l+"\n"; continue; } c+=(c.empty()?"":" ")+l; for(char z:l) par+=z=='('?1:z==')'?-1:0; if(par==0&&strchr(";{})",c.back())){ o+=c+"\n"; c.clear(); } } return o+c+"\n"; }
#else
static std::string adapta(const std::string& s){ return "#version 100\n"+s; }
#endif
static bool enlaza(Prog& P,std::string vs,std::string fs,std::string& e){ vs=adapta(vs); fs=adapta(fs); GLuint v=0,f=0;
#ifdef __vita__
    vglSetSemanticBindingMode(VGL_MODE_SHADER_PAIR); uint64_t h=1469598103934665603ull; for(auto* t:{&vs,&fs}) for(unsigned char c:*t) h=(h^c)*1099511628211ull; char nb[64]; snprintf(nb,64,"cache/sh_%016llx.gxp",(unsigned long long)h); std::string ruta=plat::guardado(nb); static std::vector<char> b(512*1024);
    if(FILE* a=fopen(ruta.c_str(),"rb")){ uint32_t n[2]={}; bool ok=fread(n,4,2,a)==2&&n[0]&&n[1]&&n[0]+n[1]<=b.size()&&fread(b.data(),1,n[0]+n[1],a)==n[0]+n[1]; fclose(a); if(ok){ v=glCreateShader(GL_VERTEX_SHADER); glShaderBinary(1,&v,0,b.data(),n[0]); f=glCreateShader(GL_FRAGMENT_SHADER); glShaderBinary(1,&f,0,b.data()+n[0],n[1]); } }
    if(!v||!f){ uint32_t fp; __asm__ volatile("vmrs %0, fpscr":"=r"(fp)); { uint32_t x=fp|3u<<24; __asm__ volatile("vmsr fpscr, %0"::"r"(x)); } shark_install_log_cb(shkLog); shk.clear(); v=compila(GL_VERTEX_SHADER,vs,e); f=compila(GL_FRAGMENT_SHADER,fs,e); __asm__ volatile("vmsr fpscr, %0"::"r"(fp)); if(!v||!f){ e+=shk; return false; }
        GLsizei n[2]={}; vglGetShaderBinary(v,(GLsizei)b.size(),&n[0],b.data()); vglGetShaderBinary(f,(GLsizei)b.size()-n[0],&n[1],b.data()+n[0]); if(FILE* a=fopen(ruta.c_str(),"wb")){ fwrite(n,4,2,a); fwrite(b.data(),1,n[0]+n[1],a); fclose(a); } }
#else
    v=compila(GL_VERTEX_SHADER,vs,e); f=compila(GL_FRAGMENT_SHADER,fs,e); if(!v||!f) return false;
#endif
    P.id=glCreateProgram(); glAttachShader(P.id,v); glAttachShader(P.id,f); const char* at[]={"in_Position","in_Colour","in_TextureCoord","in_Normal","in_Colour2"}; for(int i=0;i<5;i++) if(vs.find(at[i])!=std::string::npos) glBindAttribLocation(P.id,i,at[i]); glLinkProgram(P.id); GLint ok=0; glGetProgramiv(P.id,GL_LINK_STATUS,&ok); if(!ok){ char b[1500]=""; GLsizei n=0; glGetProgramInfoLog(P.id,sizeof b,&n,b); e+=b; P.id=0; return false; }
    auto u=[&](const char* n){ return glGetUniformLocation(P.id,n); }; P.mat=u("gm_Matrices"); if(P.mat==-1) P.mat=u("gm_Matrices[0]"); P.luz=u("gm_LightingEnabled"); P.nv=u("gm_VS_FogEnabled"); P.np=u("gm_PS_FogEnabled"); P.ncol=u("gm_FogColour"); P.at=u("gm_AlphaTestEnabled"); P.ref=u("gm_AlphaRefValue"); P.ini=u("gm_FogStart"); P.rcp=u("gm_RcpFogRange");
    glUseProgram(P.id); enUso=P.id; GLint bt=u("gm_BaseTexture"); if(bt!=-1) glUniform1i(bt,0);
    for(size_t q=0;(q=fs.find("sampler2D",q))!=std::string::npos;){ q+=9; while(true){ q=fs.find_first_not_of(" \n\r\t",q); size_t z=q; while(z<fs.size()&&(isalnum((unsigned char)fs[z])||fs[z]=='_')) z++; std::string n=fs.substr(q,z-q); q=fs.find_first_not_of(" ",z); if(n.empty()) break; if(n!="gm_BaseTexture"&&P.mu.size()<7){ GLint l=u(n.c_str()); if(l!=-1){ bool ya=false; for(auto& m:P.mu) ya|=m.first==n; if(!ya){ P.mu.push_back({n,l}); glUniform1i(l,(GLint)P.mu.size()); } } } if(q<fs.size()&&fs[q]==','){ q++; continue; } break; } }
    P.estado=1; return true; }
static Prog& P(int i){ if((int)prog.size()<=i) prog.resize(R.D.sha.size()); Prog& p=prog.at(i); if(!p.estado){ double t=plat::segundos(); uint32_t e=R.D.lista(R.D.C["SHDR"].first)[i]; std::string er; if(!enlaza(p,R.D.txt(R.D.u(e+8)),R.D.txt(R.D.u(e+12)),er)){ p.estado=2; registro("[shader] %s NO compila: %s\n",R.D.sha[i].c_str(),er.substr(0,900).c_str()); } else registro("[shader] %s listo en %.0f ms\n",R.D.sha[i].c_str(),(plat::segundos()-t)*1000); } return p; }
static GLuint hazTex(int w,int h,const uint8_t* p){ GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,p); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE); return t; }
bool iniciar(){
#ifndef __vita__
    bool ok=true;
#define X(t,n) { p_##n=(t)SDL_GL_GetProcAddress(#n); if(!p_##n){ registro("[gl] falta " #n "\n"); ok=false; } }
#undef glCreateShader
    GLX(X)
#undef X
#define glCreateShader p_glCreateShader
    if(!ok) return false;
#endif
    glDisable(GL_CULL_FACE); glDisable(GL_DEPTH_TEST); glEnable(GL_BLEND); uint8_t b[64]; memset(b,255,64); blanca=hazTex(4,4,b); std::string e; if(!enlaza(base,VS,FS,e)){ registro("[gl] shader base: %s\n",e.c_str()); return false; } if(!enlaza(simple,VS,"precision mediump float; varying vec2 v_t; varying vec4 v_c; uniform sampler2D gm_BaseTexture; void main(){ gl_FragColor=v_c*texture2D(gm_BaseTexture,v_t); }\n",e)){ registro("[gl] shader simple: %s\n",e.c_str()); return false; } bNie=glGetUniformLocation(base.id,"niebla"); bCor=glGetUniformLocation(base.id,"corte");
    for(auto& m:M){ memset(m,0,64); m[0]=m[5]=m[10]=m[15]=1; } return true; }
// ---- paginas comprimidas: DXT5 propio, hecho una vez en la consola y guardado en cache/. Si una pagina pierde demasiado se queda exacta.
struct CabP{ uint32_t marca,w,h,fmt; }; static const uint32_t MARCA=0x31504d52;
static bool dxtOn(){
#ifdef __vita__
    return true;
#else
    static const bool b=getenv("RM_DXT")!=nullptr; return b;
#endif
}
static std::string rutaP(int t){ char b[40]; snprintf(b,40,"cache/pag_%02d.bin",t); return plat::guardado(b); }
static bool leeP(int t,CabP& c,std::vector<uint8_t>* o){ FILE* f=fopen(rutaP(t).c_str(),"rb"); if(!f) return false; setvbuf(f,nullptr,_IONBF,0); bool ok=fread(&c,1,sizeof c,f)==sizeof c&&c.marca==MARCA&&(int)c.w==R.D.tex[t].w&&(int)c.h==R.D.tex[t].h; size_t n=(size_t)c.w*c.h*(c.fmt?1:4); if(ok){ if(o){ o->resize(n); ok=fread(o->data(),1,n,f)==n; } else { fseek(f,0,SEEK_END); ok=(size_t)ftell(f)==n+sizeof c; } } fclose(f); return ok; }
static bool haceP(int t){ std::vector<uint8_t> p,o; int w,h; if(!R.D.textura(t,p,w,h)) return false; CabP c{MARCA,(uint32_t)w,(uint32_t)h,0}; if(w>=256&&!(w&3)&&!(h&3)){ o.resize((size_t)w*h); dxt::filas(p.data(),w,0,h,o.data()); size_t vis=0,mal=0; uint8_t q[16][4]; for(int y=0;y<h;y+=8) for(int x=0;x<w;x+=4){ dxt::abreBloque(&o[((size_t)y/4*(w/4)+x/4)*16],q); for(int i=0;i<16;i++){ const uint8_t* z=&p[((size_t)(y+i/4)*w+x+i%4)*4]; if(!z[3]) continue; vis++; for(int j=0;j<3;j++) if(abs(z[j]-q[i][j])>16){ mal++; break; } } } if(mal*100<=vis*2) c.fmt=1; }
    std::string a=rutaP(t),b=a+".tmp"; FILE* f=fopen(b.c_str(),"wb"); if(!f) return false; setvbuf(f,nullptr,_IONBF,0); auto& d=c.fmt?o:p; bool ok=fwrite(&c,1,sizeof c,f)==sizeof c&&fwrite(d.data(),1,d.size(),f)==d.size(); ok&=fclose(f)==0; if(ok){ remove(a.c_str()); ok=rename(b.c_str(),a.c_str())==0; } if(!ok) remove(b.c_str()); return ok; }
static GLuint hazDxt(int w,int h,std::vector<uint8_t>& d){
#ifdef __vita__
    GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glCompressedTexImage2D(GL_TEXTURE_2D,0,GL_COMPRESSED_RGBA_S3TC_DXT5_EXT,w,h,0,(GLsizei)d.size(),d.data()); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE); return t;
#else
    std::vector<uint8_t> p((size_t)w*h*4); uint8_t q[16][4]; for(int y=0;y<h;y+=4) for(int x=0;x<w;x+=4){ dxt::abreBloque(&d[((size_t)y/4*(w/4)+x/4)*16],q); for(int j=0;j<4;j++) memcpy(&p[((size_t)(y+j)*w+x)*4],q[j*4],16); } return hazTex(w,h,p.data());
#endif
}
// Imagen de inicio (sce_sys/pic0.png, opcional): se ve desde que abre la aplicacion hasta que el juego dibuja
static int portada=0;
// Copia lo que hay en la pantalla antes de presentarlo (fondo del menu MODS). OpenGL la guarda de abajo arriba: se dibuja con la v al reves.
void paraCaptura(){ calla(); enlazaFbo(nullptr); }
int copiaPantalla(){ static int t=0; if(!t){ std::vector<uint8_t> z(PW*PH*4,0); t=nueva(PW,PH,z.data()); } paraCaptura(); glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,din[t].id); glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,PW,PH); return t; }
static void barra(float k,uint8_t r,uint8_t g,uint8_t b){ plat::Mando m; plat::cuadro(m); cuadroNuevo(); E=Estado(); shader(-1); limpiar(0x0a0d08,1); orto(0,0,960,544); const float Y=portada?512:260; if(portada){ V v[6]={{0,0,0,0,0,255,255,255,255},{960,0,0,1,0,255,255,255,255},{960,544,0,1,1,255,255,255,255},{0,0,0,0,0,255,255,255,255},{960,544,0,1,1,255,255,255,255},{0,544,0,0,1,255,255,255,255}}; tri(portada,v,6); } auto c=[](float x,float y,float w,float h,uint8_t r,uint8_t g,uint8_t b){ V v[6]={{x,y,0,0,0,r,g,b,255},{x+w,y,0,1,0,r,g,b,255},{x+w,y+h,0,1,1,r,g,b,255},{x,y,0,0,0,r,g,b,255},{x+w,y+h,0,1,1,r,g,b,255},{x,y+h,0,0,1,r,g,b,255}}; tri(-1,v,6); }; if(k>=0){ const float H=portada?6:16; c(238,Y,484,H+8,64,76,70); c(240,Y+2,480,H+4,8,13,10); if(k>0) c(242,Y+4,476*k,H,r,g,b); } presenta(); }
void inicio(){ png_image g; memset(&g,0,sizeof g); g.version=PNG_IMAGE_VERSION; FILE* f=fopen(plat::recurso("sce_sys/pic0.png").c_str(),"rb"); if(!f) return; std::vector<uint8_t> d; fseek(f,0,SEEK_END); d.resize((size_t)ftell(f)); rewind(f); bool ok=fread(d.data(),1,d.size(),f)==d.size(); fclose(f);
    if(ok&&png_image_begin_read_from_memory(&g,d.data(),d.size())){ g.format=PNG_FORMAT_RGBA; std::vector<uint8_t> p(PNG_IMAGE_SIZE(g)); if(png_image_finish_read(&g,nullptr,p.data(),0,nullptr)) portada=nueva((int)g.width,(int)g.height,p.data()); png_image_free(&g); } if(portada) for(int i=0;i<3;i++) barra(-1,0,0,0); }
static Tex* resuelve(int t);
#ifdef __vita__
// Todos los shaders se compilan en el primer arranque; despues salen de cache/ en milisegundos
static void preparaSh(){ int n=(int)R.D.sha.size(),mal=0; double t=plat::segundos(); if((int)prog.size()<n) prog.resize(n); for(int i=0;i<n;i++){ barra((float)i/n,90,120,190); if(R.D.sha[i]=="__shd_scribble_msdf"){ prog[i].estado=2; continue; } /* letras MSDF: el juego no las usa y el compilador se rompe */ if(P(i).estado!=1) mal++; } registro("[shader] %d preparados en %.1f s, %d mal\n",n,plat::segundos()-t,mal); }
#else
static void preparaSh(){}
#endif
void prepara(){ if(!dxtOn()) return; preparaSh(); plat::carpeta(plat::guardado("cache")); int n=(int)R.D.tex.size(); std::vector<int> f; CabP c; for(int i=0;i<n;i++) if(!leeP(i,c,nullptr)) f.push_back(i); double t=plat::segundos(); for(size_t i=0;i<f.size();i++){ barra((float)i/f.size(),190,128,50); if(!haceP(f[i])) registro("[tex] no se pudo guardar la pagina %d\n",f[i]); } if(!f.empty()) registro("[tex] %d paginas preparadas en %.1f s\n",(int)f.size(),plat::segundos()-t);
    t=plat::segundos(); for(int i=0;i<n;i++){ barra((float)i/n,90,165,100); resuelve(i); } registro("[tex] %d paginas cargadas en %.1f s, %d MiB\n",n,plat::segundos()-t,(int)(memP>>20)); listoHilo=true; }
static Tex* resuelve(int t){ if(t>=SUP){ auto i=sup.find(t-SUP); return i==sup.end()?nullptr:&i->second.t; } if(t>=DIN){ auto i=din.find(t); return i==din.end()?nullptr:&i->second; } if(t<0||t>=(int)R.D.tex.size()) return nullptr; Tex& x=pag[t]; x.uso=bCuadro; if(x.id) return &x;
    double t0=plat::segundos(); std::vector<uint8_t> p; int w=R.D.tex[t].w,h=R.D.tex[t].h; CabP cp{}; if(!(dxtOn()&&leeP(t,cp,&p))&&(cp.fmt=0,!R.D.textura(t,p,w,h))){ registro("[tex] pagina %d no se puede leer\n",t); pag.erase(t); return nullptr; } size_t m=(size_t)w*h*(cp.fmt?1:4); while(memP+m>TOPE){ auto v=pag.end(); for(auto i=pag.begin();i!=pag.end();++i) if(i->second.id&&i->second.uso<bCuadro&&(v==pag.end()||i->second.uso<v->second.uso)) v=i; if(v==pag.end()) break; glDeleteTextures(1,&v->second.id); memP-=v->second.mem; registro("[tex] suelta pagina %d\n",v->first); pag.erase(v); }
    x.id=cp.fmt?hazDxt(w,h,p):hazTex(w,h,p.data()); x.w=w; x.h=h; x.mem=m; memP+=m; registro("[tex] pagina %d %dx%d en %.0f ms, %d MiB\n",t,w,h,(plat::segundos()-t0)*1000,(int)(memP>>20)); return &x; }
size_t memTex(){ return memP; }
bool tam(int t,int& w,int& h){ if(t>=0&&t<(int)R.D.tex.size()){ w=R.D.tex[t].w; h=R.D.tex[t].h; return true; } Tex* x=t<0?nullptr:resuelve(t); if(!x){ w=h=4; return false; } w=x->w; h=x->h; return true; }
int nueva(int w,int h,const uint8_t* p){ static int sig=DIN; calla(); Tex t; t.id=hazTex(w,h,p); t.w=w; t.h=h; din[sig]=t; return sig++; }
void borrar(int t){ auto i=din.find(t); if(i==din.end()) return; calla(); glDeleteTextures(1,&i->second.id); din.erase(i); }
// Un framebuffer real por tamano (limite de la Vita: ~48 en toda la sesion); la textura se engancha al usarlo
struct Destino{ std::pair<GLuint,GLuint> f[4]; int sig=0; }; static std::map<std::pair<int,int>,Destino> fbo; int vueltas=1; /* destinos por tamano, usados por turnos: cada uno admite pocas pasadas por imagen y si se pasa, la grafica espera */
static void enlazaFbo_(Sup* s){ if(!s){ glBindFramebuffer(GL_FRAMEBUFFER,0); glViewport(0,0,PW,PH); return; } const int rw=s->t.w/s->k,rh=s->t.h/s->k; auto& de=fbo[{rw,rh}]; if(fbo.size()<=8) de.sig=(de.sig+1)%std::max(1,std::min(4,vueltas)); else de.sig=0; auto& f=de.f[de.sig]; if(!f.first) glGenFramebuffers(1,&f.first); glBindFramebuffer(GL_FRAMEBUFFER,f.first); if(f.second!=s->t.id){ glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,s->t.id,0); f.second=s->t.id; gNEng++; } glViewport(0,0,rw,rh); }
static void enlazaFbo(Sup* s){ gNFbo++; bAct=-9; if(!gMideGl){ enlazaFbo_(s); return; } double t=plat::segundos(); enlazaFbo_(s); gTFbo+=plat::segundos()-t; }
static void destinoReal(){ auto i=sup.find(act); enlazaFbo(act<0||i==sup.end()?nullptr:&i->second); }
static void ponFbo(int a){ if(a==bAct) return; auto i=sup.find(a); enlazaFbo(a<0||i==sup.end()?nullptr:&i->second); bAct=a; }
static void aCero(){ glDisable(GL_SCISSOR_TEST); glColorMask(1,1,1,1); glClearColor(0,0,0,0); glClear(GL_COLOR_BUFFER_BIT); puOk=false; }
int supCrear(int w,int h,int id){ static int sig=1; if(w<1||h<1||w>4096||h>4096) lanzar("tamano de superficie no valido: "+std::to_string(w)+"x"+std::to_string(h)); calla(); if(id<0) id=sig++; Sup s; s.t.w=w; s.t.h=h; s.t.id=hazTex(w,h,nullptr); sup[id]=s; enlazaFbo(&sup[id]); aCero(); destinoReal(); return id; }
bool supHay(int s){ return sup.count(s)!=0; }
void supLibre(int s){ auto i=sup.find(s); if(i==sup.end()) return; calla(); for(auto& d:fbo) for(auto& f:d.second.f) if(f.second==i->second.t.id) f.second=0; glDeleteTextures(1,&i->second.t.id); sup.erase(i); if(act==s){ act=-1; destinoReal(); } }
void supMedir(int s,int w,int h){ auto i=sup.find(s); if(i!=sup.end()&&i->second.t.w==w&&i->second.t.h==h) return; int a=act; supLibre(s); supCrear(w,h,s); act=a; destinoReal(); }
bool supDestino(int s){ auto i=sup.find(s); if(i==sup.end()) return false; vaciar(); Guarda g; g.s=act; memcpy(g.v,M[0],64); memcpy(g.p,M[1],64); pila.push_back(g); act=s; orto(0,0,i->second.t.w,i->second.t.h); return true; }
void supVuelve(){ if(pila.empty()) return; vaciar(); Guarda g=pila.back(); pila.pop_back(); act=g.s; memcpy(M[0],g.v,64); memcpy(M[1],g.p,64); }
int supActual(){ return act; }
bool supLeer(int s,std::vector<uint8_t>& p){ auto i=sup.find(s); if(i==sup.end()) return false; calla(); enlazaFbo(&i->second); p.resize((size_t)i->second.t.w*i->second.t.h*4); glReadPixels(0,0,i->second.t.w,i->second.t.h,GL_RGBA,GL_UNSIGNED_BYTE,p.data()); destinoReal(); return true; }
bool leerTex(int t,std::vector<uint8_t>& p,int& w,int& h){ if(t>=SUP){ tam(t,w,h); return supLeer(t-SUP,p); } if(t<0||t>=(int)R.D.tex.size()) return false; return R.D.textura(t,p,w,h); }
void supEscribir(int s,const uint8_t* p){ auto i=sup.find(s); if(i==sup.end()) return; calla(); glBindTexture(GL_TEXTURE_2D,i->second.t.id); glTexSubImage2D(GL_TEXTURE_2D,0,0,0,i->second.t.w,i->second.t.h,GL_RGBA,GL_UNSIGNED_BYTE,p); }
void supCopia(int d,int x,int y,int s,int sx,int sy,int w,int h){ int W,H; if(!supHay(d)||!tam(SUP+s,W,H)) return; if(w<0){ sx=sy=0; w=W; h=H; } Estado g=E; int sh=shAct; float mu[16]; memcpy(mu,M[2],64); vaciar(); if(!supDestino(d)) return; shAct=-1; E=Estado(); E.s=E.sa=2; E.d=E.da=1; memset(M[2],0,64); M[2][0]=M[2][5]=M[2][10]=M[2][15]=1; float a=(float)sx/W,b=(float)sy/H,c=(float)(sx+w)/W,e=(float)(sy+h)/H,X=(float)x,Y=(float)y,Z=X+w,T=Y+h; V v[6]={{X,Y,0,a,b,255,255,255,255},{Z,Y,0,c,b,255,255,255,255},{Z,T,0,c,e,255,255,255,255},{X,Y,0,a,b,255,255,255,255},{Z,T,0,c,e,255,255,255,255},{X,T,0,a,e,255,255,255,255}}; tri(SUP+s,v,6); supVuelve(); E=g; shAct=sh; memcpy(M[2],mu,64); }
extern bool mudo;
void limpiar(uint32_t c,float a){ if(mudo) return; vaciar(); if(espia) registro("[dib] sup %d limpia %06x %.2f\n",act,c,a); Orden& o=nuevaOrden(O_LIMPIA); o.act=act; o.tex=(int)c; o.ref=a; memcpy(o.masc,E.masc,sizeof o.masc); }
void mul(const float* a,const float* b,float* r){ float t[16]; for(int i=0;i<4;i++) for(int j=0;j<4;j++){ float s=0; for(int k=0;k<4;k++) s+=a[i*4+k]*b[k*4+j]; t[i*4+j]=s; } memcpy(r,t,64); }
void matriz(int i,const float* m){ if(!memcmp(M[i],m,64)) return; vaciar(); memcpy(M[i],m,64); }
void orto(double x,double y,double w,double h,double ang){ vaciar(); double a=ang*M_PI/180,c=cos(a),s=sin(a),cx=x+w/2,cy=y+h/2; float v[16]={(float)c,(float)-s,0,0,(float)s,(float)c,0,0,0,0,1,0,(float)(-cx*c-cy*s),(float)(cx*s-cy*c),16000,1}; memcpy(M[0],v,64); float p[16]={(float)(2/w),0,0,0,0,(float)(2/h),0,0,0,0,1/32000.f,0,0,0,0,1}; memcpy(M[1],p,64); }
void tocado(){} /* cada lote guarda sus ajustes: el corte se decide al dibujar */
static GLenum fac(int m){ switch(m){ case 1: return GL_ZERO; case 2: return GL_ONE; case 3: return GL_SRC_COLOR; case 4: return GL_ONE_MINUS_SRC_COLOR; case 5: return GL_SRC_ALPHA; case 6: return GL_ONE_MINUS_SRC_ALPHA; case 7: return GL_DST_ALPHA; case 8: return GL_ONE_MINUS_DST_ALPHA; case 9: return GL_DST_COLOR; case 10: return GL_ONE_MINUS_DST_COLOR; case 11: return GL_SRC_ALPHA_SATURATE; } return GL_ONE; }
static void estados(const Estado& E){ if(puOk&&!memcmp(&pu,&E,sizeof E)) return; pu=E; puOk=true; if(E.mezcla) glEnable(GL_BLEND); else glDisable(GL_BLEND); glBlendFuncSeparate(fac(E.s),fac(E.d),fac(E.sa),fac(E.da)); glColorMask(E.masc[0],E.masc[1],E.masc[2],E.masc[3]); if(E.cull){ glEnable(GL_CULL_FACE); glCullFace(GL_BACK); glFrontFace(E.cull==1?GL_CCW:GL_CW); } else glDisable(GL_CULL_FACE); }
static void pega(int u,int t,const Estado& E){ Tex* x=t>=0?resuelve(t):nullptr; glActiveTexture(GL_TEXTURE0+u); glBindTexture(GL_TEXTURE_2D,x?x->id:blanca); if(!x) return; int l=E.lin[u],r=E.rep[u]; if(x->lin!=l){ x->lin=l; glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,l?GL_LINEAR:GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,l?GL_LINEAR:GL_NEAREST); } if(x->rep!=r){ x->rep=r; glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,r?GL_REPEAT:GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,r?GL_REPEAT:GL_CLAMP_TO_EDGE); } }
/* recorte: en la superficie recSup solo se pinta el rectangulo que ve la camara */
std::string medio="cloud_surface,background_surface_output,grass_surface,water_surf,distort_surf,mask_surf"; /* --medio no lo apaga */ bool sinBorde=true; bool recFondo=true,vacioUno=false; static int recSup=-1,recR[4];
void recorta(int s,int x,int y,int w,int h){ vaciar(); recSup=recFondo?s:-1; recR[0]=std::max(0,x); recR[1]=std::max(0,y); recR[2]=std::max(1,x+w-recR[0]); recR[3]=std::max(1,y+h-recR[1]); }
static void prepara(const Orden& o,const Foto& q){ const int tex=o.tex,shAct=q.sh,act=o.act; const Estado& E=q.E; ponFbo(act); if(q.rec[2]>0){ glEnable(GL_SCISSOR_TEST); const auto f_=sup.find(act); const int k_=f_==sup.end()?1:f_->second.k; glScissor(q.rec[0]/k_,q.rec[1]/k_,(q.rec[2]+k_-1)/k_,(q.rec[3]+k_-1)/k_); } else glDisable(GL_SCISSOR_TEST); int n=0; if(shAct>=0&&P(shAct).estado==1) n=(int)P(shAct).mu.size(); for(int i=n;i>0;i--) pega(i,q.et[i],E); pega(0,tex,E); if(n) glActiveTexture(GL_TEXTURE0); estados(E); Prog& p=shAct>=0&&P(shAct).estado==1?P(shAct):!gSinSimple&&!E.niebla&&!E.test?simple:base; if(enUso!=p.id){ glUseProgram(p.id); enUso=p.id; }
    float m[80]; memcpy(m,q.M[0],64); memcpy(m+16,q.M[1],64); if(act<0) for(int i=0;i<4;i++) m[16+i*4+1]*=-1; memcpy(m+32,q.M[2],64); mul(q.M[2],q.M[0],m+48); mul(m+48,m+16,m+64); if(p.mat!=-1&&(gSinUni||!p.hayM||memcmp(p.ult,m,sizeof m))){ glUniformMatrix4fv(p.mat,5,GL_FALSE,m); memcpy(p.ult,m,sizeof m); p.hayM=true; } float col[4]={(E.colN&255)/255.f,(E.colN>>8&255)/255.f,(E.colN>>16&255)/255.f,1};
    if(&p==&simple){} else if(&p==&base){ float f=E.niebla?1.f:0.f,c=E.test?E.ref:-1.f; glUniform1fv(bNie,1,&f); glUniform1fv(bCor,1,&c); if(p.ncol!=-1) glUniform4fv(p.ncol,1,col); } else { if(p.luz!=-1) glUniform1i(p.luz,0); if(p.nv!=-1) glUniform1i(p.nv,E.niebla); if(p.np!=-1) glUniform1i(p.np,E.niebla); if(p.ncol!=-1) glUniform4fv(p.ncol,1,col); if(p.at!=-1) glUniform1i(p.at,E.test); if(p.ref!=-1) glUniform1fv(p.ref,1,&E.ref); float z=0; if(p.ini!=-1) glUniform1fv(p.ini,1,&z); if(p.rcp!=-1) glUniform1fv(p.rcp,1,&z); } }
static void atrib(const Fmt& f,const uint8_t* b){ bool h[5]={}; for(int k=0;k<f.nc;k++){ const Campo& c=f.c[k]; if(c.uso<5&&!h[c.uso]){ h[c.uso]=true; glEnableVertexAttribArray(c.uso); glVertexAttribPointer(c.uso,c.n,c.byte?GL_UNSIGNED_BYTE:GL_FLOAT,c.byte?GL_TRUE:GL_FALSE,f.paso,b+c.desp); } } for(int i=0;i<5;i++) if(!h[i]){ if(i) glDisableVertexAttribArray(i); if(i==1||i==4) glVertexAttrib4f(i,1,1,1,1); } }
// Vertices siempre con puntero del cliente. Un bufer mapeado en rueda se probo en la Vita: rompia el dibujo y no ganaba velocidad (22-12-2026).
static Fmt fmtV(){ Fmt f; f.nc=3; f.c[0]={0,3,0,false}; f.c[1]={2,2,12,false}; f.c[2]={1,4,20,true}; f.paso=sizeof(V); return f; }
static Fmt corto(const Formato& f){ Fmt r; for(auto& c:f.c) if(c.uso<5&&r.nc<5) r.c[r.nc++]=c; r.paso=f.paso; return r; }
// ---- ejecutar la lista (en la Vita, en otro nucleo)
int porPasada=0; static std::map<std::string,std::pair<double,int>> pasadas; static const std::string& nomSh(int s);
static void apuntaPasada(const Lista& l,const Orden* a,double& t){ glFinish(); const double b=plat::segundos(); std::string k; if(a){ auto i=sup.find(a->act); char z[120]; int w=PW,h=PH; if(a->act>=0&&i!=sup.end()){ w=i->second.t.w/i->second.k; h=i->second.t.h/i->second.k; } snprintf(z,120,"sup %d %dx%d ultimo %s",a->act,w,h,a->op==O_DIBUJA?nomSh(l.f[(size_t)a->foto].sh).c_str():"limpia"); k=z; } else k="inicio"; auto& q=pasadas[k]; q.first+=b-t; q.second++; t=plat::segundos(); }
void informePasadas(int n){ calla(); std::vector<std::pair<double,std::string>> v; double s=0; for(auto& q:pasadas){ char z[200]; snprintf(z,200,"%5.2f ms (%.1f) %s",q.second.first*1000/n,(double)q.second.second/n,q.first.c_str()); v.push_back({q.second.first,z}); s+=q.second.first; } std::sort(v.rbegin(),v.rend()); registro("[pasada] total %.2f ms por imagen\n",s*1000/n); for(size_t i=0;i<v.size()&&i<16;i++) registro("[pasada] %s\n",v[i].second.c_str()); pasadas.clear(); }
static void hazOrden(const Lista& l,const Orden& o){ static const GLenum pr[]={0,GL_POINTS,GL_LINES,GL_LINE_STRIP,GL_TRIANGLES,GL_TRIANGLE_STRIP,GL_TRIANGLE_FAN}; const uint8_t* d=l.d.data()+o.des; double t0=gMideGl?plat::segundos():0;
    if(o.op==O_DIBUJA){ const Foto& q=l.f[(size_t)o.foto]; prepara(o,q); glBindBuffer(GL_ARRAY_BUFFER,o.vbo); atrib(o.fmt,o.vbo?nullptr:d); glDrawArrays(pr[o.prim>0&&o.prim<7?o.prim:4],0,o.n); if(o.vbo) glBindBuffer(GL_ARRAY_BUFFER,0); if(gMideGl){ gTGl+=plat::segundos()-t0; gNGl++; } }
    else if(o.op==O_LIMPIA){ ponFbo(o.act); const uint32_t c=(uint32_t)o.tex; glDisable(GL_SCISSOR_TEST); glColorMask(o.masc[0],o.masc[1],o.masc[2],o.masc[3]); puOk=false; glClearColor((c&255)/255.f,(c>>8&255)/255.f,(c>>16&255)/255.f,o.ref); glClear(GL_COLOR_BUFFER_BIT); if(gMideGl){ gTLim+=plat::segundos()-t0; gNLim++; } } }
/* Juntar pasadas: en la Vita cada cambio de superficie cuesta ~0,75 ms aunque solo pinte un punto (medido en la .79, 27-12-2026), y el juego alterna
   sin necesidad (principal, hierba, principal, hierba...). Dos pasadas a la misma superficie se unen si nada de lo que hay en medio lee o escribe lo
   que se mueve: la imagen es la misma. Los valores de los shaders viajan con cada dibujo, porque el orden cambia. */
bool juntar=true;
struct ValU{ int prim=0,n=0; std::vector<float> d; }; typedef std::map<GLint,std::shared_ptr<const ValU>> Valores;
static std::map<GLuint,std::shared_ptr<Valores>> uAhora; static std::map<GLuint,Valores> uPuesto;
struct Paso{ const Orden* o; std::shared_ptr<Valores> u; GLuint pr; }; struct Grupo{ int act; std::vector<Paso> p; std::vector<int> lee; bool soloLimpia; };
static bool tiene(const std::vector<int>& v,int x){ return std::find(v.begin(),v.end(),x)!=v.end(); }
static void ponValor(GLuint pr,GLint loc,const ValU& v){ if(enUso!=pr){ glUseProgram(pr); enUso=pr; } const float* d=v.d.data(); switch(v.prim){ case 0: glUniform1i(loc,(GLint)d[0]); break; case 1: glUniform1fv(loc,v.n,d); break; case 2: glUniform2fv(loc,v.n,d); break; case 3: glUniform3fv(loc,v.n,d); break; case 4: glUniform4fv(loc,v.n,d); break; default: glUniformMatrix4fv(loc,1,GL_FALSE,d); } }
static void ponValores(const Paso& p){ if(!p.pr) return; auto& ya=uPuesto[p.pr]; for(auto& q:ya) if(q.second&&(!p.u||!p.u->count(q.first))){ ValU z=*q.second; std::fill(z.d.begin(),z.d.end(),0.f); ponValor(p.pr,q.first,z); q.second=nullptr; } /* aun sin valor en ese momento: cero */ if(p.u) for(auto& q:*p.u){ auto& x=ya[q.first]; if(x!=q.second){ ponValor(p.pr,q.first,*q.second); x=q.second; } } }
static void ejecuta(Lista& l,bool fin=false){ static std::vector<Orden> cola; std::vector<Orden> antes; antes.swap(cola); std::vector<Grupo> g;
    auto mete=[&](const Orden& o,Paso p,const int* lee,int nl){ if(g.empty()||g.back().act!=o.act) g.push_back({o.act,{},{},true}); Grupo& k=g.back(); k.p.push_back(std::move(p)); if(o.op!=O_LIMPIA) k.soloLimpia=false; for(int i=0;i<nl;i++) if(!tiene(k.lee,lee[i])) k.lee.push_back(lee[i]); };
    for(auto& o:antes) mete(o,{&o,nullptr,0},nullptr,0);
    for(auto& o:l.o){ if(o.op==O_UNI){ auto& a=uAhora[o.vbo]; if(!a) a=std::make_shared<Valores>(); else if(a.use_count()>1) a=std::make_shared<Valores>(*a); auto v=std::make_shared<ValU>(); v->prim=o.prim; v->n=o.n; const float* d=(const float*)(l.d.data()+o.des); v->d.assign(d,d+(o.prim==0?1:o.prim<5?o.prim*o.n:16)); (*a)[o.tex]=v; continue; }
        if(o.op==O_LIMPIA){ mete(o,{&o,nullptr,0},nullptr,0); continue; }
        const Foto& q=l.f[(size_t)o.foto]; int lee[8],n=0; if(o.tex>=SUP) lee[n++]=o.tex-SUP; const bool sh=q.sh>=0&&P(q.sh).estado==1; for(int i=1;i<8;i++) if(q.et[i]>=SUP) lee[n++]=q.et[i]-SUP; const GLuint pr=sh?P(q.sh).id:0; auto u=uAhora.find(pr); mete(o,{&o,u==uAhora.end()?nullptr:u->second,pr},lee,n); }
    if(juntar){ std::vector<Grupo> r; for(auto& k:g){ int q=(int)r.size()-1; bool baja=true,sube=true; /* baja: la pasada vieja puede esperar a esta; sube: esta puede adelantarse */ int de=-1; for(int i=q;i>=0;i--){ if(r[i].act==k.act){ de=i; break; } }
            if(de>=0) for(int i=de+1;i<=q;i++){ if(tiene(r[i].lee,k.act)) baja=sube=false; if(tiene(r[de].lee,r[i].act)) baja=false; if(tiene(k.lee,r[i].act)) sube=false; }
            if(de<0||(!baja&&!sube)){ r.push_back(std::move(k)); continue; } Grupo& v=r[de]; v.p.insert(v.p.end(),std::make_move_iterator(k.p.begin()),std::make_move_iterator(k.p.end())); for(int x:k.lee) if(!tiene(v.lee,x)) v.lee.push_back(x); v.soloLimpia=v.soloLimpia&&k.soloLimpia; if(baja&&de<q){ Grupo t=std::move(v); r.erase(r.begin()+de); r.push_back(std::move(t)); } }
        /* una limpieza suelta al final se deja para el principio del cuadro siguiente: alli se une a la pasada que venga */
        if(fin) for(int i=(int)r.size()-1;i>=0;i--) if(r[i].soloLimpia&&r[i].act>=0){ bool lo=false; for(size_t j=i+1;j<r.size();j++) lo|=tiene(r[j].lee,r[i].act); if(lo) continue; for(auto& p:r[i].p) cola.push_back(*p.o); r.erase(r.begin()+i); }
        g.swap(r); }
    const Orden* previa=nullptr; double tPas=porPasada?plat::segundos():0; for(auto& k:g) for(auto& p:k.p){ const Orden& o=*p.o; if(porPasada){ if(previa&&(porPasada>2||previa->act!=o.act)) apuntaPasada(l,previa,tPas); previa=&o; } if(o.op==O_DIBUJA) ponValores(p); hazOrden(l,o); }
    if(porPasada&&previa) apuntaPasada(l,previa,tPas); l.o.clear(); l.f.clear(); l.d.clear(); }
// Una superficie no puede leerse a si misma mientras se dibuja en ella: se lee de una copia
// Pasa una superficie a media resolucion: el juego la sigue viendo del mismo tamano, se pintan 4 veces menos pixeles
void mitadSup(int s){ auto i=sup.find(s); if(i==sup.end()||i->second.k!=1||i->second.t.w<8||i->second.t.h<8) return; const int w=i->second.t.w,h=i->second.t.h,tmp=3000000,a=act;
    calla(); Sup n; n.k=2; n.t.w=w; n.t.h=h; n.t.id=hazTex(w/2,h/2,nullptr); sup[tmp]=n; supCopia(tmp,0,0,s,0,0,-1,0); calla(); std::swap(sup[s],sup[tmp]); supLibre(tmp); act=a; destinoReal(); }
static int propia(int t){ if(t<SUP||t-SUP!=act) return t; int w,h; tam(t,w,h); const int id=900000,sh=shAct; supMedir(id,w,h); supCopia(id,0,0,act,0,0,-1,0); shAct=sh; return SUP+id; }
static Orden& dibuja(int tex){ int et[8]; int n=0; if(shAct>=0&&P(shAct).estado==1) n=(int)P(shAct).mu.size(); for(int i=0;i<8;i++) et[i]=i&&i<=n?propia(etapaT[i]):-1; tex=propia(tex); auto& L=*lis; Foto q; memset((void*)&q,0,sizeof q); q.E=E; memcpy(q.M,M,sizeof M); q.sh=shAct; memcpy(q.et,et,sizeof et); if(act>=0&&act==recSup) memcpy(q.rec,recR,sizeof recR); if(L.f.empty()||memcmp(&L.f.back(),&q,sizeof q)) L.f.push_back(q); Orden& o=nuevaOrden(O_DIBUJA); o.foto=(int)L.f.size()-1; o.act=act; o.tex=tex; gDib++; return o; }
/* Tinte de color (shd_lutmap*) a la resolucion del juego: el juego lo pinta a 960x544 sobre una superficie de 448x252 ampliada. Se calcula en una superficie
   del tamano del origen y se amplia sin filtro: misma imagen, unas 4,6 veces menos pixeles con el efecto. Se enciende con --lutbajo 1. */
std::string quita,quien="?"; bool cuentaPix=false; static std::map<std::string,double> pix;
bool quitado(const std::string& n){ return !quita.empty()&&(","+quita+",").find(","+n+",")!=std::string::npos; }
static const std::string& nomSh(int s){ static std::vector<std::string> v; if(v.empty()){ auto L=R.D.lista(R.D.C["SHDR"].first); for(uint32_t e:L) v.push_back(R.D.txt(R.D.u(e))); } static const std::string no="-"; return s>=0&&s<(int)v.size()?v[s]:no; }
bool lutBajo=true;
static bool tinteBajo(const std::vector<V>& l,int tex){ if(!lutBajo||shAct<0||l.size()!=6||!E.mezcla||E.test||E.niebla||E.lin[0]) return false;
    static std::vector<signed char> es; if(es.empty()){ auto L=R.D.lista(R.D.C["SHDR"].first); for(uint32_t e:L) es.push_back(R.D.txt(R.D.u(e)).compare(0,10,"shd_lutmap")==0); } if(shAct>=(int)es.size()||!es[shAct]) return false;
    float x0=l[0].x,x1=x0,y0=l[0].y,y1=y0,u0=l[0].u,u1=u0,v0=l[0].v,v1=v0; for(auto& q:l){ x0=std::min(x0,q.x); x1=std::max(x1,q.x); y0=std::min(y0,q.y); y1=std::max(y1,q.y); u0=std::min(u0,q.u); u1=std::max(u1,q.u); v0=std::min(v0,q.v); v1=std::max(v1,q.v); }
    for(auto& q:l) if((q.x!=x0&&q.x!=x1)||(q.y!=y0&&q.y!=y1)||memcmp(&q.r,&l[0].r,4)) return false;
    const bool con=tex>=0; int w=4,h=4,W=0,H=0; if(con){ if(tex<SUP||tex-SUP==act||!tam(tex,W,H)) return false; const float a=(u1-u0)*W,b=(v1-v0)*H; w=(int)lroundf(a); h=(int)lroundf(b); if(w<1||h<1||fabsf(a-w)>0.01f||fabsf(b-h)>0.01f) return false; }
    float t[16],m[16]; mul(M[2],M[0],t); mul(t,M[1],m); int DW=PW,DH=PH; if(act>=0&&!tam(SUP+act,DW,DH)) return false; if(m[1]!=0||m[4]!=0) return false; if(fabsf(m[0])*(x1-x0)/2*DW<1.5f*w||fabsf(m[5])*(y1-y0)/2*DH<1.5f*h) return false;
    if(cuentaPix) pix[std::string("tintebajo | ")+nomSh(shAct)+" | chica"]+=(double)w*h; static int64_t cT=-1; static int nT=0; if(cT!=cuadroN){ cT=cuadroN; nT=0; } const int id=1000000+w*4096+h+20000000*std::min(nT++,3); /* una superficie por uso: asi las pasadas a la pantalla se pueden juntar */ if(!supHay(id)) supCrear(w,h,id);
    std::vector<V> a=l,b=l; for(int i=0;i<6;i++){ const bool der=con?l[i].u!=u0:l[i].x!=x0,aba=con?l[i].v!=v0:l[i].y!=y0; a[i].x=der?(float)w:0; a[i].y=aba?(float)h:0; a[i].z=0; b[i].u=der?1.f:0.f; b[i].v=aba?1.f:0.f; b[i].r=b[i].g=b[i].b=b[i].a=255; }
    static const Fmt f=fmtV(); const Estado e0=E; const int sh0=shAct,act0=act; float M0[3][16]; memcpy(M0,M,sizeof M);
    act=id; orto(0,0,w,h); { float uno[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}; memcpy(M[2],uno,64); } E.mezcla=false; E.masc[0]=E.masc[1]=E.masc[2]=E.masc[3]=true; E.cull=0; { Orden& o=dibuja(tex); o.fmt=f; o.n=6; o.prim=4; mete(o,a.data(),6*sizeof(V)); }
    act=act0; memcpy(M,M0,sizeof M); E=e0; shAct=-1; { Orden& o=dibuja(SUP+id); o.fmt=f; o.n=6; o.prim=4; mete(o,b.data(),6*sizeof(V)); } shAct=sh0; return true; }
/* shd_void_distort: el juego lo aplica cinco veces a la misma superficie, corrida un pixel. Se calcula una vez y se copia */
// El vacio de las catacumbas se pinta cinco veces: cuatro corridas un pixel, con color (el borde), y la de verdad en blanco
static void quitaBorde(std::vector<V>& l){ if(!sinBorde||shAct<0||l.size()%6) return; static int cual=-2; if(cual==-2){ cual=-1; auto L=R.D.lista(R.D.C["SHDR"].first); for(size_t i=0;i<L.size();i++) if(R.D.txt(R.D.u(L[i]))=="shd_void_distort") cual=(int)i; } if(shAct!=cual) return;
    size_t n=0; for(size_t q=0;q<l.size();q+=6) if(l[q].r==255&&l[q].g==255&&l[q].b==255){ for(int k=0;k<6;k++) l[n+k]=l[q+k]; n+=6; } l.resize(n); }
static bool vacio(const std::vector<V>& l,int tex){ if(!vacioUno||shAct<0||l.size()!=6||tex<SUP||tex-SUP==act||E.lin[0]) return false;
    static int cual=-2; if(cual==-2){ cual=-1; auto L=R.D.lista(R.D.C["SHDR"].first); for(size_t i=0;i<L.size();i++) if(R.D.txt(R.D.u(L[i]))=="shd_void_distort") cual=(int)i; } if(shAct!=cual) return false;
    float u0=l[0].u,u1=u0,v0=l[0].v,v1=v0,x0=l[0].x,y0=l[0].y; for(auto& q:l){ u0=std::min(u0,q.u); u1=std::max(u1,q.u); v0=std::min(v0,q.v); v1=std::max(v1,q.v); x0=std::min(x0,q.x); y0=std::min(y0,q.y); }
    int W,H; if(u0!=0||v0!=0||u1!=1||v1!=1||!tam(tex,W,H)) return false; const int id=2000000; if(!supHay(id)) supCrear(W,H,id); else { int w,h; tam(SUP+id,w,h); if(w!=W||h!=H) supMedir(id,W,H); }
    static const Fmt f=fmtV(); static int64_t hecho=-1; static int de=-1; std::vector<V> a=l,b=l; for(int i=0;i<6;i++){ const bool der=l[i].u!=u0,aba=l[i].v!=v0; a[i].x=der?(float)W:0; a[i].y=aba?(float)H:0; a[i].z=0; a[i].r=a[i].g=a[i].b=a[i].a=255; b[i].u=der?1.f:0.f; b[i].v=aba?1.f:0.f; }
    const Estado e0=E; const int sh0=shAct,act0=act;
    if(hecho!=cuadroN||de!=tex){ hecho=cuadroN; de=tex; float M0[3][16]; memcpy(M0,M,sizeof M); act=id; orto(0,0,W,H); float uno[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}; memcpy(M[2],uno,64); E.mezcla=false; E.test=false; E.cull=0; E.masc[0]=E.masc[1]=E.masc[2]=E.masc[3]=true; { Orden& o=dibuja(tex); o.fmt=f; o.n=6; o.prim=4; mete(o,a.data(),6*sizeof(V)); } act=act0; memcpy(M,M0,sizeof M); E=e0; }
    shAct=-1; { Orden& o=dibuja(SUP+id); o.fmt=f; o.n=6; o.prim=4; mete(o,b.data(),6*sizeof(V)); } shAct=sh0; return true; }
void vaciar(){ if(lote.empty()) return; std::vector<V> l; l.swap(lote); static const Fmt f=fmtV(); /* el lote se dibuja con el shader y los ajustes de cuando empezo */ const Estado e1=E; const int s1=shAct; E=loteE; shAct=loteSh; if(espia) registro("[dib] sup %d sh %d tex %d n %d (%.0f,%.0f)-(%.0f,%.0f) col %02x%02x%02x%02x mez %d %d,%d niebla %d\n",act,shAct,loteT,(int)l.size(),l[0].x,l[0].y,l[2].x,l[2].y,l[0].r,l[0].g,l[0].b,l[0].a,E.mezcla,E.s,E.d,E.niebla); gVert+=(int)l.size(); quitaBorde(l); if(!l.empty()&&!tinteBajo(l,loteT)&&!vacio(l,loteT)){ Orden& o=dibuja(loteT); o.fmt=f; o.n=(int)l.size(); o.prim=4; mete(o,l.data(),l.size()*sizeof(V)); } l.clear(); if(lote.empty()) lote.swap(l); E=e1; shAct=s1; }
// Espera al otro nucleo y termina aqui lo pendiente: despues se puede hablar con la grafica directamente
void calla(){ vaciar(); esperaHilo(); ejecuta(*lis); bAct=-9; }
static void trabaja(){ while(true){ hay.espera(); const double a=plat::segundos(); ejecuta(*otra,true); ponFbo(-1); const double b=plat::segundos(); plat::presentar(); gTOrden+=b-a; gTMostrar+=plat::segundos()-b; libre.da(); } }
void presenta(){ vaciar(); esperaHilo(); std::swap(lis,otra); bCuadro++;
#ifdef __vita__
    if(!gSinHilo&&listoHilo){ static bool ya=false; if(!ya){ ya=true; plat::hilo(trabaja,2,0x80000); } ocupado=true; hay.da(); return; }
#endif
    (void)trabaja; ejecuta(*otra,true); ponFbo(-1); plat::presentar(); }
bool mudo=false;
// true: no dibujar (efecto apagado). De paso suma el area, recortada al destino, de cada triangulo
static bool mira(const float* p,int paso,int n,bool abanico){ if(shAct>=0&&!quita.empty()&&quitado(nomSh(shAct))) return true; if(!cuentaPix) return false; float t[16],m[16]; mul(M[2],M[0],t); mul(t,M[1],m); int W=960,H=544; if(act>=0) tam(SUP+act,W,H); double a=0;
    auto q=[&](int i,double& x,double& y){ const float* v=(const float*)((const uint8_t*)p+(size_t)i*paso); x=std::min((double)W,std::max(0.,(double)((v[0]*m[0]+v[1]*m[4]+m[12]+1)*W/2))); y=std::min((double)H,std::max(0.,(double)((v[0]*m[1]+v[1]*m[5]+m[13]+1)*H/2))); };
    for(int i=0;i+2<n;i+=abanico?1:3){ double x0,y0,x1,y1,x2,y2; q(i,x0,y0); q(i+1,x1,y1); q(i+2,x2,y2); a+=fabs((x1-x0)*(y2-y0)-(x2-x0)*(y1-y0))/2; }
    pix[quien+" | "+nomSh(shAct)+(W>600?" | grande":" | chica")]+=a; return false; }
void informePix(int c){ std::vector<std::pair<double,std::string>> v; double s=0; for(auto& q:pix){ v.push_back({q.second/c,q.first}); s+=q.second/c; } std::sort(v.rbegin(),v.rend()); registro("[pix] total %.0f miles por cuadro\n",s/1000); for(size_t i=0;i<v.size()&&i<25;i++) registro("[pix] %6.0f %s\n",v[i].first/1000,v[i].second.c_str()); }
static void tri0(int t,const V* v,int n);
void tri(int t,const V* v,int n){ if(mudo) return; if((cuentaPix||!quita.empty())&&mira(&v->x,sizeof(V),n,false)) return; if(!quita.empty()&&shAct>=0&&quitado("plano:"+nomSh(shAct))){ const int s=shAct; shAct=-1; tri0(t,v,n); shAct=s; return; } tri0(t,v,n); }
static void tri0(int t,const V* v,int n){ if(t!=loteT||shAct!=loteSh||lote.size()+n>24000) vaciar(); else if(!lote.empty()&&memcmp((const void*)&E,(const void*)&loteE,sizeof E)) vaciar(); if(lote.empty()){ loteT=t; loteSh=shAct; loteE=E; } lote.insert(lote.end(),v,v+n); }
void shader(int i){ shAct=i; } /* el corte del lote se decide al dibujar */ int shaderActual(){ return shAct; } bool shaderBien(int i){ return i>=0&&i<(int)R.D.sha.size()&&P(i).estado==1; }
static int comps(int s,const std::string& n){ uint32_t e=R.D.lista(R.D.C["SHDR"].first)[s]; for(int k:{8,12}){ std::string t=R.D.txt(R.D.u(e+k)); size_t q=0; while((q=t.find("uniform",q))!=std::string::npos){ size_t f=t.find(';',q); std::string l=t.substr(q+7,f-q-7); q=f; size_t z=l.find(n); if(z==std::string::npos||(z&&(isalnum((unsigned char)l[z-1])||l[z-1]=='_'))||(z+n.size()<l.size()&&(isalnum((unsigned char)l[z+n.size()])||l[z+n.size()]=='_'))) continue; for(int c=2;c<5;c++) if(l.find("vec"+std::to_string(c))!=std::string::npos) return c; if(l.find("mat4")!=std::string::npos) return 16; if(l.find("mat3")!=std::string::npos) return 9; return 1; } } return 1; }
int uniforme(int s,const std::string& n){ auto k=std::make_pair(s,n); auto i=uniN.find(k); if(i!=uniN.end()) return i->second; GLint l=-1; if(shaderBien(s)){ calla(); l=glGetUniformLocation(P(s).id,n=="texture"?"textura_":n.c_str()); } int r=-1; if(l!=-1){ uni.push_back({s,l,n,comps(s,n)}); r=(int)uni.size()-1; } return uniN[k]=r; }
int muestreador(int s,const std::string& n){ if(!shaderBien(s)) return -1; auto& m=P(s).mu; for(size_t i=0;i<m.size();i++) if(m[i].first==n||(n=="texture"&&m[i].first=="textura_")) return (int)i+1; return n=="gm_BaseTexture"?0:-1; }
static bool usa(int u){ return u>=0&&u<(int)uni.size()&&uni[u].sh==shAct&&shAct>=0&&P(shAct).estado==1; }
static void ponU(int u,int tipo,int n,const float* v,size_t bytes){ auto& q=uni[u]; if(q.tipo==tipo&&q.ult.size()*4==bytes&&!memcmp(q.ult.data(),v,bytes)) return; q.tipo=tipo; q.ult.assign(v,v+bytes/4); if(loteSh==shAct) vaciar(); Orden& o=nuevaOrden(O_UNI); o.vbo=P(shAct).id; o.tex=uni[u].loc; o.prim=tipo; o.n=n; mete(o,v,bytes); }
void ponLista(int u,const std::vector<float>& v){ if(u<0||u>=(int)uni.size()) return; int c=uni[u].comp; if(c==16){ if(v.size()>=16) ponM(u,v.data()); return; } pon(u,v.data(),c,(int)v.size()/c); }
void pon(int u,const float* v,int c,int n){ if(!usa(u)||n<1) return; if(n==1&&uni[u].comp<5) c=uni[u].comp; c=std::max(1,std::min(4,c)); ponU(u,c,n,v,(size_t)c*n*4); }
void ponI(int u,int v){ if(usa(u)){ float f=(float)v; ponU(u,0,1,&f,4); } } void ponM(int u,const float* m){ if(usa(u)) ponU(u,16,1,m,64); }
void etapa(int e,int t){ if(e<1||e>7||etapaT[e]==t) return; vaciar(); etapaT[e]=t; }
void enviar(int prim,const Formato& f,const uint8_t* d,int n,int tex,unsigned& vbo,bool fijo){ if(n<1||mudo) return; if((cuentaPix||!quita.empty())&&mira((const float*)d,f.paso,n,prim>4)) return; vaciar(); if(espia) registro("[dib] sup %d sh %d tex %d enviar prim %d n %d paso %d\n",act,shAct,tex,prim,n,f.paso); if(espia&&getenv("RM_VERT")) for(int i=0;i<n;i+=6){ char z[400]; int m=0; const float* q=(const float*)(d+(size_t)i*f.paso); for(int j=0;j<f.paso/4&&m<360;j++) m+=snprintf(z+m,400-m," %.5g",q[j]); registro("  %s\n",z); } if(fijo&&!vbo){ calla(); GLuint b; glGenBuffers(1,&b); glBindBuffer(GL_ARRAY_BUFFER,b); glBufferData(GL_ARRAY_BUFFER,(GLsizeiptr)f.paso*n,d,GL_STATIC_DRAW); glBindBuffer(GL_ARRAY_BUFFER,0); vbo=b; } Orden& o=dibuja(tex); o.fmt=corto(f); o.n=n; o.prim=prim>0&&prim<7?prim:4; if(fijo) o.vbo=vbo; else mete(o,d,(size_t)f.paso*n); gVert+=n; }
void borrarVbo(unsigned v){ if(v){ calla(); GLuint b=v; glDeleteBuffers(1,&b); } }
void cuadroNuevo(){ static const bool ver=getenv("RM_PAG")!=nullptr; if(ver){ static int sl=-1; static std::map<int,int> u; if(sl!=R.sala){ if(sl>=0){ std::string z; for(auto& q:u) z+=" "+std::to_string(q.first); registro("[pag] sala %d:%s\n",sl,z.c_str()); } u.clear(); sl=R.sala; } for(auto& q:pag) if(q.second.uso==cuadroN) u[q.first]++; } cuadroN++; act=-1; pila.clear(); }
}
