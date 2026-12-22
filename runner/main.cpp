// Runner: ejecuta el data.win original del usuario.
#include "vm.h"
#include "../comun/plat.h"
#include <algorithm>
#include <cstdlib>
using namespace plat; void presentaJuego(); void ponMando(const Mando&); void pasoTemporizadores();
int main(int n,char** v){ std::string ruta,e; int pasos=0,sala=0; const char* cap=nullptr;
#ifdef __vita__
    (void)n;(void)v; ruta=guardado("data.win");
#else
    if(n<2){ puts("uso: musgo data.win [--pasos N] [--sala N] [--captura f.bmp]"); return 2; } ruta=v[1]; for(int i=2;i+1<n;i+=2){ std::string o=v[i]; if(o=="--pasos") pasos=atoi(v[i+1]); if(o=="--sala") sala=atoi(v[i+1]); if(o=="--captura") cap=v[i+1]; }
#endif
    if(!iniciar("Runner")) return 1; double t=segundos(); if(!R.abrir(ruta,e)){ registro("[error] %s\n",e.c_str()); Mando m; for(int i=0;i<300&&cuadro(m);i++){ limpiar(.4f,.05f,.05f); presentar(); } cerrar(); return 1; } registro("[datos] abierto en %.2f s\n",segundos()-t);
    t=segundos(); R.globales(); registro("[vm] globales en %.2f s\n",segundos()-t); R.entrar(sala); Mando m; double tl=0; int64_t i0=R.instr;
    while(!R.fin&&cuadro(m)){ t=segundos(); ponMando(m); pasoTemporizadores(); R.paso(); tl+=segundos()-t; presentaJuego(); if(pasos&&R.pasos>=pasos){ if(cap) captura(cap); break; } presentar(); if(R.pasos%300==0){ registro("[CPU-bound?] sala %s, %d instancias, logica %.2f ms/paso, %lld instr/paso\n",R.S.n.c_str(),(int)R.insts.size(),tl*1000/300,(long long)((R.instr-i0)/300)); tl=0; i0=R.instr; } }
    std::vector<std::pair<int,std::string>> f; for(auto& x:R.falta) f.push_back({x.second,x.first}); std::sort(f.rbegin(),f.rend()); registro("[resumen] sala %d %s, %d instancias, %lld pasos, %d avisos distintos\n",R.sala,R.S.n.c_str(),(int)R.insts.size(),(long long)R.pasos,(int)f.size()); for(size_t i=0;i<f.size()&&i<60;i++) registro("  %6d  %s\n",f[i].first,f[i].second.c_str()); fflush(stdout); cerrar(); return 0; }
