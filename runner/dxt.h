// Compresor DXT5 pequeno para las paginas de texturas (4 veces menos memoria). Corre en la consola una sola vez y se guarda.
#pragma once
#include <cstdint>
#include <cstring>
#include <algorithm>
namespace dxt {
inline int q5(int v){ return (v*31+127)/255; } inline int q6(int v){ return (v*63+127)/255; }
inline void abre(uint16_t c,int* o){ int r=c>>11,g=c>>5&63,b=c&31; o[0]=r<<3|r>>2; o[1]=g<<2|g>>4; o[2]=b<<3|b>>2; }
inline uint16_t junta(const int* c){ return (uint16_t)(q5(c[0])<<11|q6(c[1])<<5|q5(c[2])); }
inline int dist(const int* a,const uint8_t* b){ int r=a[0]-b[0],g=a[1]-b[1],z=a[2]-b[2]; return r*r+g*g+z*z; }
// error total con dos extremos; deja los indices
inline int prueba(uint16_t a,uint16_t b,const uint8_t (*p)[4],const int* w,int n,uint8_t* ix,int tope){ int c[4][3]; abre(a,c[0]); abre(b,c[1]); for(int i=0;i<3;i++){ c[2][i]=(2*c[0][i]+c[1][i])/3; c[3][i]=(c[0][i]+2*c[1][i])/3; } int e=0; for(int i=0;i<n;i++){ int m=1<<30,k=0; for(int j=0;j<4;j++){ int d=dist(c[j],p[i]); if(d<m){ m=d; k=j; } } ix[i]=(uint8_t)k; e+=m*w[i]; if(e>=tope) return e; } return e; }
inline void bloque(const uint8_t px[16][4],uint8_t* o){
    int amin=255,amax=0,imin=255,imax=0; bool ext=false; for(int i=0;i<16;i++){ int a=px[i][3]; amin=std::min(amin,a); amax=std::max(amax,a); if(a==0||a==255) ext=true; else { imin=std::min(imin,a); imax=std::max(imax,a); } }
    if(amax==0){ memset(o,0,16); return; }
    int al[8]; uint64_t ab=0; if(ext){ if(imin>imax) imin=imax=128; if(imin>imax) std::swap(imin,imax); o[0]=(uint8_t)imin; o[1]=(uint8_t)imax; al[0]=imin; al[1]=imax; for(int i=1;i<5;i++) al[i+1]=((5-i)*imin+i*imax)/5; al[6]=0; al[7]=255; } else { if(amin==amax){ if(amax<255) amax++; else amin--; } o[0]=(uint8_t)amax; o[1]=(uint8_t)amin; al[0]=amax; al[1]=amin; for(int i=1;i<7;i++) al[i+1]=((7-i)*amax+i*amin)/7; }
    for(int i=0;i<16;i++){ int a=px[i][3],m=1<<30,k=0; for(int j=0;j<8;j++){ int d=abs(al[j]-a); if(d<m){ m=d; k=j; } } ab|=(uint64_t)k<<(3*i); } for(int i=0;i<6;i++) o[2+i]=(uint8_t)(ab>>(8*i));
    // colores distintos que se ven
    uint8_t c[16][4]; int w[16],de[16],n=0; for(int i=0;i<16;i++){ de[i]=-1; if(!px[i][3]) continue; int k=0; while(k<n&&memcmp(c[k],px[i],3)) k++; if(k==n){ memcpy(c[n],px[i],4); w[n++]=0; } w[k]++; de[i]=k; }
    uint16_t A,B; uint8_t ix[16]={},t[16]; int t0[3]={c[0][0],c[0][1],c[0][2]};
    if(n==1){ A=B=junta(t0); memset(ix,0,16); } else {
        int best=1<<30; A=B=0; auto pon=[&](uint16_t a,uint16_t b){ int e=prueba(a,b,c,w,n,t,best); if(e<best){ best=e; A=a; B=b; memcpy(ix,t,n); } };
        // pares de colores reales: con pocos colores casi siempre gana uno de estos
        uint16_t q[16]; for(int i=0;i<n;i++){ int v[3]={c[i][0],c[i][1],c[i][2]}; q[i]=junta(v); }
        if(n<=5){ for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) pon(q[i],q[j]); } else { int mi=0,mj=1,md=-1; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ int a[3]={c[i][0],c[i][1],c[i][2]}; int d=dist(a,c[j]); if(d>md){ md=d; mi=i; mj=j; } } pon(q[mi],q[mj]); }
        // minimos cuadrados sobre los indices
        for(int v=0;v<(n>2?3:0)&&best>0;v++){ static const float pa[4]={1,0,2/3.f,1/3.f}; float aa=0,bb=0,cc=0,x[3]={},y[3]={}; for(int i=0;i<n;i++){ float s=pa[ix[i]],r=1-s,k=(float)w[i]; aa+=k*s*s; bb+=k*r*r; cc+=k*s*r; for(int j=0;j<3;j++){ x[j]+=k*s*c[i][j]; y[j]+=k*r*c[i][j]; } } float det=aa*bb-cc*cc; if(det<1e-4f) break; int e1[3],e2[3]; for(int j=0;j<3;j++){ e1[j]=std::max(0,std::min(255,(int)((x[j]*bb-y[j]*cc)/det+.5f))); e2[j]=std::max(0,std::min(255,(int)((y[j]*aa-x[j]*cc)/det+.5f))); } int an=best; pon(junta(e1),junta(e2)); if(best==an) break; } }
    uint32_t bits=0; bool cam=A<B; if(cam) std::swap(A,B); static const uint8_t inv[4]={1,0,3,2}; for(int i=0;i<16;i++){ int k=de[i]<0?0:ix[de[i]]; if(cam) k=inv[k]; bits|=(uint32_t)k<<(2*i); } if(A==B) bits=0;
    o[8]=(uint8_t)A; o[9]=(uint8_t)(A>>8); o[10]=(uint8_t)B; o[11]=(uint8_t)(B>>8); memcpy(o+12,&bits,4); }
inline void filas(const uint8_t* p,int w,int y0,int y1,uint8_t* o){ uint8_t b[16][4]; for(int y=y0;y<y1;y+=4) for(int x=0;x<w;x+=4){ for(int j=0;j<4;j++) memcpy(b[j*4],p+((size_t)(y+j)*w+x)*4,16); bloque(b,o+((size_t)y/4*(w/4)+x/4)*16); } }
inline void abreBloque(const uint8_t* o,uint8_t px[16][4]){ int al[8]={o[0],o[1]}; if(al[0]>al[1]) for(int i=1;i<7;i++) al[i+1]=((7-i)*al[0]+i*al[1])/7; else { for(int i=1;i<5;i++) al[i+1]=((5-i)*al[0]+i*al[1])/5; al[6]=0; al[7]=255; } uint64_t ab=0; for(int i=0;i<6;i++) ab|=(uint64_t)o[2+i]<<(8*i); int c[4][3]; abre((uint16_t)(o[8]|o[9]<<8),c[0]); abre((uint16_t)(o[10]|o[11]<<8),c[1]); for(int i=0;i<3;i++){ c[2][i]=(2*c[0][i]+c[1][i])/3; c[3][i]=(c[0][i]+2*c[1][i])/3; } uint32_t b; memcpy(&b,o+12,4); for(int i=0;i<16;i++){ int k=b>>(2*i)&3; for(int j=0;j<3;j++) px[i][j]=(uint8_t)c[k][j]; px[i][3]=(uint8_t)al[ab>>(3*i)&7]; } }
}
