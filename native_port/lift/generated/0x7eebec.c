#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7cocos2d8DrawNode18drawCardinalSplineEPNS_10PointArrayEfjRKNS_7Color4FE @ 0x6eebec
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
struct lift_x01 { uint64_t a, b; };  // x0:x1 (16-byte aggregates come back in both)
extern "C" uint64_t lift_x8_pass;  // x8 (indirect result pointer) from an asm2c caller
extern "C" uint64_t lift_sp_pass;  // the caller's emulated sp: its outgoing stack arguments
static uint64_t lift_tls[8];
static inline float lift_f32(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline float lift_lane(u128 v, int i) { uint32_t b = (uint32_t)(v >> (32 * i)); float f; memcpy(&f, &b, 4); return f; }
static inline u128 lift_setlane(u128 r, int i, float f) { uint32_t b; memcpy(&b, &f, 4); return (r & ~((u128)0xffffffffULL << (32 * i))) | ((u128)b << (32 * i)); }
static inline u128 lift_vf(int op, u128 a, u128 b, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { float x = lift_lane(a, i), y = lift_lane(b, i); float z = op == 0 ? x / y : op == 1 ? x * y : op == 2 ? x + y : op == 3 ? x - y : op == 4 ? __builtin_fminf(x, y) : __builtin_fmaxf(x, y); r = lift_setlane(r, i, z); } return r; }
static inline u128 lift_vf1(int op, u128 a, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { uint32_t bits = (uint32_t)(a >> (32 * i)); float x = lift_lane(a, i); uint32_t o; float z; if (op == 0) { z = (float)(int32_t)bits; memcpy(&o, &z, 4); } else if (op == 1) { z = (float)bits; memcpy(&o, &z, 4); } else if (op == 2) o = (uint32_t)(int32_t)x; else if (op == 3) o = (uint32_t)x; else { z = op == 4 ? -x : __builtin_fabsf(x); memcpy(&o, &z, 4); } r |= (u128)o << (32 * i); } return r; }
static inline u128 lift_vsplat(uint64_t e, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) r |= (u128)(uint32_t)e << (32 * i); return r; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline u128 lift_vshift(u128 a, int op, int ew, int cnt, int sh) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (u128)0xffffffffULL; for (int i = 0; i < cnt; ++i) { uint64_t e = (uint64_t)((a >> (ew * i)) & m); uint64_t o; if (op == 0) o = e << sh; else if (op == 1) o = e >> sh; else o = ew == 64 ? (uint64_t)((int64_t)e >> sh) : (uint64_t)(uint32_t)((int32_t)(uint32_t)e >> sh); r |= ((u128)o & m) << (ew * i); } return r; }
static inline u128 lift_vi(int op, u128 a, u128 b, int ew, int n) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (((u128)1 << ew) - 1); for (int i = 0; i < n; ++i) { uint64_t x = (uint64_t)((a >> (ew * i)) & m), y = (uint64_t)((b >> (ew * i)) & m); int64_t sx = ew == 64 ? (int64_t)x : (int64_t)(x << (64 - ew)) >> (64 - ew), sy = ew == 64 ? (int64_t)y : (int64_t)(y << (64 - ew)) >> (64 - ew); uint64_t z; switch (op) { case 0: z = x + y; break; case 1: z = x - y; break; case 2: z = x * y; break; case 3: z = x == y ? ~0ULL : 0; break; case 4: z = x > y ? ~0ULL : 0; break; case 5: z = sx > sy ? ~0ULL : 0; break; case 6: z = x >= y ? ~0ULL : 0; break; case 7: z = sx >= sy ? ~0ULL : 0; break; default: { int8_t sh = (int8_t)(y & 0xff); if (sh >= 0) z = sh >= 64 ? 0 : x << sh; else if (op == 8) z = -sh >= 64 ? 0 : x >> -sh; else z = (uint64_t)(sx >> (-sh >= 64 ? 63 : -sh)); } } r |= ((u128)z & m) << (ew * i); } return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static lift_x01 asm_6eebec(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[27] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  x[23] = x[1];
  x[21] = (uint32_t)((uint32_t)x[2] + (1));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac58f0UL)), 8); x[1] = (uint64_t)t; }
  x[26] = x[21] << 3;
  x[20] = x[0];
  x[0] = x[26] + (8);
  x[19] = x[3];
  x[25] = (uint32_t)((uint32_t)x[2]);
  v[8] = v[0];
  x[0] = (uint64_t)lift_new(x[0]);
  if (x[0] == 0) goto L_6eed6c;
  x[24] = x[0];
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
  x[24] = x[24] + (8);
  if ((uint32_t)x[21] == 0) goto L_6eed44;
  x[0] = x[24];
  x[1] = (uint32_t)(0ULL);
  x[2] = x[26];
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7ac6acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d10PointArray5countEv
  v[0] = lift_fbits((float)((int64_t)x[0]));
  v[10] = (u128)(uint64_t)(0x3f800000ULL);
  x[26] = 0ULL;
  v[11] = lift_fbits((lift_f32(v[10]) / lift_f32(v[0])));
  v[12] = lift_fbits((float)((uint32_t)x[25]));
L_6eec90:;
  v[0] = lift_fbits((float)((uint32_t)x[26]));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[12])));
  { double a = lift_f32(v[0]), b = lift_f32(v[10]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_6eecb4;
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7ac6acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d10PointArray5countEv
  x[25] = x[0] + (-1);
  v[9] = v[10];
  goto L_6eeccc;
L_6eecb4:;
  v[1] = lift_fbits((lift_f32(v[0]) / lift_f32(v[11])));
  x[25] = (uint64_t)(int64_t)__builtin_trunc(lift_f32(v[1]));
  v[1] = lift_fbits((float)((int64_t)x[25]));
  v[1] = lift_fbits((lift_f32(v[11]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[9] = lift_fbits((lift_f32(v[0]) / lift_f32(v[11])));
L_6eeccc:;
  x[1] = x[25] + (-1);
  x[8] = sp + (32);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7ac5bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d10PointArray22getControlPointAtIndexEl
  x[8] = sp + (24);
  x[0] = x[23];
  x[1] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7ac5bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d10PointArray22getControlPointAtIndexEl
  x[1] = x[25] + (1);
  x[8] = sp + (16);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7ac5bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d10PointArray22getControlPointAtIndexEl
  x[1] = x[25] + (2);
  x[8] = sp + (8);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7ac5bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d10PointArray22getControlPointAtIndexEl
  x[8] = sp;
  x[0] = sp + (32);
  x[1] = sp + (24);
  x[2] = sp + (16);
  x[3] = sp + (8);
  v[0] = v[8];
  v[1] = v[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7ac914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d18ccCardinalSplineAtERNS_4Vec2ES1_S1_S1_ff
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[24] + (x[26] << 3))), &t, 8); }
  x[26] = x[26] + (1);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6eec90;
  goto L_6eed4c;
L_6eed44:;
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7ac6acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d10PointArray5countEv
L_6eed4c:;
  x[0] = x[20];
  x[1] = x[24];
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)(0ULL);
  x[4] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6ee580UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8DrawNode8drawPolyEPKNS_4Vec2EjbRKNS_7Color4FE
  x[0] = x[22];
  lift_delete((void *)x[0]);
L_6eed6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6eeda8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); v[12] = (u128)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_6eeda8:;
  abort();
  abort();
  abort();
  abort();
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall cocos2d_DrawNode_drawCardinalSpline(DrawNode *self,PointArray *param_1,float param_2,uint param_3,Color4F *param_4)
{
  asm_6eebec((uint64_t)(uintptr_t)self, (uint64_t)(uintptr_t)param_1, (uint64_t)param_3, (uint64_t)(uintptr_t)param_4, 0, 0, 0, 0, lift_f64(lift_fbits(param_2)), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_6eebec(0x6eebecUL, (void *)&asm_6eebec);
