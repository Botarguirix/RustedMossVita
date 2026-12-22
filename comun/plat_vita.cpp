#include "plat.h"
#include <vitaGL.h>
#include <psp2/ctrl.h>
#include <psp2/touch.h>
#include <psp2/kernel/clib.h>
#include <psp2/audioout.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/io/stat.h>
#include <psp2/power.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#ifndef CARPETA
#define CARPETA "ux0:data/rustedmoss"
#endif
namespace plat {
#include "plat_gl.inc"
// La Vita no tiene L2/R2: mitad izquierda y derecha del panel trasero. El delantero hace de raton.
// tactil.txt: 2 (normal), 1 gatillos delante, 3 en los dos paneles, 0 sin gatillos.
static int tactil=2;
static void(*M)(int16_t*,int);
void registro(const char* f,...){ va_list a; char b[1024]; va_start(a,f); vsnprintf(b,sizeof b,f,a); va_end(a); sceClibPrintf("%s",b);
    static FILE* h=nullptr; if(!h) h=fopen(CARPETA "/registro.txt","w"); if(h){ fputs(b,h); fflush(h); } }
bool iniciar(const char*){
    sceIoMkdir("ux0:data",0777); sceIoMkdir(CARPETA,0777); sceIoMkdir(CARPETA "/partidas",0777); sceIoMkdir(CARPETA "/cache",0777);
    SceIoStat st; if(sceIoGetstat("ur0:data/libshacccg.suprx",&st)<0 && sceIoGetstat("ur0:data/external/libshacccg.suprx",&st)<0) registro("[aviso] falta ur0:data/libshacccg.suprx\n");
    sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_START); sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK,SCE_TOUCH_SAMPLING_STATE_START); if(FILE* f=fopen(CARPETA "/tactil.txt","r")){ if(fscanf(f,"%d",&tactil)!=1) tactil=2; fclose(f); }
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE); vglInitExtended(0,960,544,8*1024*1024,SCE_GXM_MULTISAMPLE_NONE); vglWaitVblankStart(GL_TRUE);
    glViewport(0,0,960,544); glBase(); return true;
}
bool cuadro(Mando& m){
    SceCtrlData c{}; sceCtrlPeekBufferPositive(0,&c,1); uint32_t b=0;
    static const uint32_t t[][2]={{SCE_CTRL_UP,ARR},{SCE_CTRL_DOWN,ABA},{SCE_CTRL_LEFT,IZQ},{SCE_CTRL_RIGHT,DER},{SCE_CTRL_CROSS,CRUZ},{SCE_CTRL_CIRCLE,CIRC},{SCE_CTRL_SQUARE,CUAD},{SCE_CTRL_TRIANGLE,TRI},{SCE_CTRL_LTRIGGER,BOT_L},{SCE_CTRL_RTRIGGER,BOT_R},{SCE_CTRL_START,START},{SCE_CTRL_SELECT,SELECT}};
    for(auto& x:t) if(c.buttons&x[0]) b|=x[1];
    for(int p=0;p<2;p++) if(tactil&(1<<p)){ SceTouchData d{}; sceTouchPeek(p?SCE_TOUCH_PORT_BACK:SCE_TOUCH_PORT_FRONT,&d,1); for(unsigned i=0;i<d.reportNum;i++) b|=d.report[i].x<960?GAT_L:GAT_R; }
    m.mb=0; if(!(tactil&1)){ SceTouchData d{}; sceTouchPeek(SCE_TOUCH_PORT_FRONT,&d,1); if(d.reportNum){ m.mx=d.report[0].x/2.f; m.my=d.report[0].y/2.f; m.mb=1; } }
    auto e=[](uint8_t v){ return (v-127.5f)/127.5f; }; m.lx=e(c.lx); m.ly=e(c.ly); m.rx=e(c.rx); m.ry=e(c.ry);
    m.pulsado=b&~m.b; m.b=b; return true;
}
void presentar(){ vglSwapBuffers(GL_FALSE); }
void sinEspera(){}
void cerrar(){ sceKernelExitProcess(0); }
double segundos(){ return sceKernelGetProcessTimeWide()/1e6; }
static int hilo(SceSize,void*){ int p=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN,1024,48000,SCE_AUDIO_OUT_MODE_STEREO); if(p<0) return 0;
    static int16_t b[2][2048]; for(int i=0;;i^=1){ M(b[i],1024); sceAudioOutOutput(p,b[i]); } }
void sonido(void(*f)(int16_t*,int)){ M=f; int t=sceKernelCreateThread("sonido",hilo,0x10000100-20,0x10000,0,0,nullptr); if(t>=0) sceKernelStartThread(t,0,nullptr); }
std::string recurso(const char* n){ return std::string("app0:")+n; }
std::string guardado(const char* n){ return std::string(CARPETA "/")+n; }
std::string partida(const char* n){ return guardado((std::string("partidas/")+n).c_str()); }
void carpeta(const std::string& r){ for(size_t i=1;i<=r.size();i++) if(i==r.size()||r[i]=='/'||r[i]=='\\') if(r[i-1]!=':'&&r[i-1]!='/') sceIoMkdir(r.substr(0,i).c_str(),0777); }
bool captura(const char*){ return false; }
}
