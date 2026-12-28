#include "plat.h"
#include <vitaGL.h>
#include <psp2/ctrl.h>
#include <psp2/touch.h>
#include <psp2/display.h>
#include <psp2/kernel/clib.h>
#include <psp2/audioout.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/io/stat.h>
#include <psp2/io/fcntl.h>
#include <psp2/power.h>
#include <malloc.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <vector>
#ifndef CARPETA
#define CARPETA "ux0:data/rustedmoss"
#endif
int _newlib_heap_size_user=128*1024*1024; unsigned int sceUserMainThreadStackSize=4*1024*1024;
namespace plat {
#include "plat_gl.inc"
// La Vita no tiene L2/R2: mitad izquierda y derecha del panel trasero. El delantero hace de raton.
// Se elige en el menu MODS. "Solo arriba" deja libre el centro y la mitad de abajo, donde descansan los dedos (como en Valdis).
static int tactil=2; static bool soloArriba=true; void ponTactil(int m){ tactil=m==0?0:m==3?1:2; soloArriba=m==1; }
static void(*M)(int16_t*,int);
void registro(const char* f,...){ va_list a; char b[1056]; int h0=snprintf(b,32,"%7.2f ",sceKernelGetProcessTimeWide()/1e6); va_start(a,f); vsnprintf(b+h0,sizeof b-h0,f,a); va_end(a); sceClibPrintf("%s",b);
    static bool ya=false; SceUID h=sceIoOpen(CARPETA "/registro.txt",SCE_O_WRONLY|SCE_O_CREAT|(ya?SCE_O_APPEND:SCE_O_TRUNC),0666); ya=true; if(h>=0){ sceIoWrite(h,b,strlen(b)); sceIoClose(h); } }
bool iniciar(const char*){
    scePowerSetArmClockFrequency(444); scePowerSetBusClockFrequency(222); scePowerSetGpuClockFrequency(222); scePowerSetGpuXbarClockFrequency(166); sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(),SCE_KERNEL_CPU_MASK_USER_0);
    sceIoMkdir("ux0:data",0777); sceIoMkdir(CARPETA,0777); sceIoMkdir(CARPETA "/partidas",0777); sceIoMkdir(CARPETA "/cache",0777);
    SceIoStat st; if(sceIoGetstat("ur0:data/libshacccg.suprx",&st)<0 && sceIoGetstat("ur0:data/external/libshacccg.suprx",&st)<0) registro("[aviso] falta ur0:data/libshacccg.suprx\n");
    sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_START); sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK,SCE_TOUCH_SAMPLING_STATE_START);
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE); vglSetupRenderTargetScenesNum(1,(uint8_t)std::max(1,std::min(8,escenas))); /* mas escenas por cuadro en superficies (Momodora: ~10 ms menos de espera) */ vglInitExtended(0,PW,PH,8*1024*1024,SCE_GXM_MULTISAMPLE_NONE); vglWaitVblankStart(vsync?GL_TRUE:GL_FALSE);
    glViewport(0,0,PW,PH); glBase(); return true;
}
bool cuadro(Mando& m){
    SceCtrlData c{}; sceCtrlPeekBufferPositive(0,&c,1); uint32_t b=0;
    static const uint32_t t[][2]={{SCE_CTRL_UP,ARR},{SCE_CTRL_DOWN,ABA},{SCE_CTRL_LEFT,IZQ},{SCE_CTRL_RIGHT,DER},{SCE_CTRL_CROSS,CRUZ},{SCE_CTRL_CIRCLE,CIRC},{SCE_CTRL_SQUARE,CUAD},{SCE_CTRL_TRIANGLE,TRI},{SCE_CTRL_LTRIGGER,BOT_L},{SCE_CTRL_RTRIGGER,BOT_R},{SCE_CTRL_START,START},{SCE_CTRL_SELECT,SELECT}};
    for(auto& x:t) if(c.buttons&x[0]) b|=x[1];
    for(int p=0;p<2;p++) if(tactil&(1<<p)){ SceTouchData d{}; sceTouchPeek(p?SCE_TOUCH_PORT_BACK:SCE_TOUCH_PORT_FRONT,&d,1); for(unsigned i=0;i<d.reportNum;i++){ int x=d.report[i].x,y=d.report[i].y; if(p&&soloArriba&&(y<40||y>=420||x<120||x>=1800||(x>=820&&x<1100))) continue; b|=x<960?GAT_L:GAT_R; } }
    m.mb=0; if(!(tactil&1)){ SceTouchData d{}; sceTouchPeek(SCE_TOUCH_PORT_FRONT,&d,1); if(d.reportNum){ m.mx=d.report[0].x/2.f; m.my=d.report[0].y/2.f; m.mb=1; } }
    auto e=[](uint8_t v){ return (v-127.5f)/127.5f; }; m.lx=e(c.lx); m.ly=e(c.ly); m.rx=e(c.rx); m.ry=e(c.ry);
    m.pulsado=b&~m.b; m.b=b; return true;
}
void presentar(){ vglSwapBuffers(GL_FALSE); }
void sinEspera(){}
void cerrar(){ sceKernelExitProcess(0); }
static int arranca(SceSize,void* a){ (*(void(**)())a)(); return sceKernelExitDeleteThread(0); }
void hilo(void(*f)(),int n,int pila){ int t=sceKernelCreateThread("carga",arranca,0x10000100+8,pila,0,SCE_KERNEL_CPU_MASK_USER_0<<n,nullptr); if(t>=0) sceKernelStartThread(t,sizeof f,&f); }
void duerme(int ms){ sceKernelDelayThread(ms*1000); }
#ifdef PGO_GEN
}
// Vuelca las medidas del compilador a un solo archivo; en el PC: gcov-tool merge-stream
// gcov.h no viene en VitaSDK: se declaran las dos funciones de libgcov que se usan
struct gcov_info; extern "C" void __gcov_info_to_gcda(const gcov_info*,void(*)(const char*,void*),void(*)(const void*,unsigned,void*),void*(*)(unsigned,void*),void*); extern "C" void __gcov_filename_to_gcfn(const char*,void(*)(const void*,unsigned,void*),void*);
#include <cstdlib>
extern "C" const struct gcov_info* const __start_gcov_info[]; extern "C" const struct gcov_info* const __stop_gcov_info[];
static void pgoDatos(const void* d,unsigned n,void* f){ fwrite(d,1,n,(FILE*)f); }
static void pgoNombre(const char* n,void* f){ __gcov_filename_to_gcfn(n,pgoDatos,f); }
static void* pgoPide(unsigned n,void*){ return malloc(n); }
namespace plat {
void pgoVuelca(){ FILE* f=fopen(CARPETA "/pgo.bin","wb"); if(!f) return; for(auto* p=__start_gcov_info;p!=__stop_gcov_info;++p) __gcov_info_to_gcda(*p,pgoNombre,pgoDatos,pgoPide,f); fclose(f); registro("[pgo] medidas guardadas\n"); }
#endif
Senal::Senal(){ p=(void*)(intptr_t)sceKernelCreateSema("senal",0,0,8,nullptr); } void Senal::da(){ sceKernelSignalSema((SceUID)(intptr_t)p,1); } void Senal::espera(){ sceKernelWaitSema((SceUID)(intptr_t)p,1,nullptr); }
Cerrojo::Cerrojo(){ auto* w=(SceKernelLwMutexWork*)memalign(16,sizeof(SceKernelLwMutexWork)); sceKernelCreateLwMutex(w,"candado",2,0,nullptr); p=w; } void Cerrojo::lock(){ sceKernelLockLwMutex((SceKernelLwMutexWork*)p,1,nullptr); } void Cerrojo::unlock(){ sceKernelUnlockLwMutex((SceKernelLwMutexWork*)p,1); }
double segundos(){ return sceKernelGetProcessTimeWide()/1e6; }
static int hiloSon(SceSize,void*){ int p=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN,1024,48000,SCE_AUDIO_OUT_MODE_STEREO); if(p<0) return 0;
    static int16_t b[2][2048]; for(int i=0;;i^=1){ M(b[i],1024); sceAudioOutOutput(p,b[i]); } }
void sonido(void(*f)(int16_t*,int)){ M=f; int t=sceKernelCreateThread("sonido",hiloSon,0x10000100-20,0x10000,0,SCE_KERNEL_CPU_MASK_USER_1,nullptr); if(t>=0) sceKernelStartThread(t,0,nullptr); }
std::string recurso(const char* n){ return std::string("app0:")+n; }
std::string guardado(const char* n){ return std::string(CARPETA "/")+n; }
std::string partida(const char* n){ return guardado((std::string("partidas/")+n).c_str()); }
void carpeta(const std::string& r){ for(size_t i=1;i<=r.size();i++) if(i==r.size()||r[i]=='/'||r[i]=='\\') if(r[i-1]!=':'&&r[i-1]!='/') sceIoMkdir(r.substr(0,i).c_str(),0777); }
bool captura(const char* r){ static std::vector<uint8_t> o(PW*PH*3+54); presentar(); for(int i=0;i<4;i++) sceDisplayWaitVblankStart(); SceDisplayFrameBuf fb{}; fb.size=sizeof fb; if(sceDisplayGetFrameBuf(&fb,SCE_DISPLAY_SETBUF_NEXTFRAME)<0||!fb.base) return false; uint8_t c[54]={'B','M'}; auto u=[&](int i,uint32_t v){ memcpy(c+i,&v,4); }; u(2,(uint32_t)o.size()); u(10,54); u(14,40); u(18,PW); u(22,PH); c[26]=1; c[28]=24; memcpy(o.data(),c,54); for(int y=0;y<PH;y++) for(int x=0;x<PW;x++){ const uint8_t* q=(const uint8_t*)fb.base+((size_t)(PH-1-y)*fb.pitch+x)*4; uint8_t* z=&o[54+((size_t)y*PW+x)*3]; z[0]=q[2]; z[1]=q[1]; z[2]=q[0]; } SceUID h=sceIoOpen(guardado(r).c_str(),SCE_O_WRONLY|SCE_O_CREAT|SCE_O_TRUNC,0666); if(h<0) return false; sceIoWrite(h,o.data(),o.size()); sceIoClose(h); return true; }
}
// Abrir archivos desde dos hilos (sonido y juego): el candado de newlib para repartir los FILE esta vacio en este SDK y
// podian recibir el mismo. Se enlaza con --wrap=__sfp y el candado se pone aqui. Visto en otro port (VitaComun, RENDIMIENTO_60FPS).
static SceKernelLwMutexWork candF; static bool hayCandF=false;
__attribute__((constructor(101),used)) static void poneCandF(){ hayCandF=sceKernelCreateLwMutex(&candF,"rm_file",2,0,nullptr)>=0; }
extern "C" void* __real___sfp(void*);
extern "C" __attribute__((used)) void* __wrap___sfp(void* r){ if(!hayCandF) return __real___sfp(r); sceKernelLockLwMutex(&candF,1,nullptr); void* f=__real___sfp(r); sceKernelUnlockLwMutex(&candF,1); return f; }
