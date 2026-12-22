#include "plat.h"
#include <vitaGL.h>
#include <psp2/ctrl.h>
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
static void(*M)(int16_t*,int);
void registro(const char* f,...){ va_list a; char b[1024]; va_start(a,f); vsnprintf(b,sizeof b,f,a); va_end(a); sceClibPrintf("%s",b);
    static FILE* h=nullptr; if(!h) h=fopen(CARPETA "/registro.txt","w"); if(h){ fputs(b,h); fflush(h); } }
bool iniciar(const char*){
    sceIoMkdir("ux0:data",0777); sceIoMkdir(CARPETA,0777);
    SceIoStat st; if(sceIoGetstat("ur0:data/libshacccg.suprx",&st)<0 && sceIoGetstat("ur0:data/external/libshacccg.suprx",&st)<0) registro("[aviso] falta ur0:data/libshacccg.suprx\n");
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE); vglInitExtended(0,960,544,8*1024*1024,SCE_GXM_MULTISAMPLE_NONE); vglWaitVblankStart(GL_TRUE);
    glViewport(0,0,960,544); glBase(); return true;
}
bool cuadro(Mando& m){
    SceCtrlData c{}; sceCtrlPeekBufferPositive(0,&c,1); uint32_t b=0;
    static const uint32_t t[][2]={{SCE_CTRL_UP,ARR},{SCE_CTRL_DOWN,ABA},{SCE_CTRL_LEFT,IZQ},{SCE_CTRL_RIGHT,DER},{SCE_CTRL_CROSS,CRUZ},{SCE_CTRL_CIRCLE,CIRC},{SCE_CTRL_SQUARE,CUAD},{SCE_CTRL_TRIANGLE,TRI},{SCE_CTRL_LTRIGGER,BOT_L},{SCE_CTRL_RTRIGGER,BOT_R},{SCE_CTRL_START,START},{SCE_CTRL_SELECT,SELECT}};
    for(auto& x:t) if(c.buttons&x[0]) b|=x[1];
    auto e=[](uint8_t v){ return (v-127.5f)/127.5f; }; m.lx=e(c.lx); m.ly=e(c.ly); m.rx=e(c.rx); m.ry=e(c.ry);
    m.pulsado=b&~m.b; m.b=b; return true;
}
void presentar(){ vglSwapBuffers(GL_FALSE); }
void cerrar(){ sceKernelExitProcess(0); }
double segundos(){ return sceKernelGetProcessTimeWide()/1e6; }
static int hilo(SceSize,void*){ int p=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN,1024,48000,SCE_AUDIO_OUT_MODE_STEREO); if(p<0) return 0;
    static int16_t b[2][2048]; for(int i=0;;i^=1){ M(b[i],1024); sceAudioOutOutput(p,b[i]); } }
void sonido(void(*f)(int16_t*,int)){ M=f; int t=sceKernelCreateThread("sonido",hilo,0x10000100-20,0x10000,0,0,nullptr); if(t>=0) sceKernelStartThread(t,0,nullptr); }
std::string recurso(const char* n){ return std::string("app0:")+n; }
std::string guardado(const char* n){ return std::string(CARPETA "/")+n; }
bool captura(const char*){ return false; }
}
