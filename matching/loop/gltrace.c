/* GL call tracer, injected with DYLD_INSERT_LIBRARIES (see matching/loop/README.md "GL tracing").
   Build: clang -dynamiclib -o work/gltrace.dylib gltrace.c -Lwork/run -lGLESv2
   Env: GLT=1 logs calls (draws dump vertices from shadowed VBOs), GLT_DIR=dir dumps each glTexImage2D upload as
   texN.ppm, GLT_FB=1 reads FBOs 1 and 4 back at exit. Totals and per-FBO draw counts print at exit. */#include <stdio.h>
#include <stdlib.h>
typedef unsigned int GLenum; typedef int GLint; typedef int GLsizei; typedef unsigned int GLuint; typedef float GLfloat; typedef unsigned char GLboolean; typedef unsigned int GLbitfield;
void glDrawArrays(GLenum,GLint,GLsizei); void glDrawElements(GLenum,GLsizei,GLenum,const void*);
void glClear(GLbitfield); void glClearColor(GLfloat,GLfloat,GLfloat,GLfloat);
void glTexImage2D(GLenum,GLint,GLint,GLsizei,GLsizei,GLint,GLenum,GLenum,const void*);
void glTexSubImage2D(GLenum,GLint,GLint,GLint,GLsizei,GLsizei,GLenum,GLenum,const void*);
void glUseProgram(GLuint); void glBindFramebuffer(GLenum,GLuint); void glViewport(GLint,GLint,GLsizei,GLsizei);
void glBindTexture(GLenum,GLuint); void glColorMask(GLboolean,GLboolean,GLboolean,GLboolean);
#define INTERPOSE(r,o) __attribute__((used)) static struct{const void*a;const void*b;} _ip_##o __attribute__((section("__DATA,__interpose")))={(const void*)r,(const void*)o};
static GLuint boundtex, curfb; static long n_da,n_de,n_cl,n_ti,n_ts,n_up,n_fb,n_vp,n_bt; static int frame;
static int on(void){static int v=-1; if(v<0) v=getenv("GLT")!=0; return v;}
void glReadPixels(GLint,GLint,GLsizei,GLsizei,GLenum,GLenum,void*);
static long fbdraws[16];
static void dumpfb(GLuint fb,int w,int h){ unsigned char*px=malloc((size_t)w*h*4); glBindFramebuffer(0x8d40,fb); glReadPixels(0,0,w,h,0x1908,0x1401,px); long distinct_nonwhite=0,alpha0=0; for(long i=0;i<(long)w*h;i++){unsigned char*c=px+i*4; if(c[3]==0)alpha0++; if(!(c[0]==255&&c[1]==255&&c[2]==255))distinct_nonwhite++;} fprintf(stderr,"GLT fb%u: nonwhite=%ld alpha0=%ld first=%u,%u,%u,%u\n",fb,distinct_nonwhite,alpha0,px[0],px[1],px[2],px[3]); char fn[256]; snprintf(fn,sizeof fn,"%s/fb%u.ppm",getenv("GLT_DIR")?getenv("GLT_DIR"):".",fb); FILE*o=fopen(fn,"wb"); if(o){fprintf(o,"P6\n%d %d\n255\n",w,h); for(int y=h-1;y>=0;y--)for(int x=0;x<w;x++)fwrite(px+((long)y*w+x)*4,1,3,o); fclose(o);} free(px);}
static void dump(void){ if(getenv("GLT_FB")){dumpfb(1,2048,1024);dumpfb(4,2048,1024);} for(int i=1;i<8;i++) fprintf(stderr,"GLT draws into fb%d: %ld\n",i,fbdraws[i]);fprintf(stderr,"GLT totals: drawArrays=%ld drawElements=%ld clear=%ld texImage=%ld texSub=%ld useProgram=%ld bindFB=%ld viewport=%ld bindTex=%ld\n",n_da,n_de,n_cl,n_ti,n_ts,n_up,n_fb,n_vp,n_bt);}
__attribute__((constructor)) static void init(void){atexit(dump);}
static const void* ap[8]; static int asz[8],astr[8]; static GLenum aty[8];
static void dumpv(int,const unsigned short*);
static void my_da(GLenum m,GLint f,GLsizei c){n_da++; if(curfb<16)fbdraws[curfb]++; if(on()){fprintf(stderr,"GLT drawArrays m=%u n=%d\n",m,c); dumpv(c<6?c:6,0);} glDrawArrays(m,f,c);}
static void my_de(GLenum m,GLsizei c,GLenum t,const void*p){n_de++; if(curfb<16)fbdraws[curfb]++; if(on()){fprintf(stderr,"GLT drawElements m=%u n=%d (#%ld)\n",m,c,n_de); extern unsigned char* shadow_get(void); unsigned short*ix=(unsigned short*)shadow_get(); if(ix) dumpv(4,(unsigned short*)((unsigned char*)ix+(size_t)p));} glDrawElements(m,c,t,p);}
static void my_cl(GLbitfield b){n_cl++; if(on()&&1)fprintf(stderr,"GLT clear %#x\n",b); glClear(b);}
static void my_cc(GLfloat r,GLfloat g,GLfloat b,GLfloat a){ if(on())fprintf(stderr,"GLT clearColor %g %g %g %g\n",r,g,b,a); glClearColor(r,g,b,a);}
static void my_ti(GLenum t,GLint l,GLint i,GLsizei w,GLsizei h,GLint bd,GLenum f,GLenum ty,const void*p){n_ti++; if(on())fprintf(stderr,"GLT texImage2D tex=%u %dx%d ifmt=%#x fmt=%#x type=%#x data=%p\n",boundtex,w,h,i,f,ty,p); if(p&&ty==0x1401&&f==0x1908){const unsigned*q=p; long n=(long)w*h, white=0,zero=0; for(long k=0;k<n;k++){if(q[k]==0xffffffffu)white++; else if(q[k]==0)zero++;} fprintf(stderr,"    white=%ld zero=%ld other=%ld\n",white,zero,n-white-zero); char fn[256]; snprintf(fn,sizeof fn,"%s/tex%u.ppm",getenv("GLT_DIR")?getenv("GLT_DIR"):".",boundtex); FILE*o=fopen(fn,"wb"); if(o){fprintf(o,"P6\n%d %d\n255\n",w,h); for(long k=0;k<n;k++){const unsigned char*c=(const unsigned char*)&q[k]; unsigned a=c[3]; unsigned char px[3]={(unsigned char)(c[0]*a/255+ (255-a)*((k/16+k/w/16)%2?60:120)/255),(unsigned char)(c[1]*a/255+(255-a)*((k/16+k/w/16)%2?60:120)/255),(unsigned char)(c[2]*a/255+(255-a)*((k/16+k/w/16)%2?60:120)/255)}; fwrite(px,1,3,o);} fclose(o);}} glTexImage2D(t,l,i,w,h,bd,f,ty,p);}
static void my_ts(GLenum t,GLint l,GLint x,GLint y,GLsizei w,GLsizei h,GLenum f,GLenum ty,const void*p){n_ts++; if(on()&&1)fprintf(stderr,"GLT texSub %d,%d %dx%d\n",x,y,w,h); glTexSubImage2D(t,l,x,y,w,h,f,ty,p);}
static void my_up(GLuint p){n_up++; if(on())fprintf(stderr,"GLT useProgram %u\n",p); glUseProgram(p);}
static void my_fb(GLenum t,GLuint f){n_fb++; curfb=f; if(on()&&1)fprintf(stderr,"GLT bindFB %u\n",f); glBindFramebuffer(t,f);}
static void my_vp(GLint x,GLint y,GLsizei w,GLsizei h){n_vp++; if(on()&&1)fprintf(stderr,"GLT viewport %d %d %d %d\n",x,y,w,h); glViewport(x,y,w,h);}
static void my_bt(GLenum t,GLuint x){n_bt++; boundtex=x; if(on())fprintf(stderr,"GLT bindTex %u\n",x); glBindTexture(t,x);}
static void my_cm(GLboolean r,GLboolean g,GLboolean b,GLboolean a){ if(on())fprintf(stderr,"GLT colorMask %d%d%d%d\n",r,g,b,a); glColorMask(r,g,b,a);}
INTERPOSE(my_da,glDrawArrays) INTERPOSE(my_de,glDrawElements) INTERPOSE(my_cl,glClear) INTERPOSE(my_cc,glClearColor)
INTERPOSE(my_ti,glTexImage2D) INTERPOSE(my_ts,glTexSubImage2D) INTERPOSE(my_up,glUseProgram) INTERPOSE(my_fb,glBindFramebuffer)
INTERPOSE(my_vp,glViewport) INTERPOSE(my_bt,glBindTexture) INTERPOSE(my_cm,glColorMask)

void glFramebufferTexture2D(GLenum,GLenum,GLenum,GLuint,GLint); void glEnable(GLenum); void glDisable(GLenum); void glBlendFunc(GLenum,GLenum);
static void my_ft(GLenum a,GLenum b,GLenum c,GLuint t,GLint l){ if(on())fprintf(stderr,"GLT fbTex fb=%u tex=%u\n",curfb,t); glFramebufferTexture2D(a,b,c,t,l);}
static void my_en(GLenum c){ if(on())fprintf(stderr,"GLT enable %#x\n",c); glEnable(c);}
static void my_di(GLenum c){ if(on())fprintf(stderr,"GLT disable %#x\n",c); glDisable(c);}
static void my_bf(GLenum a,GLenum b){ if(on())fprintf(stderr,"GLT blend %#x %#x\n",a,b); glBlendFunc(a,b);}
INTERPOSE(my_ft,glFramebufferTexture2D) INTERPOSE(my_en,glEnable) INTERPOSE(my_di,glDisable) INTERPOSE(my_bf,glBlendFunc)
void glVertexAttribPointer(GLuint,GLint,GLenum,GLboolean,GLsizei,const void*); void glScissor(GLint,GLint,GLsizei,GLsizei);
void glBindBuffer(GLenum,GLuint);
static GLuint arraybuf, elembuf;
static void my_bb(GLenum t,GLuint b){ if(t==0x8892) arraybuf=b; else if(t==0x8893) elembuf=b; glBindBuffer(t,b);}
static void my_vap(GLuint i,GLint s,GLenum t,GLboolean n,GLsizei st,const void*p){ if(i<8){ap[i]=p;asz[i]=s;aty[i]=t;astr[i]=st;} if(on())fprintf(stderr,"GLT vap %u size=%d type=%#x stride=%d ptr=%p vbo=%u\n",i,s,t,st,p,arraybuf); glVertexAttribPointer(i,s,t,n,st,p);}
static void my_sc(GLint x,GLint y,GLsizei w,GLsizei h){ if(on())fprintf(stderr,"GLT scissor %d %d %d %d\n",x,y,w,h); glScissor(x,y,w,h);}
INTERPOSE(my_vap,glVertexAttribPointer) INTERPOSE(my_sc,glScissor) INTERPOSE(my_bb,glBindBuffer)
#include <string.h>
typedef long GLsizeiptr; typedef long GLintptr;
void glBufferData(GLenum,GLsizeiptr,const void*,GLenum); void glBufferSubData(GLenum,GLintptr,GLsizeiptr,const void*);
static unsigned char* shadow[64]; static long shsz[64];
static GLuint curbuf(GLenum t){return t==0x8892?arraybuf:elembuf;}
static void my_bd(GLenum t,GLsizeiptr n,const void*d,GLenum u){GLuint b=curbuf(t); if(b<64){shadow[b]=realloc(shadow[b],n?n:1);shsz[b]=n; if(d)memcpy(shadow[b],d,n);} glBufferData(t,n,d,u);}
static void my_bs(GLenum t,GLintptr o,GLsizeiptr n,const void*d){GLuint b=curbuf(t); if(b<64&&shadow[b]&&o+n<=shsz[b])memcpy(shadow[b]+o,d,n); glBufferSubData(t,o,n,d);}
INTERPOSE(my_bd,glBufferData) INTERPOSE(my_bs,glBufferSubData)
static void dumpv(int nv, const unsigned short* idx){
  for(int k=0;k<nv;k++){int v=idx?idx[k]:k; fprintf(stderr,"   v%d:",v);
    for(int i=0;i<3;i++){const unsigned char*base= arraybuf? (arraybuf<64&&shadow[arraybuf]?shadow[arraybuf]+(size_t)ap[i]:0):(const unsigned char*)ap[i]; if(!base)continue;
      const unsigned char*b=base+(size_t)v*astr[i]; if(aty[i]==0x1406){for(int q=0;q<asz[i];q++)fprintf(stderr," %.3g",((const float*)b)[q]);}else{for(int q=0;q<asz[i];q++)fprintf(stderr," %u",b[q]);} fprintf(stderr," |");}
    fprintf(stderr,"\n");}
}

unsigned char* shadow_get(void){return elembuf<64?shadow[elembuf]:0;}
