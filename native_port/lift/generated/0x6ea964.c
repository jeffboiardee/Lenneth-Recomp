#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Title10LogoTriaceEP10ACTIONDATA @ 0x5ea964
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

static lift_x01 asm_5ea964(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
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
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_5ea9b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91ab80UL)), 8); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x780000ULL);
  x[9] = (uint32_t)(0x60ULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (36))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (32))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5eaca0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Title18LogoSpecialOutInitEP10ACTIONDATA
L_5ea9b8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xd1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5eaac4;
  if (!fz) goto L_5eaa74;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4348UL)), 8); x[20] = (uint64_t)t; }
  x[3] = (uint32_t)(0x18aULL);
  x[4] = (uint32_t)(0xe0ULL);
  x[1] = (uint32_t)(0ULL);
  x[0] = x[20] + (24);
  x[2] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0xe0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f95acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14FSetDefDrawEnvP7DRAWENViiii
  x[2] = (uint32_t)(0xe0ULL);
  x[3] = (uint32_t)(0x18aULL);
  x[4] = (uint32_t)(0xe0ULL);
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9588UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14FSetDefDispEnvP7DISPENViiii
  x[22] = (uint32_t)(0x101ULL);
  x[23] = (uint32_t)(0x1ULL);
  x[0] = x[20] + (152);
  x[2] = (uint32_t)(0xe0ULL);
  x[3] = (uint32_t)(0x18aULL);
  x[4] = (uint32_t)(0xe0ULL);
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (51))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (46))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[20] + (48))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f95acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14FSetDefDrawEnvP7DRAWENViiii
  x[0] = x[20] + (128);
  x[3] = (uint32_t)(0x18aULL);
  x[4] = (uint32_t)(0xe0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9588UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14FSetDefDispEnvP7DISPENViiii
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (174))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[20] + (176))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (179))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (177))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5eb63cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Title24vppspTitleSetDefaultRectEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(x[8]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ed2bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu18VramChangeDispModeE10xpDispMode
L_5eaa74:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8f0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_5eaac4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41323cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17DeleteFadeProcessEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5788UL)), 8); x[20] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5eb590UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Title18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] == 0) goto L_5eac70;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_5eac78;
L_5eaac4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  x[20] = x[19] + (16);
  if ((uint32_t)x[8] == 0) goto L_5eab88;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 2); }
  if ((fz || fn != fv)) goto L_5eabb8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  x[9] = 0ULL;
  goto L_5eab18;
L_5eaaf4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (8))), &t, 2); }
L_5eab00:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 4); }
  x[9] = x[9] + (12);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x180ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5eab3c;
L_5eab18:;
  x[10] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_5eaaf4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5eab00;
  x[11] = (uint32_t)((uint32_t)x[11] + (2));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (4))), &t, 4); }
  goto L_5eab00;
L_5eab3c:;
  x[0] = (uint32_t)(0x100ULL);
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  x[8] = x[19] + (43);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5eabd8;
  x[8] = x[20] + (26);
  x[9] = x[0] + (256);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5eabd8;
  x[8] = 0ULL;
L_5eab64:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 2); x[9] = (uint64_t)t; }
  x[10] = x[0] + x[8];
  x[8] = x[8] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 2); }
  if (!fz) goto L_5eab64;
  goto L_5eac5c;
L_5eab88:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (22))), &t, 2); }
  if (!fz) goto L_5eac78;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5eb534UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Title15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5898UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  goto L_5eac78;
L_5eabb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  goto L_5eac78;
L_5eabd8:;
  x[8] = x[19] + (40);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[0] = r_; }
  x[9] = x[19] + (42);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[1] = r_; }
  x[10] = x[0];
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[10]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[10]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[10]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[10]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[10]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[10]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[10]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[10]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[10]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[10]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[10]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[10]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[10]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[10]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[10]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[10]) + 30), &t, 2); }
  x[10] = x[10] + (32);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[0] = r_; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[1] = r_; }
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[10]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[10]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[10]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[10]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[10]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[10]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[10]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[10]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[10]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[10]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[10]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[10]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[10]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[10]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[10]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[10]) + 30), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[0] = r_; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[1] = r_; }
  x[10] = x[0] + (64);
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[10]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[10]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[10]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[10]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[10]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[10]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[10]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[10]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[10]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[10]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[10]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[10]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[10]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[10]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[10]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[10]) + 30), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[0] = r_; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[1] = r_; }
  x[10] = x[0] + (96);
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[10]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[10]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[10]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[10]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[10]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[10]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[10]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[10]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[10]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[10]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[10]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[10]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[10]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[10]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[10]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[10]) + 30), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[0] = r_; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[1] = r_; }
  x[10] = x[0] + (128);
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[10]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[10]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[10]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[10]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[10]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[10]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[10]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[10]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[10]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[10]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[10]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[10]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[10]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[10]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[10]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[10]) + 30), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[0] = r_; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[1] = r_; }
  x[10] = x[0] + (160);
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[10]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[10]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[10]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[10]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[10]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[10]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[10]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[10]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[10]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[10]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[10]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[10]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[10]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[10]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[10]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[10]) + 30), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[0] = r_; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[1] = r_; }
  x[10] = x[0] + (192);
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[10]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[10]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[10]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[10]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[10]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[10]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[10]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[10]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[10]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[10]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[10]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[10]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[10]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[10]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[10]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[10]) + 30), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[0] = r_; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); u128 r_ = 0; for (int i = 0; i < 8; ++i) r_ |= (u128)t << (16 * i); v[1] = r_; }
  x[8] = x[0] + (224);
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[8]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[8]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[8]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[8]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[8]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[8]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[8]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[8]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[8]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[8]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[8]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[8]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[8]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[8]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[8]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[8]) + 30), &t, 2); }
L_5eac5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  free((void *)x[0]);
  return lift_x01{x[0], x[1]};
L_5eac70:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (8))), &t, 1); }
L_5eac78:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5ea964(0x5ea964UL, (void *)&asm_5ea964);
