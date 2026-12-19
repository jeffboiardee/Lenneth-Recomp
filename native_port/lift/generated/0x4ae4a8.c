#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZN13WindowManager11WINDOW_DATAC2EiPN7cocos2d4NodeE @ 0x3ae4a8
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x4ae4a8(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline float lift_lane(u128 v, int i) { uint32_t b = (uint32_t)(v >> (32 * i)); float f; memcpy(&f, &b, 4); return f; }
static inline u128 lift_setlane(u128 r, int i, float f) { uint32_t b; memcpy(&b, &f, 4); return (r & ~((u128)0xffffffffULL << (32 * i))) | ((u128)b << (32 * i)); }
static inline u128 lift_vf(int op, u128 a, u128 b, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { float x = lift_lane(a, i), y = lift_lane(b, i); float z = op == 0 ? x / y : op == 1 ? x * y : op == 2 ? x + y : op == 3 ? x - y : op == 4 ? __builtin_fminf(x, y) : __builtin_fmaxf(x, y); r = lift_setlane(r, i, z); } return r; }
static inline u128 lift_vf1(int op, u128 a, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { uint32_t bits = (uint32_t)(a >> (32 * i)); float x = lift_lane(a, i); uint32_t o; float z; if (op == 0) { z = (float)(int32_t)bits; memcpy(&o, &z, 4); } else if (op == 1) { z = (float)bits; memcpy(&o, &z, 4); } else if (op == 2) o = (uint32_t)(int32_t)x; else if (op == 3) o = (uint32_t)x; else { z = op == 4 ? -x : __builtin_fabsf(x); memcpy(&o, &z, 4); } r |= (u128)o << (32 * i); } return r; }
static inline u128 lift_vsplat(uint64_t e, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) r |= (u128)(uint32_t)e << (32 * i); return r; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_3ae4a8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp + (-64)), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  x[19] = x[0];
  v[0] = 0;
  x[8] = (uint32_t)(0xffULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (240))), &t, 8); }
  x[20] = x[0] + (264);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[0] + (16)), &t, 16); }
  x[0] = x[0] + (16);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (248))), &t, 4); }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (208))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (208))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (176))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (176))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (144))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (144))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (112))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (112))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (80))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[19]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (28))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((x[19] + (252))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[19] + (252))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[23] = (uint32_t)((uint32_t)x[1] << 8);
  x[8] = (uint32_t)(0x1004ULL);
  x[21] = x[2];
  x[22] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (48))), &t, 1); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (224))), &t, 8); }
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e52e0UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (24);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5303UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (32);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5326UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (40);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5349UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (48);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e536cUL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (56);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e538dUL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (72);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e53aeUL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (64);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e53cfUL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (80);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e53f0UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (88);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5414UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (96);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5438UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (104);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e545cUL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (112);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5480UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (120);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e54a2UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (136);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e54c4UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (128);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e54e6UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (144);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5508UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (152);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e552bUL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (160);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e554eUL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (168);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5571UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (176);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5594UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (184);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e55b5UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (200);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e55d6UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (192);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e55f7UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (208);
  x[2] = (uint32_t)((uint32_t)x[23] + (4096));
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5618UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA6initBGEPKciPN7cocos2d4NodeE
  x[0] = x[19] + (216);
  x[8] = (uint32_t)(0x1002ULL);
  x[2] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  x[3] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5631UL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3ae140UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN13WindowManager10PARTS_DATA4initEPKciPN7cocos2d4NodeE
  x[8] = (uint32_t)(0x1080ULL);
  x[23] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[19] + (240))), &t, 4); }
  x[0] = (uint32_t)(0x108ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  v[2] = (u128)(uint64_t)(0x3f800000ULL);
  v[1] = v[0];
  x[1] = (uint32_t)((uint32_t)x[23]);
  v[3] = v[2];
  x[2] = x[21];
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3b3d40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]));  // _ZN12ScrollModuleC1EffiffPN7cocos2d4NodeE
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8e52d0UL)), 16); v[0] = (u128)t; }
  x[8] = x[19] + (296);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (232))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (264))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (312))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[0] = x[22];
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3b4308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN12ScrollModule11getClipNodeEv
  if (x[0] == 0) goto L_3ae818;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]));  // indirect
  x[1] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0ULL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3b3e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]));  // _ZN12ScrollModule12addScrollBarEjf
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0ULL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3b5030UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]));  // _ZN12ScrollModule17setScrollBarAlphaEf
L_3ae818:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return x[0];
  return x[0];
}


static lift_fn_register lift_reg_asm_3ae4a8(0x3ae4a8UL, (void *)&asm_3ae4a8);
