#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7cocos2d5LabelC2ENS_14TextHAlignmentENS_14TextVAlignmentE @ 0x6f23c0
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

static lift_x01 asm_6f23c0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[27] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[2]);
  x[25] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6fe070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4NodeC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4cb0UL)), 8); x[8] = (uint64_t)t; }
  x[28] = x[19] + (728);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (784))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (800))), &t, 8); }
  x[9] = x[8] + (1552);
  v[0] = (u128)(uint64_t)(x[9]);
  x[9] = x[8] + (1600);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[9] << 64);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (704))), &t, 16); }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (792))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28] + (32))), &t, 16); }
  x[0] = sp + (32);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(sp), &t, 8); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[20] = x[19] + (808);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (32))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f247c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (32))), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[20]), &t, 16); }
  goto L_6f24e4;
L_6f247c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[21] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_6f271c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[22] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_6f24a8;
  x[8] = (uint32_t)((uint32_t)x[21] << 1);
  x[23] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  x[23] = x[23] + (1);
  if (x[21] != 0) goto L_6f24cc;
  goto L_6f24dc;
L_6f24a8:;
  x[8] = x[21] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[23] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (824))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (808))), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (816))), &t, 8); }
L_6f24cc:;
  x[0] = x[23];
  x[1] = x[22];
  x[2] = x[21];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_6f24dc:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (x[21] << 0))), &t, 1); }
L_6f24e4:;
  x[9] = (uint32_t)(0x41400000ULL);
  x[10] = x[19] + (852);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (840))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (848))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (832))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_6f2508;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_6f2508:;
  x[26] = x[19] + (872);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[19] + (904);
  x[0] = x[19] + (984);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[26] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (64))), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73232cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Ev
  x[0] = x[19] + (1032);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (1016))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[28] = x[19] + (1064);
  x[0] = x[19] + (1128);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[28] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[28] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[28]), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x76033cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4FC1Ev
  x[0] = x[19] + (1144);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x760094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1Ev
  x[0] = x[19] + (1148);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x76033cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4FC1Ev
  x[21] = x[19] + (1168);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x77a84cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d11QuadCommandC1Ev
  x[22] = x[19] + (1344);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x76a028UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d13CustomCommandC1Ev
  x[23] = x[19] + (1424);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7326acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1Ev
  x[0] = x[19] + (1500);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (1508);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x76033cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4FC1Ev
  x[0] = x[19] + (1524);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x75fddcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color3BC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0x3f800000ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (1568))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (1552))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1584))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1628))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (1632))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1640))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c98UL)), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6f1ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d5Label5resetEv
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[19] + (1048))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (1052))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4e28UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  x[0] = sp + (8);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[24] = sp + (32);
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0xa94998UL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (64))), &t, 8); }
  x[0] = sp + (8);
  x[1] = sp + (32);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa94998UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74abecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d19EventListenerCustom6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEERKNS1_8functionIFvPNS_11EventCustomEEEE
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (1592))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6f263c;
  if (x[0] == 0) goto L_6f2648;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  goto L_6f2644;
L_6f263c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
L_6f2644:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_6f2648:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f2658;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_6f2658:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (472))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1592))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x742834UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d15EventDispatcher33addEventListenerWithFixedPriorityEPNS_13EventListenerEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4010UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  x[0] = sp + (8);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[24] = sp + (32);
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0xa94a18UL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (64))), &t, 8); }
  x[0] = sp + (8);
  x[1] = sp + (32);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa94a18UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74abecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d19EventListenerCustom6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEERKNS1_8functionIFvPNS_11EventCustomEEEE
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (1600))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6f26bc;
  if (x[0] == 0) goto L_6f26c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  goto L_6f26c4;
L_6f26bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
L_6f26c4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_6f26c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f26d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_6f26d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (472))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1600))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x742834UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d15EventDispatcher33addEventListenerWithFixedPriorityEPNS_13EventListenerEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6f2718;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_6f2718:;
  abort();
L_6f271c:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (32))), 1); x[8] = (uint64_t)t; }
  x[24] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f27b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[0] = (uint64_t)t; }
L_6f2734:;
  lift_delete((void *)x[0]);
  goto L_6f27b4;
L_6f27b4:;
  x[8] = x[19] + (784);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f27c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (800))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_6f27c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f27d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (768))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_6f27d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f27ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_6f27ec:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6fe49cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4NodeD2Ev
  x[0] = x[24];
  abort();
  x[24] = x[0];
  goto L_6f2834;
L_6f2834:;
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x76a070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d13CustomCommandD1Ev
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x77a88cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d11QuadCommandD1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1088))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f285c;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (1096))), &t, 8); }
  lift_delete((void *)x[0]);
L_6f285c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f286c;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (1072))), &t, 8); }
  lift_delete((void *)x[0]);
L_6f286c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (952))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f287c;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (960))), &t, 8); }
  lift_delete((void *)x[0]);
L_6f287c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (928))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (936))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6f28ac;
  x[22] = x[19] + (928);
L_6f2890:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f474UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3Ref7releaseEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (936))), 8); x[8] = (uint64_t)t; }
  x[21] = x[21] + (8);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6f2890;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
L_6f28ac:;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (936))), &t, 8); }
  if (x[21] != 0) goto L_6f28c8;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f28dc;
L_6f28bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f27b4;
  goto L_6f28ec;
L_6f28c8:;
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (936))), &t, 8); }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f28bc;
L_6f28dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (888))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f27b4;
L_6f28ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (824))), 8); x[0] = (uint64_t)t; }
  goto L_6f2734;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_6f23c0(0x6f23c0UL, (void *)&asm_6f23c0);
