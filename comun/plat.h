// Capa minima de plataforma: ventana, mando, sonido y triangulos. PC = SDL2 + OpenGL; Vita = vitaGL.
#pragma once
#include <cstdint>
#include <string>
namespace plat {
enum Boton : uint32_t { ARR=1, ABA=2, IZQ=4, DER=8, CRUZ=16, CIRC=32, CUAD=64, TRI=128, BOT_L=256, BOT_R=512, START=1024, SELECT=2048 };
struct Mando { uint32_t b=0, pulsado=0; float lx=0, ly=0, rx=0, ry=0; };
struct Vert { float x,y,u,v; uint8_t r,g,b,a; };
bool iniciar(const char* titulo);
bool cuadro(Mando& m);                      // lee entrada; false = salir
void presentar();
void cerrar();
double segundos();
void limpiar(float r,float g,float b);
unsigned textura(int w,int h,const uint8_t* rgba,bool suave=false);
void borrarTextura(unsigned t);
void triangulos(const Vert* v,int n,unsigned tex);   // coordenadas 960x544; tex 0 = color liso
void sonido(void(*mezcla)(int16_t* estereo,int cuadros));  // 48 kHz
std::string recurso(const char* nombre);    // archivo que viaja con el programa
std::string guardado(const char* nombre);   // archivo de partida
bool captura(const char* bmp);              // solo PC
void registro(const char* fmt,...);
}
