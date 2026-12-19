#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7cocos2d5Label5visitEPNS_8RendererERKNS_4Mat4Ej @ 0x6f5ed8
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

static lift_x01 asm_6f5ed8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (481))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_6f6218;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (752))), 1); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[3]);
  x[22] = x[2];
  x[19] = x[0];
  x[20] = x[1];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f5f2c;
  x[8] = x[8] >> 1;
  if (x[8] != 0) goto L_6f5f40;
  goto L_6f5f34;
L_6f5f2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (760))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_6f5f40;
L_6f5f34:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6f6218;
L_6f5f40:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (868))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_6f5f50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (724))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_6f5f60;
L_6f5f50:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1456))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_6f5f60:;
  x[0] = x[19];
  x[1] = x[22];
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x700f34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Node18processParentFlagsERKNS_4Mat4Ej
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 1); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f6014;
  x[8] = x[8] >> 1;
  if (x[8] == 0) goto L_6f601c;
L_6f5f84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1499))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_6f601c;
  { uint32_t r = (uint32_t)((uint32_t)x[21]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_6f5f9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1498))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_6f601c;
L_6f5f9c:;
  x[23] = x[19] + (1500);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); v[1] = (u128)t; }
  x[24] = (uint32_t)(0x1ULL);
  x[8] = sp + (8);
  x[0] = x[19];
  v[0] = lift_vf(2, v[1], v[0], 2);
  x[1] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (312))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (56))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (244))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7010c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Node9transformERKNS_4Mat4E
  { u128 t = 0; memcpy(&t, (const void *)((sp + (56))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (40))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (24))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (8))), 16); v[3] = (u128)t; }
  x[0] = sp + (8);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (1472))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[19] + (1456))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[19] + (1440))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[19] + (1424))), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); v[1] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (312))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (244))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1498))), &t, 1); }
  v[0] = lift_vf(3, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (56))), &t, 8); }
  goto L_6f601c;
L_6f6014:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (760))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_6f5f84;
L_6f601c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x701088UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d4Node27isVisitableByVisitingCameraEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 8), 8); x[9] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[0]);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6f6048;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (904))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint32_t)x[23]);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f6218;
L_6f6048:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73ce80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8Director10pushMatrixENS_17MATRIX_STACK_TYPEE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 8); x[0] = (uint64_t)t; }
  x[22] = x[19] + (116);
  x[1] = (uint32_t)(0ULL);
  x[2] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73d658UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8Director10loadMatrixENS_17MATRIX_STACK_TYPEERKNS_4Mat4E
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6f6134;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (672))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_6f6180;
  x[26] = 0ULL;
L_6f6098:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[26] << 3))), 8); x[24] = (uint64_t)t; }
  if (x[24] == 0) goto L_6f60e8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[0] = x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((((uint32_t)x[0] >> 31) & 1) == 0) goto L_6f60e8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[0] = x[24];
  x[1] = x[20];
  x[2] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (840))), 8); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 8), 8); x[9] = (uint64_t)t; }
  x[26] = x[26] + (1);
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_6f6098;
  x[26] = x[26] & 0xffffffffULL;
L_6f60e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (904))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f618c;
L_6f60f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (912))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_6f6118;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[0] = x[8];
  x[1] = x[20];
  x[2] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (840))), 8); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[9]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (904))), 8); x[0] = (uint64_t)t; }
L_6f6118:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (840))), 8); x[8] = (uint64_t)t; }
L_6f6120:;
  x[1] = x[20];
  x[2] = x[22];
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_6f61d4;
L_6f6134:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (904))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f61a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (912))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_6f6164;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[0] = x[8];
  x[1] = x[20];
  x[2] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (840))), 8); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[9]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (904))), 8); x[0] = (uint64_t)t; }
L_6f6164:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (840))), 8); x[8] = (uint64_t)t; }
L_6f616c:;
  x[1] = x[20];
  x[2] = x[22];
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_6f620c;
L_6f6180:;
  x[26] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (904))), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_6f60f0;
L_6f618c:;
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_6f61d4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f61bc;
  x[8] = x[8] >> 1;
  if (x[8] != 0) goto L_6f61c4;
  goto L_6f61d4;
L_6f61a4:;
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_6f620c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f6244;
  x[8] = x[8] >> 1;
  if (x[8] != 0) goto L_6f624c;
  goto L_6f620c;
L_6f61bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (760))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_6f61d4;
L_6f61c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (824))), 8); x[8] = (uint64_t)t; }
  goto L_6f6120;
L_6f61d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (352))) + 8), 8); x[9] = (uint64_t)t; }
  x[23] = x[8] + (x[26] << 3);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6f620c;
L_6f61e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[23] = x[23] + (8);
  x[1] = x[20];
  x[2] = x[22];
  x[3] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (840))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (360))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6f61e4;
L_6f620c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73d274UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8Director9popMatrixENS_17MATRIX_STACK_TYPEE
L_6f6218:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6f625c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_6f6244:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (760))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_6f620c;
L_6f624c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (824))), 8); x[8] = (uint64_t)t; }
  goto L_6f616c;
L_6f625c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_6f5ed8(0x6f5ed8UL, (void *)&asm_6f5ed8);
