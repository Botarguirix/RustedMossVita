// GPU del runner: lotes de triangulos, estados de GameMaker, superficies, shaders del original y buferes de vertices.
#pragma once
#include "vm.h"
extern bool gSinHilo,gSinVbo,gSinUni,gSinSimple,gMideGl; extern double gTGl,gTFbo,gTLim; extern int gNGl,gNFbo,gNEng,gNLim; /* atajos de dibujo: se apagan con --sin para comparar; --mide 1 suma el tiempo de enviar */
namespace gfx {
extern bool mudo;   // cuadro que no se enseña: la logica corre pero no se manda nada a la grafica
// Numeros de textura: 0..N-1 paginas del data.win; 1000+ creadas al vuelo; 100000+s superficie s; -1 blanca
enum { DIN=1000, SUP=100000 };
extern std::string quita,quien; extern bool cuentaPix; /* medir: --quita a,b apaga efectos u objetos; --pix N cuenta pixeles desde el paso N */
bool quitado(const std::string& n); void informePix(int cuadros);
extern bool juntar; extern int vueltas,porPasada; void informePasadas(int n); /* --mide 2 o 3: espera a la grafica tras cada pasada o cada dibujo y dice cuanto tardo */ extern std::string medio; void mitadSup(int sup); // --medio: superficies del fondo a media resolucion
extern bool sinBorde; // sin el borde (--borde si lo pone) del vacio de las catacumbas (4 pasadas menos)
extern bool recFondo,vacioUno; void recorta(int sup,int x,int y,int w,int h); /* dos abaratamientos sin cambio de imagen: se apagan con --sin fondo,vacio */
extern double gTEspera,gTOrden,gTMostrar; /* reparto: espera del juego, envio de ordenes y entrega de la imagen */
extern bool sinFuera; /* no llamar al dibujo de hierba, arboles y trampillas fuera de camara; --sin fuera */
extern bool lutBajo; /* tinte de color a la resolucion del juego */
struct V{ float x,y,z,u,v; uint8_t r,g,b,a; };
struct Estado{ bool mezcla=true,test=false,niebla=false,zt=false,zw=false; int cull=0; int s=5,d=6,sa=5,da=6; bool masc[4]={true,true,true,true}; float ref=0; uint32_t colN=0; bool lin[8]={},rep[8]={}; };
struct Campo{ int uso,n,desp; bool byte; };          // uso: 0 posicion 1 color 2 textura 3 normal 4 color2
struct Formato{ std::vector<Campo> c; int paso=0; };
extern Estado E;                                    // tras cambiarlo: tocado()
extern int gDib,gVert; extern bool espia;           // espia: apunta cada dibujo en el registro
bool iniciar(); void inicio(); void prepara();
void tocado();                                      // vacia el lote antes de cambiar un estado
void vaciar(); void calla(); void presenta();       // calla: termina todo lo pendiente (antes de hablar directamente con la grafica); presenta: ensena el cuadro
void tri(int tex,const V* v,int n);
bool tam(int tex,int& w,int& h);
int nueva(int w,int h,const uint8_t* rgba); void borrar(int tex); bool leerTex(int tex,std::vector<uint8_t>& p,int& w,int& h);
int supCrear(int w,int h,int id=-1); bool supHay(int s); void supLibre(int s); void supMedir(int s,int w,int h); bool supDestino(int s); void supVuelve(); int supActual(); bool supLeer(int s,std::vector<uint8_t>& p); void supEscribir(int s,const uint8_t* p); void supCopia(int d,int x,int y,int s,int sx,int sy,int w,int h);
void limpiar(uint32_t col,float a);
extern float M[3][16];                              // 0 vista, 1 proyeccion, 2 mundo (orden de GameMaker)
void matriz(int i,const float* m); void orto(double x,double y,double w,double h,double ang=0); void mul(const float* a,const float* b,float* r);
void shader(int i); int shaderActual(); bool shaderBien(int i); int uniforme(int sh,const std::string& n); int muestreador(int sh,const std::string& n); void pon(int u,const float* v,int comp,int n); void ponLista(int u,const std::vector<float>& v); void ponI(int u,int v); void ponM(int u,const float* m); void etapa(int e,int tex);
void enviar(int prim,const Formato& f,const uint8_t* d,int n,int tex,unsigned& vbo,bool fijo); void borrarVbo(unsigned v);
int copiaPantalla(); void paraCaptura(); void cuadroNuevo(); size_t memTex();
}
