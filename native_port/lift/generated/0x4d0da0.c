#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN10VirtualPad4initEv @ 0x3d0da0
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

static lift_x01 asm_3d0da0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-368);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (256))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  x[29] = sp + (352);
  x[8] = (uint64_t)lift_tls;
  x[9] = x[0] + (32);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  x[9] = x[0] + (56);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[28] = (uint32_t)(0x8ULL);
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  x[20] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-120))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (168))), &t, 8); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8e8d84UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0x8e8d90UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x8ca9d5UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_3d0e64;
L_3d0e18:;
  x[8] = x[8] + (64);
  x[9] = x[9] << 7;
  x[8] = x[8] & 0xffffffffffffffc0ULL;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (!fc) ? (uint64_t)x[8] : (uint64_t)(x[9]);
L_3d0e2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE7reserveEm
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 8); x[8] = (uint64_t)t; }
L_3d0e38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + (1);
  x[11] = x[8] >> 3;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (64))), &t, 8); }
  x[9] = x[11] & 0x1ffffffffffffff8ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[20] << (x[8] & 63);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[28] = (uint64_t)r; }
  x[28] = (uint32_t)x[28];
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (x[9] << 0))), &t, 8); }
  if (fz) goto L_3d0fd4;
L_3d0e64:;
  x[0] = (uint32_t)(0xd0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a6190UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButtonC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (176);
  x[1] = x[22];
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (168))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 8); x[27] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (144);
  x[1] = x[23];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (120);
  x[1] = x[24];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (96);
  x[1] = x[25];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (72);
  x[1] = x[25];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[2] = sp + (176);
  x[4] = sp + (144);
  x[5] = sp + (120);
  x[6] = sp + (96);
  x[7] = sp + (72);
  x[3] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f9bd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16)); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton17setTouchAnimationEPN7cocos2d4NodeERKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEiSB_SB_SB_SB_iii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 8); x[8] = (uint64_t)t; }
  x[26] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (56))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (72))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d0f5c;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d0f6c;
L_3d0f20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (120))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d0f7c;
L_3d0f28:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (144))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d0f8c;
L_3d0f30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d0f40;
L_3d0f38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3d0f40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3d0fa0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (40))), &t, 8); }
  goto L_3d0fac;
L_3d0f5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d0f20;
L_3d0f6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (120))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d0f28;
L_3d0f7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (144))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d0f30;
L_3d0f8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d0f38;
  goto L_3d0f40;
L_3d0fa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (168);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a8324UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIP15Lib_TouchButtonNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
L_3d0fac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (64))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (64))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)((x[9] << 6)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3d0e38;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_3d1738;
  x[10] = 0x3ffffffffffffffeULL;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3d0e18;
  x[1] = 0x7fffffffffffffffULL;
  goto L_3d0e2c;
L_3d0fd4:;
  x[8] = x[19] + (88);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  x[8] = x[19] + (112);
  x[28] = (uint32_t)(0x10ULL);
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  x[20] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (80))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8e8d84UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0x8e8d9cUL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x8ca9d5UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_3d1064;
L_3d1018:;
  x[8] = x[8] + (64);
  x[9] = x[9] << 7;
  x[8] = x[8] & 0xffffffffffffffc0ULL;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (!fc) ? (uint64_t)x[8] : (uint64_t)(x[9]);
L_3d102c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE7reserveEm
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[8] = (uint64_t)t; }
L_3d1038:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + (1);
  x[11] = x[8] >> 3;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (120))), &t, 8); }
  x[9] = x[11] & 0x1ffffffffffffff8ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[20] << (x[8] & 63);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[28] = (uint64_t)r; }
  x[28] = (uint32_t)x[28];
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (x[9] << 0))), &t, 8); }
  if (fz) goto L_3d11d4;
L_3d1064:;
  x[0] = (uint32_t)(0xd0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a6190UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButtonC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (176);
  x[1] = x[22];
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (168))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 8); x[27] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (144);
  x[1] = x[23];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (120);
  x[1] = x[24];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (96);
  x[1] = x[25];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (72);
  x[1] = x[25];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[2] = sp + (176);
  x[4] = sp + (144);
  x[5] = sp + (120);
  x[6] = sp + (96);
  x[7] = sp + (72);
  x[3] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f9bd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16)); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton17setTouchAnimationEPN7cocos2d4NodeERKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEiSB_SB_SB_SB_iii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 8); x[8] = (uint64_t)t; }
  x[26] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (56))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (72))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d115c;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d116c;
L_3d1120:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (120))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d117c;
L_3d1128:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (144))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d118c;
L_3d1130:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1140;
L_3d1138:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3d1140:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (96))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (96))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3d11a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (96))), &t, 8); }
  goto L_3d11ac;
L_3d115c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1120;
L_3d116c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (120))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1128;
L_3d117c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (144))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1130;
L_3d118c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d1138;
  goto L_3d1140;
L_3d11a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (168);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a8324UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIP15Lib_TouchButtonNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
L_3d11ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (120))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (120))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)((x[9] << 6)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3d1038;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_3d1738;
  x[10] = 0x3ffffffffffffffeULL;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3d1018;
  x[1] = 0x7fffffffffffffffULL;
  goto L_3d102c;
L_3d11d4:;
  x[0] = sp + (64);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (136))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = sp + (56);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b40UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f48UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c71f0UL)), 8); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[0] = sp + (64);
  x[1] = sp + (56);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (56))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (64))) + 4), &t, 4); }
  x[8] = sp + (48);
  x[10] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7322b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d4SizemiERKS0_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1c70UL)), 8); x[8] = (uint64_t)t; }
  x[24] = sp + (176);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (208))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f000000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (212))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3d1270;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_3d1270:;
  x[1] = (uint32_t)(0x6ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager7GetSSBPEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x10ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0x30000000ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8da9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10CreateSSAEEPKciPN7cocos2d4NodeE
  x[20] = x[19];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20] + (192)), &t, 8); }
  x[20] = x[20] + (192);
  if (x[0] == 0) goto L_3d1694;
  x[2] = (uint32_t)(0ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8ca90dUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8dbbUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8dc3UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0xc000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x43970000ULL);
  x[9] = (uint32_t)(0x43620000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac34a8UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[1] = v[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7658UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetScaleEff
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3d134c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (176))), &t, 8); }
  goto L_3d1358;
L_3d134c:;
  x[0] = x[19] + (168);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x379308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN8CSprSSBP10StInfoSSAEENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
L_3d1358:;
  x[0] = (uint32_t)(0xd0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a6190UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButtonC2Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (200))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (176);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[21] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c75f2UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (144);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5188UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (120);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8ca90dUL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (96);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (72);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[3] = (uint32_t)(0x10ULL);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[2] = sp + (176);
  x[4] = sp + (144);
  x[5] = sp + (120);
  x[6] = sp + (96);
  x[7] = sp + (72);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x30000000ULL);
  x[0] = x[20];
  x[1] = x[21];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f9bd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16)); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton17setTouchAnimationEPN7cocos2d4NodeERKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEiSB_SB_SB_SB_iii
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (72))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d1554;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d1564;
L_3d1410:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (120))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d1574;
L_3d1418:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (144))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d1584;
L_3d1420:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1430;
L_3d1428:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3d1430:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_3d1490;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8e8c38UL)), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (176);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(x[21]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 4); }
L_3d1490:;
  x[1] = (uint32_t)(0x130ULL);
  x[2] = (uint32_t)(0x1ecULL);
  x[3] = (uint32_t)(0x46ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f99a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton14setTouchCircleEiii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (56))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x43620000ULL);
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (360))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (356))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d1854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10VirtualPad10setPadModeENS_8PAD_MODEE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c90UL)), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d16cc;
L_3d14fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0f80UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5498UL)), 8); x[9] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = sp + (176);
  x[10] = x[22] + (16);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  x[1] = x[8] + (368);
  x[0] = sp + (176);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (176))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (8))), &t, 16); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (200))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (200))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x2f8748UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_2f8748
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3d1598;
  if (x[0] == 0) goto L_3d15a4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  goto L_3d15a0;
L_3d1554:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1410;
L_3d1564:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (120))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1418;
L_3d1574:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (144))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1420;
L_3d1584:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d1428;
  goto L_3d1430;
L_3d1598:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
L_3d15a0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3d15a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d16f0;
L_3d15ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0af8UL)), 8); x[10] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[9] = x[22] + (16);
  x[23] = sp + (176);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[10];
  x[1] = x[8] + (224);
  x[0] = sp + (176);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (8))), &t, 16); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (200))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (200))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x2f8748UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_2f8748
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3d15fc;
  if (x[0] == 0) goto L_3d1608;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  goto L_3d1604;
L_3d15fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
L_3d1604:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3d1608:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1714;
L_3d1610:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac54b0UL)), 8); x[10] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[9] = x[22] + (16);
  x[20] = sp + (176);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[10];
  x[1] = x[8] + (272);
  x[0] = sp + (176);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (8))), &t, 16); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (200))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (200))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x2f8748UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_2f8748
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3d1660;
  if (x[0] == 0) goto L_3d166c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  goto L_3d1668;
L_3d1660:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
L_3d1668:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3d166c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8e8668UL)), 8); v[0] = (u128)t; }
  x[9] = 0x44200000ULL;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (x[9] & ~0xffff000000000000ULL) | 0x43b4000000000000ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (156))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (148))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (352))), &t, 1); }
L_3d1694:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-120))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3d1740;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); v[8] = (u128)t; }
  sp = sp + (368);
  return lift_x01{x[0], x[1]};
L_3d16cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_3d14fc;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_3d14fc;
L_3d16f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_3d15ac;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_3d15ac;
L_3d1714:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_3d1610;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_3d1610;
L_3d1738:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1b98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_length_errorEv
L_3d1740:;
  abort();
  goto L_3d1760;
L_3d1760:;
  x[19] = x[0];
  x[0] = x[20];
  goto L_3d17fc;
L_3d178c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (120))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1828;
L_3d179c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (144))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1830;
L_3d17ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1838;
L_3d17bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  goto L_3d17fc;
L_3d17fc:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  goto L_3d180c;
L_3d180c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (72))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d1840;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d178c;
L_3d1820:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (120))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d179c;
L_3d1828:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (144))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d17ac;
L_3d1830:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d17bc;
L_3d1838:;
  x[0] = x[19];
  abort();
L_3d1840:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d1820;
  goto L_3d178c;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3d0da0(0x3d0da0UL, (void *)&asm_3d0da0);
