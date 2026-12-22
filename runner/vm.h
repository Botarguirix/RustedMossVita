// VM de GameMaker 2.3+ (bytecode 17): structs, metodos, static y excepciones.
#pragma once
#include "datos.h"
#include <cmath>
#include <functional>
#include <unordered_map>
struct Base{ int rc=0; virtual ~Base(){} };
struct Str:Base{ std::string s; }; struct Val; struct Arr; struct Obj;
enum Tipo:uint8_t{ T_IND,T_REAL,T_INT,T_BOOL,T_NULO,T_FUN,T_STR,T_ARR,T_OBJ };
struct Val{ Tipo t=T_IND; union{ double d; int64_t i; Base* b; };
    Val():i(0){} Val(double x):t(T_REAL),d(x){} Val(int x):t(T_REAL),d(x){} Val(bool x):t(T_BOOL),i(x){} Val(const std::string& s):t(T_STR){ auto* p=new Str; p->s=s; b=p; p->rc=1; } Val(const char* s):Val(std::string(s)){}
    Val(Tipo k,Base* p):t(k),b(p){ p->rc++; } static Val ent(int64_t x){ Val v; v.t=T_INT; v.i=x; return v; } static Val fun(int x){ Val v; v.t=T_FUN; v.i=x; return v; }
    Val(const Val& o):t(o.t),i(o.i){ if(t>=T_STR) b->rc++; } Val(Val&& o) noexcept:t(o.t),i(o.i){ o.t=T_IND; o.i=0; }
    Val& operator=(Val o) noexcept{ std::swap(t,o.t); std::swap(i,o.i); return *this; } ~Val(){ if(t>=T_STR&&--b->rc==0) delete b; }
    double num() const; bool si() const{ return t==T_OBJ||t==T_ARR||t==T_FUN?true:num()>0.5; } std::string str() const; const std::string& s() const{ static const std::string v; return t==T_STR?((Str*)b)->s:v; } Arr* arr() const{ return t==T_ARR?(Arr*)b:nullptr; } Obj* obj() const{ return t==T_OBJ?(Obj*)b:nullptr; } bool esNum() const{ return t>=T_REAL&&t<=T_BOOL; } };
struct Arr:Base{ std::vector<Val> v; };
struct Obj:Base{ std::unordered_map<int,Val> v; Val proto; int cod=-1,bif=-1; bool metodo=false; Val yo; int clase=-1; };
struct Inst:Obj{ int id=0,o=-1; double x=0,y=0,xp=0,yp=0,xs=0,ys=0,hs=0,vs=0,img=0,vimg=1,ex=1,ey=1,ang=0,alfa=1,prof=0,grav=0,dirg=270,fric=0; uint32_t col=0xffffff; int spr=-1,mask=-1,capa=-1; bool vis=true,sol=false,pers=false,viva=true,activa=true; int alarma[12]; int cam=-1,cfin=0; double cpos=0,cvel=0,cox=0,coy=0; };
struct Excep{ Val v; };
struct Ctx{ Val yo,otro; std::vector<Val>* arg; int cod; };
typedef Val(*Fn)(Ctx&,Val*,int);
struct Runner{
    Datos D; std::unordered_map<std::string,int> nom; std::vector<std::string> nombre; std::vector<int> varN; std::vector<Fn> bif; std::vector<int> funCod; std::vector<Val> estat; std::vector<char> estatOk; std::unordered_map<std::string,int> codN,funN,scrN;
    Val global; std::vector<Val> insts; std::unordered_map<int,Inst*> porId; std::vector<std::vector<int>> hijos; int sigId=100000,sala=-1,irA=-1; SalaD S; double fps=60; int64_t pasos=0,instr=0; bool fin=false; int codAct=-1; bool reinicia=false; std::map<int,std::pair<int,int>> medidas; int evTipo=0,evSub=0,evObj=-1; std::map<std::string,int> falta;
    int id(const std::string& s){ auto r=nom.emplace(s,(int)nombre.size()); if(r.second) nombre.push_back(s); return r.first->second; }
    bool abrir(const std::string& ruta,std::string& e); void globales(); void entrar(int sala); void paso(); void dibujar();
    Val correr(int cod,Val yo,Val otro,std::vector<Val>& a); Val llamar(const Val& f,Val yo,Val otro,std::vector<Val>& a); Val nuevo(const Val& f,Ctx& c,std::vector<Val>& a);
    Obj* destino(const Val& v,Ctx& c); Val leer(Obj* o,int n,bool bi); void poner(Obj* o,int n,const Val& v,bool bi); bool leerInt(Obj* o,int n,int ix,Val& r); bool ponerInt(Obj* o,int n,int ix,const Val& v);
    Inst* crear(int o,double x,double y,int prof,int id=0,const InstD* d=nullptr); void destruir(Inst* i,bool ev=true); bool evento(Inst* i,int t,int s,int desde=-1); bool es(int o,int padre) const; std::vector<Inst*> de(const Val& v,Ctx& c);
};
extern Runner R; void registrar(); Val hacerArr(std::vector<Val> v={}); [[noreturn]] void lanzar(const std::string& s);
extern std::map<std::string,Fn>& fns();
struct FuenteS{ int spr; std::vector<int> ch; int sep; bool prop=false; }; extern std::map<int,FuenteS> fuentesS;
