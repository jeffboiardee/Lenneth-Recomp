#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN13CButtonAttack6ActionEv @ 0x346624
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

static lift_x01 asm_346624(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(sp + (-112)), &t, 8); }
  sp = sp + (-112);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[25] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_346670;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_346670:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df6b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z29Lib_GameManager_isModeIPhoneXv
  x[8] = (uint32_t)(0xffffffffc2000000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[9] = (u128)(uint64_t)(0ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((!fz) ? lift_f32(v[0]) : lift_f32(v[9]));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (408))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (396))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3466b4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_3466b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (376))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (380))), 4); v[0] = (u128)t; }
  v[8] = (u128)(uint64_t)(0x3f800000ULL);
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[23] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[2] = lift_fbits((fz) ? lift_f32(v[8]) : lift_f32(v[9]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[24] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)(0x3e000000ULL);
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  x[8] = (uint32_t)(0x18ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (380))), &t, 4); }
  x[8] = x[23] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_346c04;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_346708;
  x[20] = (uint32_t)(0x1ULL);
  goto L_346714;
L_346708:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  x[20] = (uint32_t)((uint32_t)x[0]);
L_346714:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8008UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7IsTouchEPNS_8StSprVecE
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_34672c;
  x[22] = (uint32_t)(0x1ULL);
  goto L_34673c;
L_34672c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8008UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7IsTouchEPNS_8StSprVecE
  x[22] = (uint32_t)((uint32_t)x[0]);
L_34673c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8044UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsTriggerEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_346750;
  x[21] = (uint32_t)(0x1ULL);
  goto L_34675c;
L_346750:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8044UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsTriggerEv
  x[21] = (uint32_t)((uint32_t)x[0]);
L_34675c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f68UL)), 8); x[26] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_346788;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_3467d0;
  x[27] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (384))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (387))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_346814;
  goto L_3467dc;
L_346788:;
  x[8] = (uint32_t)(0ULL);
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_346798;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (384))), &t, 1); }
L_346798:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_346c44;
L_3467a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_34688c;
  x[11] = 0x3467c4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e2f38UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x8e2f38UL);
  switch (x[11]) { case 0x3467c4ULL: goto L_3467c4; case 0x3468b0ULL: goto L_3468b0; case 0x346934ULL: goto L_346934; case 0x346950ULL: goto L_346950; case 0x346960ULL: goto L_346960; default: abort(); }  // jump table
L_3467c4:;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (412))), &t, 4); }
  goto L_346940;
L_3467d0:;
  x[27] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_346814;
L_3467dc:;
  x[0] = (uint32_t)(0x74ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[0]), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (20))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (36))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (52))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (63))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[26]), &t, 8); }
L_346814:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (8))) + 0), 4); v[9] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (8))) + 4), 4); v[10] = (u128)t; }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee89cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor6IsPushEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (428))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 4); v[0] = (u128)t; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[9] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[10] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[3] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  x[8] = (uint32_t)((uint32_t)x[22] | (uint32_t)x[0]);
  v[2] = lift_fbits(__builtin_sqrt(lift_f32(v[2])));
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_34686c;
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_346c34;
  x[8] = (uint32_t)(0x42f00000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[2]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_346884;
  goto L_346c34;
L_34686c:;
  x[8] = (uint32_t)(0x42a00000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[2]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_346c2c;
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_346c28;
L_346884:;
  x[27] = (uint32_t)(0x1ULL);
  goto L_346c2c;
L_34688c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (412))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (384))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (387))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (412))), &t, 4); }
L_3468a0:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (364))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3469a8;
  goto L_346994;
L_3468b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_34698c;
  x[8] = x[19] + (385);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_34698c;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (384))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (387))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (364))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_346918;
  x[0] = (uint32_t)(0x74ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[0]), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (20))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (36))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (52))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (63))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[26]), &t, 8); }
L_346918:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); v[0] = (u128)t; }
  x[8] = x[19] + (428);
  v[0] = lift_vf1(0, v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3469a8;
  goto L_346994;
L_346934:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_346c50;
  x[8] = (uint32_t)(0x2ULL);
L_346940:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (364))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3469a8;
  goto L_346994;
L_346950:;
  x[8] = (uint32_t)(0x5ULL);
  x[9] = x[19] + (385);
  x[10] = (uint32_t)(0x101ULL);
  goto L_346984;
L_346960:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (452))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_346978;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_346978:;
  x[8] = (uint32_t)(0x5ULL);
  x[9] = x[19] + (385);
  x[10] = (uint32_t)(0x1ULL);
L_346984:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (364))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
L_34698c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3469a8;
L_346994:;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_3469a8:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager12IsChanceTimeEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3469dc;
  x[8] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (444))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x346c84UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CButtonAttack16actionChanceTimeEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_346a00;
L_3469cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (387))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_346a00;
  v[1] = (u128)(uint64_t)(0x41000000ULL);
  goto L_346a04;
L_3469dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (444))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3469f0;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (444))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (364))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (384))), &t, 4); }
L_3469f0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x346d58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CButtonAttack13actionDefaultEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_3469cc;
L_346a00:;
  v[1] = (u128)(uint64_t)(0ULL);
L_346a04:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[9] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0x41200000ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (352))), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_346a34;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (360))), 4); v[2] = (u128)t; }
  x[9] = (uint32_t)(0x44000000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (411))), &t, 1); }
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  goto L_346a74;
L_346a34:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (360))), 4); v[2] = (u128)t; }
  v[3] = (u128)(uint64_t)(0ULL);
  v[4] = (u128)(uint64_t)(0xbf800000ULL);
  x[9] = (uint32_t)(0x44000000ULL);
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  { double a = lift_f32(v[3]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[19] + (360))), &t, 4); }
  if ((!fz && fn == fv)) goto L_346a74;
  { double a = lift_f32(v[3]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = (u128)(uint64_t)(0ULL);
  if (fn) goto L_346a74;
  v[2] = v[3];
L_346a74:;
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[19] + (360))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (352))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (410))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_346aa8;
  x[8] = (uint32_t)(0x18ULL);
  x[8] = x[24] + x[23] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_346aa8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (387))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_346aa8;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
L_346aa8:;
  x[8] = (uint32_t)(0x18ULL);
  x[8] = x[24] + x[23] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (4))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (4))) + 4), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (372))), 4); v[3] = (u128)t; }
  v[4] = (u128)(uint64_t)(0x41a00000ULL);
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[1]) / lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[3]) + lift_f32(v[1])));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[19] + (368))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (372))), &t, 4); }
  if (!fn) goto L_346af0;
  x[8] = (uint32_t)(0xd70aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3c230000ULL);
  goto L_346b00;
L_346af0:;
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_346b0c;
  x[8] = (uint32_t)(0xd70aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xbc230000ULL);
L_346b00:;
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (372))), &t, 4); }
L_346b0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (388))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_346b6c;
  if ((uint32_t)x[8] != 0) goto L_346bd8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (440))), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)(0ULL);
  x[8] = (uint32_t)(0xd70aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xbc230000ULL);
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (440))), &t, 4); }
  if ((!fz && fn == fv)) goto L_346b5c;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[8] = (u128)(uint64_t)(0ULL);
  if (fn) goto L_346b5c;
  v[8] = v[0];
L_346b5c:;
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[19] + (440))), &t, 4); }
  x[1] = (uint32_t)(0x1ULL);
  goto L_346bb8;
L_346b6c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (440))), 4); v[2] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  x[8] = (uint32_t)(0xd70aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3c230000ULL);
  v[3] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[3]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (440))), &t, 4); }
  if ((!fz && fn == fv)) goto L_346bac;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = (u128)(uint64_t)(0ULL);
  if (fn) goto L_346bac;
  v[1] = v[0];
L_346bac:;
  x[1] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (440))), &t, 4); }
L_346bb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (5))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (5))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (6))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_346bd8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xcULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (440))), 4); v[1] = (u128)t; }
  x[8] = x[8] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e2fe8UL) + (x[8] << 0))), 8); v[0] = (u128)t; }
  v[2] = lift_vf(3, v[0], v[0], 2);
  v[1] = lift_vf(1, v[2], lift_vsplat((uint32_t)(v[1] >> (32 * 0)), 2), 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (144))), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e2fe8UL);
L_346c04:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[10] = (u128)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_346c28:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (364))), &t, 4); }
L_346c2c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (384))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (387))), &t, 1); }
L_346c34:;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_3467a0;
L_346c44:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (384))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (387))), &t, 1); }
  goto L_3467a0;
L_346c50:;
  if ((uint32_t)x[8] == 0) goto L_3468a0;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_346c60;
  x[8] = (uint32_t)(0x4ULL);
  goto L_346940;
L_346c60:;
  x[8] = (uint32_t)(0x3ULL);
  goto L_346940;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_346624(0x346624UL, (void *)&asm_346624);
