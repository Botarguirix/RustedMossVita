// Dibujo comun a OpenGL de escritorio y vitaGL (canal fijo)
static unsigned gBlanca=0;
static void glBase(){
    glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0,960,544,0,-1,1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glEnable(GL_TEXTURE_2D); glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_TEXTURE_COORD_ARRAY); glEnableClientState(GL_COLOR_ARRAY);
    uint8_t w[16]; memset(w,255,16); gBlanca=textura(2,2,w);
}
void limpiar(float r,float g,float b){ glClearColor(r,g,b,1); glClear(GL_COLOR_BUFFER_BIT); }
unsigned textura(int w,int h,const uint8_t* p,bool suave){
    GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,p);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,suave?GL_LINEAR:GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,suave?GL_LINEAR:GL_NEAREST);
    return t;
}
void borrarTextura(unsigned t){ GLuint g=t; glDeleteTextures(1,&g); }
void triangulos(const Vert* v,int n,unsigned tex){
    if(n<3) return;
    glBindTexture(GL_TEXTURE_2D,tex?tex:gBlanca);
    glVertexPointer(2,GL_FLOAT,sizeof(Vert),&v->x); glTexCoordPointer(2,GL_FLOAT,sizeof(Vert),&v->u); glColorPointer(4,GL_UNSIGNED_BYTE,sizeof(Vert),&v->r);
    glDrawArrays(GL_TRIANGLES,0,n);
}
