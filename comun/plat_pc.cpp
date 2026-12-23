#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include "plat.h"
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <direct.h>
#include <cstdlib>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <vector>
namespace plat {
#include "plat_gl.inc"
static SDL_Window* W; static SDL_GameController* C; static void(*M)(int16_t*,int);
void registro(const char* f,...){ va_list a; va_start(a,f); printf("%7.2f ",SDL_GetTicks()/1000.0); vprintf(f,a); va_end(a); fflush(stdout); }
bool iniciar(const char* t){
    SDL_SetMainReady(); if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_GAMECONTROLLER)){ registro("SDL: %s\n",SDL_GetError()); return false; }
    W=SDL_CreateWindow(t,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,960,544,SDL_WINDOW_OPENGL); if(!W||!SDL_GL_CreateContext(W)) return false;
    SDL_GL_SetSwapInterval(1); for(int i=0;i<SDL_NumJoysticks();i++) if((C=SDL_GameControllerOpen(i))) break;
    glBase(); carpeta(partida("x").substr(0,partida("x").size()-2)); return true;
}
static bool sinRaton=false;
bool cuadro(Mando& m){
    SDL_Event e; while(SDL_PollEvent(&e)) if(e.type==SDL_QUIT) return false;
    const Uint8* k=SDL_GetKeyboardState(nullptr); uint32_t b=0; m.lx=m.ly=m.rx=m.ry=0; { int x,y; Uint32 z=SDL_GetMouseState(&x,&y); if(SDL_GetMouseFocus()==W&&!sinRaton){ m.mx=(float)x; m.my=(float)y; m.mb=(z&SDL_BUTTON_LMASK?1:0)|(z&SDL_BUTTON_RMASK?2:0); } }
    struct{int s;uint32_t b;} t[]={{SDL_SCANCODE_UP,ARR},{SDL_SCANCODE_DOWN,ABA},{SDL_SCANCODE_LEFT,IZQ},{SDL_SCANCODE_RIGHT,DER},{SDL_SCANCODE_Z,CRUZ},{SDL_SCANCODE_X,CIRC},{SDL_SCANCODE_C,CUAD},{SDL_SCANCODE_V,TRI},{SDL_SCANCODE_A,BOT_L},{SDL_SCANCODE_S,BOT_R},{SDL_SCANCODE_RETURN,START},{SDL_SCANCODE_BACKSPACE,SELECT},{SDL_SCANCODE_Q,GAT_L},{SDL_SCANCODE_W,GAT_R}};
    for(auto& x:t) if(k[x.s]) b|=x.b;
    if(C){ struct{SDL_GameControllerButton s;uint32_t b;} g[]={{SDL_CONTROLLER_BUTTON_DPAD_UP,ARR},{SDL_CONTROLLER_BUTTON_DPAD_DOWN,ABA},{SDL_CONTROLLER_BUTTON_DPAD_LEFT,IZQ},{SDL_CONTROLLER_BUTTON_DPAD_RIGHT,DER},{SDL_CONTROLLER_BUTTON_A,CRUZ},{SDL_CONTROLLER_BUTTON_B,CIRC},{SDL_CONTROLLER_BUTTON_X,CUAD},{SDL_CONTROLLER_BUTTON_Y,TRI},{SDL_CONTROLLER_BUTTON_LEFTSHOULDER,BOT_L},{SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,BOT_R},{SDL_CONTROLLER_BUTTON_START,START},{SDL_CONTROLLER_BUTTON_BACK,SELECT}};
        for(auto& x:g) if(SDL_GameControllerGetButton(C,x.s)) b|=x.b;
        auto ax=[&](SDL_GameControllerAxis a){ return SDL_GameControllerGetAxis(C,a)/32767.f; };
        m.lx=ax(SDL_CONTROLLER_AXIS_LEFTX); m.ly=ax(SDL_CONTROLLER_AXIS_LEFTY); m.rx=ax(SDL_CONTROLLER_AXIS_RIGHTX); m.ry=ax(SDL_CONTROLLER_AXIS_RIGHTY); if(ax(SDL_CONTROLLER_AXIS_TRIGGERLEFT)>.3f) b|=GAT_L; if(ax(SDL_CONTROLLER_AXIS_TRIGGERRIGHT)>.3f) b|=GAT_R; }
    m.pulsado=b&~m.b; m.b=b; return true;
}
void presentar(){ static int n=0; if(sinRaton&&++n%60){ glFlush(); return; } SDL_GL_SwapWindow(W); }
void sinEspera(){ sinRaton=true; SDL_GL_SetSwapInterval(0); }
void cerrar(){ SDL_Quit(); }
double segundos(){ return SDL_GetPerformanceCounter()/(double)SDL_GetPerformanceFrequency(); }
static void cb(void*,Uint8* s,int n){ M((int16_t*)s,n/4); }
void sonido(void(*f)(int16_t*,int)){ M=f; SDL_AudioSpec a{}; a.freq=48000; a.format=AUDIO_S16SYS; a.channels=2; a.samples=1024; a.callback=cb; if(!SDL_OpenAudio(&a,nullptr)) SDL_PauseAudio(0); }
std::string recurso(const char* n){ char* b=SDL_GetBasePath(); std::string r=std::string(b?b:"")+n; SDL_free(b); return r; }
void hilo(void(*f)(),int,int){ std::thread(f).detach(); }
void duerme(int ms){ std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
struct SenalPc{ std::mutex m; std::condition_variable c; int n=0; }; Senal::Senal(){ p=new SenalPc; } void Senal::da(){ auto* s=(SenalPc*)p; { std::lock_guard<std::mutex> q(s->m); s->n++; } s->c.notify_one(); } void Senal::espera(){ auto* s=(SenalPc*)p; std::unique_lock<std::mutex> q(s->m); s->c.wait(q,[&]{ return s->n>0; }); s->n--; }
Cerrojo::Cerrojo(){ p=new std::mutex; } void Cerrojo::lock(){ ((std::mutex*)p)->lock(); } void Cerrojo::unlock(){ ((std::mutex*)p)->unlock(); }
std::string guardado(const char* n){ return recurso(n); }
std::string partida(const char* n){ if(const char* d=getenv("RM_PARTIDAS")) return std::string(d)+"/"+n; return guardado((std::string("partidas/")+n).c_str()); }
void carpeta(const std::string& r){ for(size_t i=1;i<=r.size();i++) if(i==r.size()||r[i]=='/'||r[i]=='\\') if(r[i-1]!=':'&&r[i-1]!='/') mkdir(r.substr(0,i).c_str()); }
void ponTactil(int){}
bool captura(const char* f){ std::vector<uint8_t> p(960*544*4),q(p.size()); glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,p.data());
    for(int y=0;y<544;y++) memcpy(&q[y*3840],&p[(543-y)*3840],3840);
    SDL_Surface* s=SDL_CreateRGBSurfaceFrom(q.data(),960,544,32,3840,0xff,0xff00,0xff0000,0); int r=SDL_SaveBMP(s,f); SDL_FreeSurface(s); return !r; }
}
