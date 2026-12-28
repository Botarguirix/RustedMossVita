// Capa minima de plataforma: ventana, mando, sonido y triangulos. PC = SDL2 + OpenGL; Vita = vitaGL.
#pragma once
#include <cstdint>
#include <string>
// Tamano real de la pantalla dibujada. En la Vita se pinta a 720x408 y la consola lo estira: 44 % menos de pixeles.
#ifdef __vita__
constexpr int PW=720,PH=408;
#else
constexpr int PW=960,PH=544;
#endif
namespace plat {
enum Boton : uint32_t { ARR=1, ABA=2, IZQ=4, DER=8, CRUZ=16, CIRC=32, CUAD=64, TRI=128, BOT_L=256, BOT_R=512, START=1024, SELECT=2048, GAT_L=4096, GAT_R=8192 };
struct Mando { uint32_t b=0, pulsado=0; float lx=0, ly=0, rx=0, ry=0; float mx=480, my=272; uint32_t mb=0; };   // raton en 960x544; en la Vita, el panel delantero
struct Vert { float x,y,u,v; uint8_t r,g,b,a; };
inline bool vsync=true; inline int escenas=4; /* pasadas por imagen que admite cada superficie de la Vita (tope 8) */
bool iniciar(const char* titulo);
bool cuadro(Mando& m);                      // lee entrada; false = salir
void presentar();
void cerrar();
void sinEspera();                           // pruebas: sin esperar a la pantalla
double segundos();
void limpiar(float r,float g,float b);
unsigned textura(int w,int h,const uint8_t* rgba,bool suave=false);
void borrarTextura(unsigned t);
void triangulos(const Vert* v,int n,unsigned tex);   // coordenadas 960x544; tex 0 = color liso
// Hilos y candado propios: en la Vita los de la biblioteca estandar no son de fiar
void hilo(void(*f)(),int nucleo,int pila=0x20000); void duerme(int ms); void pgoVuelca(); // solo en la compilacion que toma medidas
struct Cerrojo{ void* p; Cerrojo(); void lock(); void unlock(); }; struct Senal{ void* p; Senal(); void da(); void espera(); }; // Senal: un hilo la da, otro la espera
void sonido(void(*mezcla)(int16_t* estereo,int cuadros));  // 48 kHz
std::string recurso(const char* nombre);    // archivo que viaja con el programa
std::string guardado(const char* nombre);   // archivo de partida
std::string partida(const char* nombre);    // partidas y ajustes: carpeta propia, nunca encima de los originales
void carpeta(const std::string& ruta);      // crea la carpeta y las que falten
void ponTactil(int modo);                   // gatillos L2/R2: 0 no, 1 panel trasero solo arriba, 2 trasero entero, 3 pantalla
bool captura(const char* bmp);              // solo PC
void registro(const char* fmt,...);
}
