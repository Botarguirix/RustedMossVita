// VM de GameMaker 2.3+ (bytecode 17): structs, metodos, static y excepciones.
#pragma once
#include "datos.h"
#include <cmath>
#include <functional>
#include <unordered_map>
struct Base{ int rc=0; uint32_t ix=0; uint8_t caja=0; virtual ~Base(){} };
struct Str:Base{ std::string s; }; struct Val; struct Arr; struct Obj;
enum Tipo:uint8_t{ T_IND,T_REAL,T_INT,T_BOOL,T_NULO,T_NDEF,T_FUN,T_STR,T_ARR,T_OBJ };
struct Val{ Tipo t=T_IND; union{ double d; int64_t i; Base* b; };
    Val():i(0){} Val(double x):t(T_REAL),d(x){} Val(int x):t(T_REAL),d(x){} Val(bool x):t(T_BOOL),i(x){} Val(const std::string& s):t(T_STR){ auto* p=new Str; p->s=s; b=p; p->rc=1; } Val(const char* s):Val(std::string(s)){}
    Val(Tipo k,Base* p):t(k),b(p){ p->rc++; } static Val ent(int64_t x){ Val v; v.t=T_INT; v.i=x; return v; } static Val fun(int x){ Val v; v.t=T_FUN; v.i=x; return v; }
    Val(const Val& o):t(o.t),i(o.i){ if(t>=T_STR) b->rc++; } Val(Val&& o) noexcept:t(o.t),i(o.i){ o.t=T_IND; o.i=0; }
    Val& operator=(Val o) noexcept{ std::swap(t,o.t); std::swap(i,o.i); return *this; } ~Val(){ if(t>=T_STR&&--b->rc==0) delete b; }
    double num() const; bool si() const{ return t==T_OBJ||t==T_ARR||t==T_FUN?true:num()>0.5; } std::string str() const; const std::string& s() const{ static const std::string v; return t==T_STR?((Str*)b)->s:v; } Arr* arr() const{ return t==T_ARR?(Arr*)b:nullptr; } Obj* obj() const{ return t==T_OBJ?(Obj*)b:nullptr; } bool esNum() const{ return t>=T_REAL&&t<=T_BOOL; } };
struct Arr:Base{ std::vector<Val> v; int64_t dueno=0; /* quien puede escribirla sin copiarla */ Arr(); ~Arr(); };
// Variables de un objeto: lista en orden de llegada, con indice cuando crece. "pista" recuerda la posicion en cada instruccion.
struct Tabla{ typedef std::pair<int,Val> P; std::vector<P> e; std::vector<uint16_t> h;
    int pos(int n) const{ if(h.empty()){ for(size_t i=0;i<e.size();i++) if(e[i].first==n) return (int)i; return -1; } size_t m=h.size()-1,q=(uint32_t)n*2654435769u>>7&m; while(h[q]!=0xffff){ if(e[h[q]].first==n) return h[q]; q=(q+1)&m; } return -1; }
    void indexa(){ if(e.size()<=8){ h.clear(); return; } size_t m=32; while(m<e.size()*2+2) m*=2; h.assign(m,0xffff); for(size_t i=0;i<e.size();i++){ size_t q=(uint32_t)e[i].first*2654435769u>>7&(m-1); while(h[q]!=0xffff) q=(q+1)&(m-1); h[q]=(uint16_t)i; } }
    Val* busca(int n,uint16_t& pista){ if(pista<e.size()&&e[pista].first==n) return &e[pista].second; int i=pos(n); if(i<0) return nullptr; pista=(uint16_t)i; return &e[i].second; }
    Val& operator[](int n){ int i=pos(n); if(i>=0) return e[i].second; e.emplace_back(n,Val()); if(e.size()>8){ if(h.size()<e.size()*2) indexa(); else { size_t m=h.size()-1,q=(uint32_t)n*2654435769u>>7&m; while(h[q]!=0xffff) q=(q+1)&m; h[q]=(uint16_t)(e.size()-1); } } return e.back().second; }
    P* begin(){ return e.data(); } P* end(){ return e.data()+e.size(); } P* find(int n){ int i=pos(n); return i<0?end():&e[i]; } size_t count(int n) const{ return pos(n)>=0; } size_t size() const{ return e.size(); } bool empty() const{ return e.empty(); } void clear(){ e.clear(); h.clear(); }
    size_t erase(int n){ int i=pos(n); if(i<0) return 0; Val v=std::move(e[i].second); e.erase(e.begin()+i); indexa(); return 1; } };
struct Obj:Base{ Tabla v; Val proto; int cod=-1,bif=-1; bool metodo=false,esInst=false; Val yo; int clase=-1; Obj(); ~Obj(); };
struct Inst:Obj{ int id=0,o=-1; double x=0,y=0,xp=0,yp=0,xs=0,ys=0,hs=0,vs=0,img=0,vimg=1,ex=1,ey=1,ang=0,alfa=1,prof=0,grav=0,dirg=270,fric=0; uint32_t col=0xffffff; int spr=-1,mask=-1,capa=-1; bool vis=true,sol=false,pers=false,viva=true,activa=true; int alarma[12]; int cam=-1,cfin=0; double cpos=0,cvel=0,cox=0,coy=0; Inst(){ esInst=true; } };
inline Inst* aInst(Obj* o){ return o&&o->esInst?static_cast<Inst*>(o):nullptr; }
struct Excep{ Val v; };
struct Ctx{ Val yo,otro; int cod; };
typedef Val(*Fn)(Ctx&,Val*,int); typedef bool(*Atajo)(const Val& yo,Val* a,int n,int dir,Val& r); extern double gPausa; /* ms de pausa de impacto pedida por el juego */ void ponAtajos(); bool atajo(int cod,const Val& yo,Val* a,int n,int dir,Val& r); void finCompara(); void huella();
struct Runner{
    Datos D; std::unordered_map<std::string,int> nom; std::vector<std::string> nombre; std::vector<int> varN; std::vector<Fn> bif; std::vector<int> funCod; std::vector<Val> estat; std::vector<char> estatOk; std::unordered_map<std::string,int> codN,funN,scrN;
    Val global; std::vector<Val> insts; std::unordered_map<int,Inst*> porId; std::vector<std::vector<int>> hijos; int sigId=100000,sala=-1,irA=-1; SalaD S; double fps=60; int64_t pasos=0,instr=0; double msSala=0; /* lo que tardo el ultimo cambio de sala */ bool fin=false; int codAct=-1; bool reinicia=false; std::map<int,std::pair<int,int>> medidas; int evTipo=0,evSub=0,evObj=-1; std::map<std::string,int> falta;
    int id(const std::string& s){ auto q=nom.find(s); if(q!=nom.end()) return q->second; /* emplace reservaba memoria aunque el nombre ya estuviera */ int n=(int)nombre.size(); nom.emplace(s,n); nombre.push_back(s); return n; }
    bool abrir(const std::string& ruta,std::string& e); void globales(); void entrar(int sala); void paso(); void dibujar();
    Val correr(int cod,const Val& yo,const Val& otro,std::vector<Val>& a){ return corre(cod,yo,otro,a.data(),(int)a.size(),1); } Val corre(int cod,const Val& yo,const Val& otro,Val* a,int n,int dir); Val llamar(const Val& f,Val yo,Val otro,std::vector<Val>& a); Val nuevo(const Val& f,Ctx& c,std::vector<Val>& a);
    Obj* destino(const Val& v,Ctx& c); Val leer(Obj* o,int n,bool bi); void poner(Obj* o,int n,const Val& v,bool bi); bool leerInt(Obj* o,int n,int ix,Val& r); bool ponerInt(Obj* o,int n,int ix,const Val& v);
    Inst* crear(int o,double x,double y,int prof,int id=0,const InstD* d=nullptr); void destruir(Inst* i,bool ev=true); bool evento(Inst* i,int t,int s,int desde=-1); bool cambia(int cod); std::vector<signed char> cambiaM; std::vector<Atajo> ataj; bool es(int o,int p) const{ return o==p||(o>=0&&p>=0&&(anc[(size_t)o*ancW+(p>>5)]>>(p&31)&1)); } std::vector<uint32_t> anc; int ancW=0; std::vector<std::vector<Inst*>> porObj; void purga(); void recoge(); int evIx(int t,int s) const{ return t>=0&&t<16&&s>=0&&s<256?evN[t][s]:-1; } int16_t evN[16][256]; int nEv=0; struct EvT{ int16_t due; int cod; }; std::vector<EvT> evT; bool tieneEv(int o,int e) const{ return e>=0&&evT[(size_t)o*nEv+e].due>=0; } int fnDe(int n); int fnNativa(int n); std::vector<int> fnN; std::vector<Inst*> de(const Val& v,Ctx& c);
};
extern Runner R; void registrar(); Val hacerArr(std::vector<Val> v={}); [[noreturn]] void lanzar(const std::string& s);
extern std::map<std::string,Fn>& fns();
struct FuenteS{ int spr; std::vector<int> ch; int sep; bool prop=false; }; extern std::map<int,FuenteS> fuentesS;
