#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN10FieldScene6updateEv @ 0x31c97c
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

static lift_x01 asm_31c97c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31c9d4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31c9d4:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32250cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15setPullPushFlagEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31c9fc;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31c9fc:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32254cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase11setHaveFlagEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31ca24;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31ca24:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase11setTalkFlagEb
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31cacc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31cb44;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31cb18;
  if ((uint32_t)x[9] != 0) goto L_31cd18;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_31db40;
L_31ca7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d1854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10VirtualPad10setPadModeENS_8PAD_MODEE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu20FrameIsEnableCaptureEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31cd18;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (108))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (1145));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43abc8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17CValkyrieFieldApp20fEncountRequestFirstEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43abd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17CValkyrieFieldApp23fEncountRequestZoomInitEv
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cd20;
  goto L_31cd40;
L_31cacc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (45))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31cb74;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (117))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cae4;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (117))), &t, 1); }
L_31cae4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43abe0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17CValkyrieFieldApp9pauseExecEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (46))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31caf8;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (46))), &t, 1); }
L_31caf8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (45))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cd18;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43abe8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17CValkyrieFieldApp8pauseEndEv
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (117))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cd20;
  goto L_31cd40;
L_31cb18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43abd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17CValkyrieFieldApp19fEncountRequestZoomEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31cb2c;
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
L_31cb2c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31cd18;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (24))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cd20;
  goto L_31cd40;
L_31cb44:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (108))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1145));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43abd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17CValkyrieFieldApp21fEncountRequestSecondEi
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (68))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (24))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cd20;
  goto L_31cd40;
L_31cb74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31cbcc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43ac74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17CValkyrieFieldApp11backLogExecEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cba0;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cba0:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322638UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase21setFBackLogButtonAbleEb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cd18;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[0] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7548UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetAlphaEf
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cd20;
  goto L_31cd40;
L_31cbcc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cd18;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fea38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6CPSApp19Exec_forSceneUpdateEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31cca8;
  x[21] = (uint32_t)(0ULL);
L_31cbec:;
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b2dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager12setFontGroupEi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager16callModuleChangeEv
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa4ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager14setWindowGroupEi
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa498UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager13setWindowTypeEi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager9deleteAllEv
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa498UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager13setWindowTypeEi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager9deleteAllEv
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa498UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager13setWindowTypeEi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager9deleteAllEv
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31cbec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cc4c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cc4c:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32250cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15setPullPushFlagEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cc74;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cc74:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322574UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15setKarakuriFlagEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cc9c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cc9c:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322588UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase20setKarakuriMapSwitchEb
L_31cca8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_31cd18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31cd18;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43abecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17CValkyrieFieldApp11backLogInitEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[0] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7548UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetAlphaEf
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cce4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cce4:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322638UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase21setFBackLogButtonAbleEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cd0c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cd0c:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322660UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase26setFBackLogEndButtonSwitchEb
L_31cd18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31cd40;
L_31cd20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  if (x[0] == 0) goto L_31cd40;
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
L_31cd40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cd5c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cd5c:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322518UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase15getPullPushFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_31cdb8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cd84;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cd84:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322558UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase11getHaveFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_31cdb8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cdac;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cdac:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32256cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase11getTalkFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31d2b0;
L_31cdb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31cde8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (72))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7630UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetFrameEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e4864UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11adjustFrameEv
L_31cde8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(sp), &t, 8); }
  if (x[21] != 0) goto L_31ce08;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31ce08:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase17getValPosCalcModeEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[22] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  if (x[22] != 0) goto L_31ce30;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[24]), &t, 8); }
L_31ce30:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x32252cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]));  // _ZNK11CVPDataBase10getValPosXEv (float result)
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[22] = (uint64_t)t; }
  v[8] = v[0];
  if (x[22] != 0) goto L_31ce58;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[24]), &t, 8); }
L_31ce58:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x322534UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]));  // _ZNK11CVPDataBase10getValPosYEv (float result)
  v[1] = v[0];
  x[0] = sp + (4);
  x[1] = sp;
  v[0] = v[8];
  if ((uint32_t)x[21] == 0) goto L_31ce7c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef274UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu16Ps1ToCocosPosXY2EffRfS0_
  goto L_31ce80;
L_31ce7c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef11cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu15Ps1ToCocosPosXYEffRfS0_
L_31ce80:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp) + 4), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x437a0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[0] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0xc000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x44330000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
L_31cea8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1440UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[22] = (uint64_t)t; }
  if (x[21] != 0) goto L_31ced0;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31ced0:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase18getIsNowAutoSavingEv
  if ((uint32_t)x[22] == 0) goto L_31cf24;
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_31cf5c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cefc;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cefc:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3224f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase18setIsNowAutoSavingEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e74d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE4PlayEb
  goto L_31cf5c;
L_31cf24:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31cf5c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31cf44;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31cf44:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3224f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase18setIsNowAutoSavingEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_31cf5c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_31cf84;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a966cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw5beginEv
  x[1] = (uint32_t)(0xffULL);
  goto L_31cfd0;
L_31cf84:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (84))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_31cfdc;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (84))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a966cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw5beginEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (84))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x42700000ULL);
  x[9] = (uint32_t)(0x437f0000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)(0xffULL);
  x[1] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
L_31cfd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a96c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw8drawFillEj
L_31cfdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[26] = (uint64_t)t; }
  if (x[0] == 0) goto L_31d090;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc3acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog6updateEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[22] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  if (x[22] != 0) goto L_31d010;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[24]), &t, 8); }
L_31d010:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3230c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase13getIsPspMovieEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31d118;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_31d034;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogD1Ev
  x[0] = x[21];
  lift_delete((void *)x[0]);
L_31d034:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (56))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_31da68;
L_31d040:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d49c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10VirtualPad14setLockPadModeEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31d078;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31d078:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3230a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase24setOpeningSkipDialogFlagEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_31d144;
  goto L_31d544;
L_31d090:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (73))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31d544;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31d0b4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31d0b4:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32203cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase18getOpeningSkipFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31d2cc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31d0dc;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31d0dc:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322680UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15getFBackLogModeEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (74))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31d340;
  if ((uint32_t)x[8] != 0) goto L_31d360;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (74))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31d37c;
  goto L_31d368;
L_31d118:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31d320;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31d30c;
  if ((uint32_t)x[21] != 0) goto L_31d13c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (64))), &t, 4); }
L_31d13c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_31d544;
L_31d144:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31d544;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_31d164;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogD1Ev
  x[0] = x[21];
  lift_delete((void *)x[0]);
L_31d164:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (56))), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_31d4cc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31d9e0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31d544;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d19c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31d19c:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32307cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase26setEnterCampFadeInSkipOnceEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d1c4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31d1c4:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322030UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase18setOpeningSkipFlagEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d1ec;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31d1ec:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322068UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase20setOpeningSkipSwitchEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d214;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31d214:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322044UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase19setIsPushSkipButtonEb
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (73))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d240;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[26]), &t, 8); }
L_31d240:;
  x[1] = (uint32_t)(0x6ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager7GetSSBPEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e524cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP11DestroySSAEEPNS_10StInfoSSAEE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d270;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31d270:;
  x[1] = (uint32_t)(0xffffffffffffff9cULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x321f94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase18SetCurrentSaveSlotEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d298;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31d298:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322e50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase19setCampFastLoadFlagEb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31d54c;
  goto L_31da34;
L_31d2b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31cea8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (72))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  goto L_31cea8;
L_31d2cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d2e8;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[26]), &t, 8); }
L_31d2e8:;
  x[1] = (uint32_t)(0x6ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager7GetSSBPEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e524cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP11DestroySSAEEPNS_10StInfoSSAEE
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (73))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31d54c;
  goto L_31da34;
L_31d30c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
  x[8] = (uint32_t)(0x1ULL);
  goto L_31d330;
L_31d320:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
  x[8] = (uint32_t)(0x2ULL);
L_31d330:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (64))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_31d144;
  goto L_31d544;
L_31d340:;
  if ((uint32_t)x[8] == 0) goto L_31d360;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (74))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
L_31d360:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_31d37c;
L_31d368:;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_31d37c:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3230c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase13getIsPspMovieEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (75))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31d3b0;
  if ((uint32_t)x[8] != 0) goto L_31d3d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (75))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
  goto L_31d3d0;
L_31d3b0:;
  if ((uint32_t)x[8] == 0) goto L_31d3d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (75))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
L_31d3d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_31d544;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_31dc18;
L_31d3e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[21] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d1854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10VirtualPad10setPadModeENS_8PAD_MODEE
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_31dcf0;
L_31d400:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d49c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10VirtualPad14setLockPadModeEb
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)(0x44200000ULL);
  x[8] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x43c80000ULL);
  x[2] = (uint32_t)(0x10aULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0x10000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  v[2] = v[0];
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5648UL)), 8); x[8] = (uint64_t)t; }
  x[5] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8]) + 8), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (56))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bf040UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog28createLittleLine3YesNoButtonEPKcS1_S1_ii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31d4bc;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31d4bc:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3230a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase24setOpeningSkipDialogFlagEb
  goto L_31da34;
L_31d4cc:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)(0x44200000ULL);
  x[8] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x43c80000ULL);
  x[2] = (uint32_t)(0x10aULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0x10000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  v[2] = v[0];
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1080UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (56))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bee80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog28createLittleLine1YesNoButtonEPKcii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
L_31d544:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_31da34;
L_31d54c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (28))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (24))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_31da34;
  x[10] = 0x31d578ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8ca9b8UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8ca9b8UL);
  switch (x[10]) { case 0x31d578ULL: goto L_31d578; case 0x31d634ULL: goto L_31d634; case 0x31d6f0ULL: goto L_31d6f0; case 0x31d7acULL: goto L_31d7ac; case 0x31d868ULL: goto L_31d868; case 0x31d924ULL: goto L_31d924; case 0x31da34ULL: goto L_31da34; default: abort(); }  // jump table
L_31d578:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31df68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10FieldScene9localExitEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x28ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x318034UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10TitleSceneC1Ev
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dfd58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib15Lib_TaskManager8addSceneEiPNS0_10TaskObjectE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[21] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31da34;
  x[22] = 0ULL;
  goto L_31d5e8;
L_31d5c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  x[19] = 0ULL;
  x[9] = x[20] + (x[24] << 3);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[21] + (16))), &t, 8); }
L_31d5d8:;
  x[22] = x[22] + (1);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_31da34;
L_31d5e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31d5d8;
  if (x[19] == 0) goto L_31d60c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
L_31d60c:;
  x[10] = x[8] + (x[22] << 3);
  x[10] = x[10] - x[8];
  x[20] = x[8] + x[10];
  x[1] = x[20] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[24] = (uint64_t)((int64_t)x[2] >> 3);
  if (fz) goto L_31d5c8;
  x[0] = x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_31d5c8;
L_31d634:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31df68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10FieldScene9localExitEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x20ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x319340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CampSceneC1Ev
  x[1] = (uint32_t)(0x4ULL);
  x[0] = x[21];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dfd58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib15Lib_TaskManager8addSceneEiPNS0_10TaskObjectE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[21] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31da34;
  x[22] = 0ULL;
  goto L_31d6a4;
L_31d684:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  x[19] = 0ULL;
  x[9] = x[20] + (x[24] << 3);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[21] + (16))), &t, 8); }
L_31d694:;
  x[22] = x[22] + (1);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_31da34;
L_31d6a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31d694;
  if (x[19] == 0) goto L_31d6c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
L_31d6c8:;
  x[10] = x[8] + (x[22] << 3);
  x[10] = x[10] - x[8];
  x[20] = x[8] + x[10];
  x[1] = x[20] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[24] = (uint64_t)((int64_t)x[2] >> 3);
  if (fz) goto L_31d684;
  x[0] = x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_31d684;
L_31d6f0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31df68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10FieldScene9localExitEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x20ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31e9d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10StaffSceneC1Ev
  x[1] = (uint32_t)(0x8ULL);
  x[0] = x[21];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dfd58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib15Lib_TaskManager8addSceneEiPNS0_10TaskObjectE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[21] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31da34;
  x[22] = 0ULL;
  goto L_31d760;
L_31d740:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  x[19] = 0ULL;
  x[9] = x[20] + (x[24] << 3);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[21] + (16))), &t, 8); }
L_31d750:;
  x[22] = x[22] + (1);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_31da34;
L_31d760:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31d750;
  if (x[19] == 0) goto L_31d784;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
L_31d784:;
  x[10] = x[8] + (x[22] << 3);
  x[10] = x[10] - x[8];
  x[20] = x[8] + x[10];
  x[1] = x[20] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[24] = (uint64_t)((int64_t)x[2] >> 3);
  if (fz) goto L_31d740;
  x[0] = x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_31d740;
L_31d7ac:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31df68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10FieldScene9localExitEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x40ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x316b08UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11WldMapSceneC1Ev
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[21];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dfd58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib15Lib_TaskManager8addSceneEiPNS0_10TaskObjectE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[21] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31da34;
  x[22] = 0ULL;
  goto L_31d81c;
L_31d7fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  x[19] = 0ULL;
  x[9] = x[20] + (x[24] << 3);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[21] + (16))), &t, 8); }
L_31d80c:;
  x[22] = x[22] + (1);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_31da34;
L_31d81c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31d80c;
  if (x[19] == 0) goto L_31d840;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
L_31d840:;
  x[10] = x[8] + (x[22] << 3);
  x[10] = x[10] - x[8];
  x[20] = x[8] + x[10];
  x[1] = x[20] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[24] = (uint64_t)((int64_t)x[2] >> 3);
  if (fz) goto L_31d7fc;
  x[0] = x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_31d7fc;
L_31d868:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31df68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10FieldScene9localExitEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x60ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x319b68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12MiniMapSceneC1Ev
  x[1] = (uint32_t)(0x5ULL);
  x[0] = x[21];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dfd58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib15Lib_TaskManager8addSceneEiPNS0_10TaskObjectE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[21] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31da34;
  x[22] = 0ULL;
  goto L_31d8d8;
L_31d8b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  x[19] = 0ULL;
  x[9] = x[20] + (x[24] << 3);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[21] + (16))), &t, 8); }
L_31d8c8:;
  x[22] = x[22] + (1);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_31da34;
L_31d8d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31d8c8;
  if (x[19] == 0) goto L_31d8fc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
L_31d8fc:;
  x[10] = x[8] + (x[22] << 3);
  x[10] = x[10] - x[8];
  x[20] = x[8] + x[10];
  x[1] = x[20] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[24] = (uint64_t)((int64_t)x[2] >> 3);
  if (fz) goto L_31d8b8;
  x[0] = x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_31d8b8;
L_31d924:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31df68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10FieldScene9localExitEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x20ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31b82cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11BattleSceneC1Ev
  x[1] = (uint32_t)(0x6ULL);
  x[0] = x[21];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dfd58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib15Lib_TaskManager8addSceneEiPNS0_10TaskObjectE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[21] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_31da34;
  x[22] = 0ULL;
  goto L_31d994;
L_31d974:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  x[19] = 0ULL;
  x[9] = x[20] + (x[24] << 3);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[21] + (16))), &t, 8); }
L_31d984:;
  x[22] = x[22] + (1);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_31da34;
L_31d994:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31d984;
  if (x[19] == 0) goto L_31d9b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (8))) + 8), 8); x[9] = (uint64_t)t; }
L_31d9b8:;
  x[10] = x[8] + (x[22] << 3);
  x[10] = x[10] - x[8];
  x[20] = x[8] + x[10];
  x[1] = x[20] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[24] = (uint64_t)((int64_t)x[2] >> 3);
  if (fz) goto L_31d974;
  x[0] = x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_31d974;
L_31d9e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_31ddc8;
L_31d9e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d49c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10VirtualPad14setLockPadModeEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_31da20;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_31da20:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3230a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase24setOpeningSkipDialogFlagEb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_31d54c;
L_31da34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_31dea0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); v[8] = (u128)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_31da68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_31d040;
  x[9] = (uint32_t)(0xffffffff80808080ULL);
  x[10] = (uint32_t)(0x43f00000ULL);
  x[8] = x[28] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (26))), &t, 4); }
  x[9] = x[20];
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (144))), &t, 4); }
  x[10] = x[20] + (340);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[20] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9] + (248)), &t, 16); }
  x[9] = x[9] + (248);
  x[8] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
  x[8] = x[20] + (349);
  x[9] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[20] + (356);
  x[9] = x[20] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_31d040;
L_31db40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_31ca7c;
  x[9] = (uint32_t)(0xffffffff80808080ULL);
  x[10] = (uint32_t)(0x43f00000ULL);
  x[8] = x[28] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (26))), &t, 4); }
  x[9] = x[20];
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (144))), &t, 4); }
  x[10] = x[20] + (340);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[20] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9] + (248)), &t, 16); }
  x[9] = x[9] + (248);
  x[8] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
  x[8] = x[20] + (349);
  x[9] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[20] + (356);
  x[9] = x[20] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_31ca7c;
L_31dc18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_31d3e4;
  x[9] = (uint32_t)(0xffffffff80808080ULL);
  x[10] = (uint32_t)(0x43f00000ULL);
  x[8] = x[28] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (26))), &t, 4); }
  x[9] = x[20];
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (144))), &t, 4); }
  x[10] = x[20] + (340);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[20] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9] + (248)), &t, 16); }
  x[9] = x[9] + (248);
  x[8] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
  x[8] = x[20] + (349);
  x[9] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[20] + (356);
  x[9] = x[20] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_31d3e4;
L_31dcf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_31d400;
  x[9] = (uint32_t)(0xffffffff80808080ULL);
  x[10] = (uint32_t)(0x43f00000ULL);
  x[8] = x[28] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (26))), &t, 4); }
  x[9] = x[21];
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[21] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[21] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (144))), &t, 4); }
  x[10] = x[21] + (340);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[21] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9] + (248)), &t, 16); }
  x[9] = x[9] + (248);
  x[8] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
  x[8] = x[21] + (349);
  x[9] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[21] + (356);
  x[9] = x[21] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[21];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_31d400;
L_31ddc8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_31d9e8;
  x[9] = (uint32_t)(0xffffffff80808080ULL);
  x[10] = (uint32_t)(0x43f00000ULL);
  x[8] = x[28] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (26))), &t, 4); }
  x[9] = x[20];
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (144))), &t, 4); }
  x[10] = x[20] + (340);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[20] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9] + (248)), &t, 16); }
  x[9] = x[9] + (248);
  x[8] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
  x[8] = x[20] + (349);
  x[9] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[20] + (356);
  x[9] = x[20] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_31d9e8;
L_31dea0:;
  abort();
  goto L_31df40;
L_31df40:;
  x[19] = x[0];
  x[0] = x[21];
  goto L_31df5c;
L_31df5c:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_31c97c(0x31c97cUL, (void *)&asm_31c97c);
