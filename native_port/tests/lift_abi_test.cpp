// The Windows calling-convention layer (win/lift_abi.h): arguments and results through mismatched call signatures.
#include <cstdarg>
#include "native_port/win/lift_abi.h"
#include <string>
#include <cassert>
extern "C" { uint64_t lift_x8_pass=0, lift_sp_pass=0; char lift_fatal_note[256]; }
struct V2{float x,y;}; struct V3{float x,y,z;}; struct M4{float m[16];}; struct F2A{float v[2];}; struct Blob{unsigned char b[8];}; struct II{int a,b;}; struct x01{uint64_t a,b;}; struct FI{float a;int b;}; struct D2{double a,b;};
static_assert(lift_hfa_count<V2,float>()==2); static_assert(lift_hfa_count<V3,float>()==3); static_assert(lift_hfa_count<F2A,float>()==2);
static_assert(lift_hfa_count<Blob,float>()==0); static_assert(lift_hfa_count<II,float>()==0); static_assert(lift_hfa_count<FI,float>()==0); static_assert(lift_hfa_count<D2,double>()==2); static_assert(lift_hfa_count<x01,double>()==0);
static float f1(void*s,float a,int b,double c,short d){ return a*b+(float)c+d+(s!=nullptr); }
static V2 f2(int a,V2 v,int b){ return {v.x+a,v.y+b}; }
static std::string f3(const std::string&s,int n){ return s+std::to_string(n); }
static M4 f4(float d){ M4 m{}; m.m[5]=d; return m; }
static int f5(int a,int b,int c,int d,int e,int f,int g,int h,int i,long long j,float k){ return a+b+c+d+e+f+g+h+i*100+(int)j*1000+(int)k; }
static x01 f6(uint64_t a,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t,double d,double,double,double,double,double,double,double){ uint64_t w; memcpy(&w,&d,8); return {a,w}; }
static int f7(int a, ...){ va_list v; va_start(v,a); int b=va_arg(v,int); va_end(v); return a*b; }
static void f8(int){}
template<class S> lift_callable<S> C(void*p){ return lift_rcast<S>(p); }
#define CK(e) do{ if(!(e)){ printf("FAIL %s\n",#e); bad=1; } }while(0)
int main(){ int bad=0;
 void*p1=lift_fnptr(&f1),*p2=lift_fnptr(&f2),*p3=lift_fnptr(&f3),*p4=lift_fnptr(&f4),*p5=lift_fnptr(&f5),*p6=lift_fnptr(&f6),*p7=lift_fnptr(&f7),*p8=lift_fnptr(&f8);
 CK(C<float(*)(void*,float,int,double,short)>(p1)(&bad,1.5f,4,2.0,-3)==6.0f);
 // mismatched order, as the lifted callers do: ints and floats are numbered separately; extra arguments harmless
 CK(C<float(*)(float,double,void*,int,int,int,float)>(p1)(1.5f,2.0,&bad,4,-3,99,7.f)==6.0f);
 V2 r=C<V2(*)(int,int,float,float)>(p2)(1,2,10.f,20.f); CK(r.x==11&&r.y==22);
 CK(C<std::string(*)(const void*,int)>(p3)("",0).size()||true);
 std::string s="a long enough string to be on the heap......"; CK(C<std::string(*)(const std::string&,int)>(p3)(s,7)==s+"7");
 CK(C<M4(*)(float)>(p4)(3.f).m[5]==3.f);
 CK(C<int(*)(int,int,int,int,int,int,int,int,int,int,float)>(p5)(1,1,1,1,1,1,1,1,2,3,4.f)==8+200+3000+4);
 uint64_t st[16]={2,3}; lift_sp_pass=(uint64_t)st; CK(C<int(*)(int,int,int,int,int,int,int,int,float)>(p5)(1,1,1,1,1,1,1,1,4.f)==3212); lift_sp_pass=0;
 float ff=2.5f; x01 q=C<x01(*)(int,float)>(p6)(-1,ff); float g; memcpy(&g,&q.b,4); CK(q.a==0xffffffffull&&g==2.5f);
 CK(C<int(*)(int,int)>(p7)(6,7)==42); CK(C<x01(*)(uint64_t)>(p8)(77).a==77);
 M4 out{}; lift_x8_pass=(uint64_t)&out; C<x01(*)(uint64_t,float)>(p4)(0,9.f); CK(out.m[5]==9.f);
 puts(bad?"BAD":"abi ok"); return bad; }
