// Atajos: versiones nativas de los scripts del juego que mas tiempo gastan. Cada una hace lo mismo que el original en el
// caso corriente; si ve algo raro devuelve false y se ejecuta el codigo original del juego. RM_SIN_ATAJOS=1 los apaga.
#include "vm.h"
#include "../comun/plat.h"
#include <cstdlib>
#include <cstring>
#define YO Obj* o=yo.obj(); if(!o) return false;
#define A(i) a[(i)*dir]
#define ID(x) static const int i_##x=R.id(#x)
static Val* m(Obj* o,int n){ int i=o->v.pos(n); return i<0?nullptr:&o->v.e[i].second; }
static inline bool und(const Val& v){ return v.t==T_IND||v.t==T_NDEF; } // "undefined" se guarda de las dos formas
static Val* mp(Obj* o,int n){ for(;o;o=o->proto.obj()) if(Val* v=m(o,n)) return v; return nullptr; } // tambien las static
#ifdef PERFIL
static bool nov(int l){ static std::map<int,int> v; if(v[l]++<2) plat::registro("[atajos] sin atajo, linea %d\n",l); return false; }
#define NOV nov(__LINE__)
#else
#define NOV false
#endif
static inline bool falso(Obj* o,int n){ Val* v=m(o,n); return v&&!v->si(); }
static inline void pon(Obj* o,int n,Val v){ o->v[n]=std::move(v); }
static Val nat(Fn f,Val* a,int n){ static Ctx c{Val(),Val(),0}; return f(c,a,n); }
// Datos globales de la libreria de controles (siempre el mismo objeto una vez creado)
static Val gG; static Obj* G(){ Val& g=gG; if(g.obj()) return g.obj(); auto q=R.codN.find("gml_Script___input_global"); if(q==R.codN.end()) return nullptr; std::vector<Val> z; g=R.correr(q->second,Val(),Val(),z); return g.obj(); }
static bool todo(const Val&,Val*,int,int,Val& r){ if(!gG.obj()) return false; r=gG; return true; }
static Obj* mandoN(Obj* g,const Val& n){ ID(__gamepads); Val* l=m(g,i___gamepads); if(!l||!l->arr()||!n.esNum()) return nullptr; auto& v=l->arr()->v; double i=n.num(); return i>=0&&i<v.size()?v[(size_t)i].obj():nullptr; }
static int idBoton(int b){ static int t[64]; static bool ya=false; if(!ya){ memset(t,-1,sizeof t); ya=true; } if(b<32760||b>=32824) return R.id(std::to_string(b)); int& i=t[b-32760]; if(i<0) i=R.id(std::to_string(b)); return i; }
static Obj* mapa(Obj* pad,int b){ ID(mapping_gm_to_raw); Val* t=m(pad,i_mapping_gm_to_raw); if(!t||!t->obj()) return nullptr; Val* q=m(t->obj(),idBoton(b)); return q?q->obj():nullptr; }
static bool boton(Obj* o,Val* a,int dir,int campo,Val& r){ ID(custom_mapping); Val* c=m(o,i_custom_mapping); if(!c||!c->si()||!A(0).esNum()) return false; Obj* q=mapa(o,(int)A(0).num()); if(!q){ r=Val(0); return true; } Val* v=m(q,campo); if(!v) return false; r=*v; return true; }
static bool held(const Val& yo,Val* a,int n,int dir,Val& r){ YO ID(held); return n>0&&boton(o,a,dir,i_held,r); }
static bool pressed(const Val& yo,Val* a,int n,int dir,Val& r){ YO ID(press); return n>0&&boton(o,a,dir,i_press,r); }
static bool valor(const Val& yo,Val* a,int n,int dir,Val& r){ YO ID(value); return n>0&&boton(o,a,dir,i_value,r); }
static bool conectado(const Val&,Val* a,int n,int dir,Val& r){ Obj* g=G(); ID(__gamepad_allowed); if(!g||n<1||!A(0).esNum()) return false; Val* p=m(g,i___gamepad_allowed); if(!p) return false; if(!p->si()||!mandoN(g,A(0))){ r=Val(false); return true; } Val z=A(0); static const Fn f=fns()["gamepad_is_connected"]; r=nat(f,&z,1); return true; }
static bool padVal(Val* a,int n,int dir,int campo,Val& r){ Obj* g=G(); ID(__window_focus); if(!g||n<2) return false; Val* f=m(g,i___window_focus); if(!f) return false; Obj* q=mandoN(g,A(0)); if(!f->si()||!q){ if(!A(0).esNum()) return false; r=Val(false); return true; } return boton(q,a+dir,dir,campo,r); }
static bool padCheck(const Val&,Val* a,int n,int dir,Val& r){ ID(held); return padVal(a,n,dir,i_held,r); }
static bool padValue(const Val&,Val* a,int n,int dir,Val& r){ ID(value); return padVal(a,n,dir,i_value,r); }
// Lectura de un boton o palanca del mando
static bool mapTick(const Val& yo,Val* a,int n,int dir,Val& r){ YO if(n<2) return NOV; ID(type); ID(raw); ID(held); ID(held_previous); ID(value); ID(press); ID(release); ID(__value_previous); ID(__value_delta); ID(__global); ID(__window_focus); ID(limited_range); ID(extended_range); ID(reverse); ID(clamp_negative); ID(clamp_positive); ID(invert); ID(scale);
    Val *t=m(o,i_type),*w=m(o,i_raw),*h=m(o,i_held),*v=m(o,i_value),*ant=m(o,i___value_previous),*esc=m(o,i_scale); if(!t||!w||!h||!v||!ant||!esc||!t->esNum()||!w->esNum()) return NOV; int k=(int)t->num(); if(k!=0&&k!=1) return NOV;
    Val* gl=mp(o,i___global); if(!gl||!gl->obj()) return NOV; Val* f=m(gl->obj(),i___window_focus); if(!f) return NOV; for(int c:{i_limited_range,i_extended_range,i_reverse,i_clamp_negative,i_clamp_positive,i_invert,i_held_previous,i_press,i_release,i___value_delta}) if(!m(o,c)) return NOV;
    bool hp=h->si(); *m(o,i_held_previous)=*h; double prev=0; bool hayPrev=!und(*ant); if(hayPrev){ prev=v->num(); *ant=*v; } *v=Val(0); *h=Val(false); *m(o,i_press)=Val(false); *m(o,i_release)=Val(false); r=Val(); if(!A(1).si()) return true;
    bool ho=false; if(f->si()){ Val z[2]={A(0),*w}; static const Fn f0=fns()["gamepad_button_check"],f1=fns()["gamepad_axis_value"]; double x=nat(k==0?f0:f1,z,2).num(); auto si=[&](int c){ return m(o,c)->si(); };
        if(si(i_limited_range)) x=2*x-1; if(si(i_extended_range)) x=0.5+0.5*x; if(si(i_reverse)) x=-x; if(si(i_clamp_negative)) x=std::max(-1.,std::min(0.,x)); if(si(i_clamp_positive)) x=std::max(0.,std::min(1.,x)); if(si(i_invert)) x=1-x; x=std::max(-1.,std::min(1.,256/esc->num()*x));
        *v=Val(x); if(!hayPrev){ *ant=Val(x); prev=x; } *m(o,i___value_delta)=Val(x-prev); ho=std::fabs(x)>0.2; *h=Val(ho); }
    if(hp!=ho) *m(o,ho?i_press:i_release)=Val(true); return true; }
// Una accion del juego (saltar, disparar...): borrar el paso anterior
static bool limpia(const Val& yo,Val*,int,int,Val& r){ YO ID(value); ID(raw); ID(raw_analogue); ID(previous_value); ID(previous_raw_analogue); ID(press); ID(held); ID(release); ID(double_press); ID(double_release); ID(long_press); ID(long_release); ID(__quick_press); ID(__toggle_prev_value); ID(__toggle_value);
    Val *v=m(o,i_value),*w=m(o,i_raw_analogue),*t=m(o,i___toggle_value); if(!v||!w||!t) return NOV; Val a=*v,b=*w,c=*t; pon(o,i_previous_value,a); pon(o,i_previous_raw_analogue,b); pon(o,i_value,Val(0)); pon(o,i_raw,Val(0)); for(int c_:{i_press,i_held,i_release,i_double_press,i_double_release,i_long_press,i_long_release,i___quick_press}) pon(o,c_,Val(false)); pon(o,i___toggle_prev_value,c); pon(o,i___toggle_value,Val(0)); r=Val(); return true; }
// ... y su turno, solo cuando no esta pulsada ni acaba de soltarse (casi siempre)
static bool accion(const Val& yo,Val* a,int n,int dir,Val& r){ YO if(n<2) return NOV; ID(value); ID(raw_analogue); ID(previous_raw_analogue); ID(held); ID(previous_held); ID(long_held); ID(double_held); ID(__global); ID(__toggle_momentary_state); ID(__cooldown_state); ID(__toggle_value); ID(__group_inactive); ID(__consumed); ID(__inactive); ID(__raw_history_array);
    for(int c:{i_held,i_previous_held,i_long_held,i_double_held}) if(!falso(o,c)) return NOV; Val *v=m(o,i_value),*an=m(o,i_raw_analogue),*pa=m(o,i_previous_raw_analogue),*gi=m(o,i___group_inactive),*co=m(o,i___consumed),*in=m(o,i___inactive),*gl=mp(o,i___global); if(!v||!an||!pa||!gi||!co||!in||!gl||!gl->obj()||!v->esNum()||!an->esNum()||!pa->esNum()||v->num()>0) return NOV;
    Obj* g=gl->obj(); if(!falso(g,i___toggle_momentary_state)||!falso(g,i___cooldown_state)) return NOV; bool ina=gi->si()||co->si()||!A(1).si(),nueva=ina&&!in->si(); if(!nueva){ if(an->si()) return NOV; nueva=an->num()!=pa->num(); }
    Val x=*v; *in=Val(ina); pon(o,i___toggle_value,x); if(nueva) pon(o,i___raw_history_array,hacerArr({0,0,0,0})); r=Val(); return true; }
// Pregunta del juego: "¿esta pulsado tal boton?"
static bool pregunta(Val* a,int n,int dir,int campo,int modo,Val& r){ if(n<1||A(0).t!=T_STR) return NOV; int j=0; if(n>1&&!und(A(1))){ if(!A(1).esNum()) return NOV; j=(int)A(1).num(); } if(n>2&&!und(A(2))&&!(A(2).esNum()&&A(2).num()<=0)) return NOV; Obj* g=G(); if(!g||j<0||j>=4) return NOV;
    ID(__players); ID(__verb_state_dict); ID(__inactive); ID(__cleared); Val* p=m(g,i___players); if(!p||!p->arr()||j>=(int)p->arr()->v.size()) return NOV; Obj* q=p->arr()->v[j].obj(); if(!q) return NOV; Val* d=m(q,i___verb_state_dict); if(!d||!d->obj()) return NOV; Val* s=m(d->obj(),R.id(A(0).s())); if(!s||!s->obj()) return NOV;
    if(modo!=2){ Val* i=m(s->obj(),i___inactive); if(!i) return NOV; if(i->si()){ r=Val(false); return true; } } if(modo){ Val* c=m(g,i___cleared); if(!c) return NOV; if(c->si()){ r=Val(false); return true; } } Val* v=m(s->obj(),campo); if(!v) return NOV; r=*v; return true; }
static bool check(const Val&,Val* a,int n,int dir,Val& r){ ID(held); return pregunta(a,n,dir,i_held,0,r); }
static bool checkP(const Val&,Val* a,int n,int dir,Val& r){ ID(press); return pregunta(a,n,dir,i_press,1,r); }
static bool checkR(const Val&,Val* a,int n,int dir,Val& r){ ID(release); return pregunta(a,n,dir,i_release,2,r); }
// Reparte los botones del mando entre las acciones del jugador. Solo escribe el resultado al final de cada accion, asi que
// se puede abandonar a medias: el codigo original lo vuelve a calcular entero.
static bool fuentes(const Val& yo,Val*,int,int,Val& r){ YO Obj* g=G(); if(!g) return NOV;
    ID(__profile_name); ID(__profiles_dict); ID(__source_mode); ID(__basic_verb_array); ID(__verb_state_dict); ID(__source_array); ID(__virtual_value); ID(__virtual_raw_value); ID(__virtual_analogue); ID(force_value); ID(force_analogue); ID(__source); ID(__gamepad); ID(type); ID(value); ID(raw); ID(raw_analogue); ID(analogue); ID(min_threshold); ID(max_threshold); ID(__threshold_min); ID(__threshold_max); ID(axis_negative); ID(__axis_threshold_get); ID(mini); ID(maxi); ID(held);
    auto nd=[](Val* v){ return v&&und(*v); }; Val *pn=m(o,i___profile_name),*pd=m(o,i___profiles_dict),*sm=m(g,i___source_mode),*lv=m(g,i___basic_verb_array),*vd=m(o,i___verb_state_dict),*so=m(o,i___source_array); if(!pn||pn->t!=T_STR||!pd||!pd->obj()||!sm||!sm->esNum()||sm->num()==4||!lv||!lv->arr()||!vd||!vd->obj()||!so||!so->arr()) return NOV;
    Val* pf=m(pd->obj(),R.id(pn->s())); if(!pf||!pf->obj()) return NOV; r=Val(); for(auto& s:so->arr()->v){ Val* t=s.obj()?m(s.obj(),i___source):nullptr; if(!t||!t->esNum()||t->num()!=2) return NOV; }
    std::vector<Val>& L=lv->arr()->v; for(size_t k=0;k<L.size();k++){ if(L[k].t!=T_STR) return NOV; int nv=R.id(L[k].s()); Val* q=m(vd->obj(),nv); if(!q||!q->obj()) return NOV; Obj* e=q->obj(); for(int c:{i___virtual_value,i___virtual_raw_value,i___virtual_analogue,i_force_value,i_force_analogue}) if(!nd(m(e,c))) return NOV;
        double val=0,raw=0,mi=0,ma=1; bool ana=false,rana=false; for(auto& s:so->arr()->v){ Val* gp=m(s.obj(),i___gamepad); if(!gp) return NOV; Val z,c; if(!conectado(yo,gp,1,1,c)) return NOV; if(!c.si()) continue; Val* al=m(pf->obj(),nv); if(!al||!al->arr()||al->arr()->v.size()<2) return NOV;
            for(int i=0;i<2;i++){ Obj* b=al->arr()->v[i].obj(); if(!b) return NOV; Val *t=m(b,i_type),*bv=m(b,i_value); if(!t) return NOV; if(und(*t)) continue; if(t->t!=T_STR||!bv||!bv->esNum()) return NOV; Val p[2]={*gp,*bv};
                if(t->s()=="gamepad button"){ if(!padVal(p,2,1,i_held,z)) return NOV; if(z.si()){ val=1; raw=1; ana=rana=false; } }
                else if(t->s()=="gamepad axis"){ if(!padVal(p,2,1,i_value,z)) return NOV; double fr=z.num(); Val *t0=m(b,i___threshold_min),*t1=m(b,i___threshold_max),*neg=m(b,i_axis_negative); if(!t0||!t1||!neg) return NOV; double a0,a1;
                    if(und(*t0)||und(*t1)){ Val f; for(Obj* x=o;x;x=x->proto.obj()) if(Val* w=m(x,i___axis_threshold_get)){ f=*w; break; } if(!f.obj()) return NOV; std::vector<Val> ar{*bv}; Val th=R.llamar(f,yo,yo,ar); if(!th.obj()) return NOV; Val *x0=m(th.obj(),i_mini),*x1=m(th.obj(),i_maxi); if(!x0||!x1) return NOV; a0=x0->num(); a1=x1->num(); }
                    else { a0=t0->num(); a1=t1->num(); }
                    if(neg->si()) fr=-fr; double fv=std::max(0.,std::min(1.,(fr-a0)/(a1-a0))); if(fr>raw){ raw=fr; rana=true; mi=a0; ma=a1; } if(fv>val){ val=fv; ana=true; } }
                else return NOV; } }
        pon(e,i_value,Val(val)); pon(e,i_raw,Val(raw)); pon(e,i_raw_analogue,Val(rana)); pon(e,i_analogue,Val(ana)); pon(e,i_min_threshold,Val(mi)); pon(e,i_max_threshold,Val(ma)); }
    return true; }
bool atajoMuros(const Val& yo,Val* a,int n,int dir,Val& r); // dib.cpp
void ponAtajos(){ R.ataj.assign(R.D.cod.size(),nullptr); if(getenv("RM_SIN_ATAJOS")) return; int h=0; static const struct{ const char* n; Atajo f; } T[]={
    {"gml_Script_anon___input_class_gamepad_gml_GlobalScript___input_class_gamepad_3569_",held},{"gml_Script_anon___input_class_gamepad_gml_GlobalScript___input_class_gamepad_3858_",pressed},{"gml_Script_anon___input_class_gamepad_gml_GlobalScript___input_class_gamepad_4456_",valor},
    {"gml_Script_anon___input_class_gamepad_mapping_gml_GlobalScript___input_class_gamepad_mapping_1360_",mapTick},{"gml_Script_anon___input_class_verb_state_gml_GlobalScript___input_class_verb_state_1704_",limpia},{"gml_Script_anon___input_class_verb_state_gml_GlobalScript___input_class_verb_state_2316_",accion},
    {"gml_Script_input_gamepad_is_connected",conectado},{"gml_Script_input_gamepad_check",padCheck},{"gml_Script_input_gamepad_value",padValue},{"gml_Script___input_global",todo},{"gml_Script_input_check",check},{"gml_Script_input_check_pressed",checkP},{"gml_Script_input_check_released",checkR},{"gml_Script___input_player_tick_sources",fuentes},{"gml_Script_tplace_meeting_walls_precise",atajoMuros}};
    for(auto& t:T){ size_t l=strlen(t.n); bool pre=t.n[l-1]=='_'; for(size_t i=0;i<R.D.cod.size();i++){ const std::string& c=R.D.cod[i].n; if(pre?c.compare(0,l,t.n)==0:c==t.n){ R.ataj[i]=t.f; h++; break; } } }
    plat::registro("[atajos] %d de %d\n",h,(int)(sizeof T/sizeof*T)); }

// RM_COMPARA=1: cada llamada se hace de las dos formas desde el mismo estado y se comparan el resultado y lo escrito.
static bool igual(const Val& a,const Val& b,int p=0){ if(und(a)&&und(b)) return true; if(a.esNum()&&b.esNum()) return a.num()==b.num()||(a.num()!=a.num()&&b.num()!=b.num()); if(a.t!=b.t) return false; if(a.t==T_STR) return a.s()==b.s(); if(a.arr()){ auto &x=a.arr()->v,&y=b.arr()->v; if(x.size()!=y.size()) return false; if(p<4) for(size_t i=0;i<x.size();i++) if(!igual(x[i],y[i],p+1)) return false; return true; } return a.i==b.i; }
static bool comparando=false; static int salta=-1; static std::map<int,int64_t> bienC,cedeC; static int64_t malC=0;
static bool compara(int cod,Atajo f,const Val& yo,Val* a,int n,int dir,Val& r){ if(f==todo) return f(yo,a,n,dir,r); if(comparando) return false; if(salta==cod){ salta=-1; return false; } std::vector<Obj*> os; if(yo.obj()) os.push_back(yo.obj()); if(G()&&G()!=yo.obj()) os.push_back(G()); if(f==fuentes) if(Val* d=m(yo.obj(),R.id("__verb_state_dict"))) if(d->obj()) for(auto& e:d->obj()->v.e) if(e.second.obj()) os.push_back(e.second.obj());
    std::vector<Tabla> antes,luego; for(Obj* o:os) antes.push_back(o->v); std::vector<Val> ar; for(int i=0;i<n;i++) ar.push_back(a[i*dir]); Val rn; bool hecho; { struct Q{ Q(){ comparando=true; } ~Q(){ comparando=false; } } q; hecho=f(yo,ar.data(),n,1,rn); } for(Obj* o:os) luego.push_back(o->v); for(size_t i=0;i<os.size();i++) os[i]->v=antes[i];
    salta=cod; r=R.corre(cod,yo,Val(),ar.data(),n,1); if(!hecho){ cedeC[cod]++; return true; } std::string e; if(!igual(rn,r)) e="resultado "+rn.str()+" / "+r.str(); for(size_t i=0;i<os.size();i++){ auto &x=luego[i],&y=os[i]->v; if(x.size()!=y.size()) e+=" tamano"; for(auto& z:y.e){ auto w=x.find(z.first); if(w==x.end()||!igual(w->second,z.second)) e+=" "+R.nombre[z.first]+"="+(w==x.end()?"falta":w->second.str().substr(0,40))+"/"+z.second.str().substr(0,40); } }
    if(e.empty()) bienC[cod]++; else if(malC++<20) plat::registro("[compara] DISTINTO %s:%s\n",R.D.cod[cod].n.substr(0,90).c_str(),e.c_str()); return true; }
void finCompara(){ if(!getenv("RM_COMPARA")) return; for(size_t i=0;i<R.ataj.size();i++) if(R.ataj[i]) plat::registro("[compara] %-80.80s iguales %lld cede %lld\n",R.D.cod[i].n.c_str(),(long long)bienC[(int)i],(long long)cedeC[(int)i]); plat::registro("[compara] distintas %lld\n",(long long)malC); }
bool atajo(int cod,const Val& yo,Val* a,int n,int dir,Val& r){ static const bool cmp=getenv("RM_COMPARA"); return cmp?compara(cod,R.ataj[cod],yo,a,n,dir,r):R.ataj[cod](yo,a,n,dir,r); }
// Huella de todo el estado del juego, para comprobar que con atajos y sin ellos pasa exactamente lo mismo (RM_HUELLA=pasos)
#include <unordered_set>
static uint64_t rev(uint64_t h){ h^=h>>31; h*=0x9E3779B97F4A7C15ull; return h^h>>29; }
static std::unordered_set<const Base*> visto;
static uint64_t hv(const Val& v,int p);
static uint64_t ho(Obj* o,int p){ if(!visto.insert(o).second||p>60) return 7; uint64_t h=0; for(auto& e:o->v.e) h+=rev(R.nombre[e.first].size()*31+e.first+hv(e.second,p+1)*3); return h; }
static uint64_t hv(const Val& v,int p){ if(v.t==T_IND||v.t==T_NDEF) return 1; if(v.t<=T_BOOL){ double d=v.num(); if(d==0) d=0; uint64_t u; memcpy(&u,&d,8); return rev(u+5); } if(v.t==T_STR) return rev(std::hash<std::string>()(v.s())); if(v.arr()){ if(!visto.insert(v.b).second) return 9; uint64_t h=11; for(auto& e:v.arr()->v) h=rev(h*3+hv(e,p+1)); return h; } if(v.obj()&&!v.obj()->esInst) return ho(v.obj(),p); return 13; }
void huella(){ static const int cada=getenv("RM_HUELLA")?atoi(getenv("RM_HUELLA")):0; static const int desde=getenv("RM_HUELLA_DESDE")?atoi(getenv("RM_HUELLA_DESDE")):0; if(!cada||R.pasos%cada||R.pasos<desde) return; visto.clear(); G(); uint64_t c=gG.obj()?ho(gG.obj(),0):0,g=ho(R.global.obj(),0),i=0; int n=0; std::map<int,uint64_t> po;
    for(auto& v:R.insts) if(Inst* q=aInst(v.obj())){ if(!q->viva) continue; n++; double z[]={(double)q->id,q->x,q->y,q->hs,q->vs,q->img,q->ang,q->ex,q->ey,q->alfa,(double)q->spr}; uint64_t h=17; for(double d:z) h=rev(h*3+hv(Val(d),0)); h+=ho(q,0); i+=h; po[q->o]+=h; }
    std::string s; if(getenv("RM_HUELLA_OBJ")) for(auto& k:po){ char b[96]; snprintf(b,96," %s:%x",R.D.obj[k.first].n.c_str(),(unsigned)k.second); s+=b; }
    if(getenv("RM_HUELLA_OBJ")) if(Obj* q=gG.obj()) for(auto& e:q->v.e){ visto.clear(); char b[128]; snprintf(b,128," %s=%x",R.nombre[e.first].c_str(),(unsigned)hv(e.second,0)); s+=b; }
    fprintf(stderr,"[huella] %d sala %d n %d controles %llx global %llx objetos %llx%s\n",(int)R.pasos,R.sala,n,(unsigned long long)c,(unsigned long long)g,(unsigned long long)i,s.c_str()); }
