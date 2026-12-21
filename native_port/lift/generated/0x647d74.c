#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z11Load_ToVramPKvii @ 0x547d74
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

static lift_x01 asm_547d74(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(sp + (-96)), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548100;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[10] = (uint64_t)t; }
  x[22] = x[0] + (8);
  x[19] = x[0];
  x[9] = x[22];
  x[8] = (uint32_t)((uint32_t)x[10] & 0x8ULL);
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_547dbc;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[9] = (uint64_t)t; }
  x[9] = x[22] + x[9];
L_547dbc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[1] >> 2) & 0x3fULL);
  x[23] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_547f00;
  x[12] = 0x547df4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914a66UL) + (x[10] << 0))), 1); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[24] = (uint32_t)((uint32_t)x[23]);
  x[25] = (uint32_t)((uint32_t)x[23]);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x914a66UL);
  switch (x[12]) { case 0x547df4ULL: goto L_547df4; case 0x547e20ULL: goto L_547e20; case 0x547e50ULL: goto L_547e50; case 0x547e74ULL: goto L_547e74; case 0x547eb4ULL: goto L_547eb4; case 0x547f08ULL: goto L_547f08; default: abort(); }  // jump table
L_547df4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[25] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 25) & 0x3fULL);
  x[11] = (uint32_t)((uint32_t)x[11] >> 23);
  x[10] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[25] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 0));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 48)) >> 56));
  goto L_547ea0;
L_547e20:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  x[13] = x[10] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914aa0UL) + (x[13] << 0))), 4); x[24] = (uint64_t)t; }
  x[10] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1);
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914ab0UL) + (x[13] << 0))), 4); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6512))), 2); x[23] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x914ab0UL);
  goto L_547f08;
L_547e50:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  x[10] = x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1);
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914ac0UL) + ((uint64_t)(uint32_t)(uint32_t)x[11] << 2))), 4); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6520))), 2); x[23] = (uint64_t)t; }
  x[25] = (uint32_t)(0x100ULL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x914ac0UL);
  goto L_547f08;
L_547e74:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[25] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[10] + (384));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  x[11] = (uint32_t)((uint32_t)x[11] >> 23);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 25) & 0x3fULL);
  x[11] = (uint32_t)((uint32_t)x[25] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 0));
  x[10] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 48)) >> 56));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
L_547ea0:;
  x[11] = (uint32_t)((uint32_t)x[11] << 4);
  x[23] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_547f08;
  goto L_548100;
L_547eb4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[24] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 23);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 25) & 0x3fULL);
  x[10] = (uint32_t)((uint32_t)x[25] + ((uint64_t)(uint8_t)(uint32_t)x[10] << 0));
  x[8] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 56));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] << 4);
  x[23] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548100;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[8] + (6930))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x8ULL);
  goto L_547f08;
L_547f00:;
  x[24] = (uint32_t)((uint32_t)x[23]);
  x[25] = (uint32_t)((uint32_t)x[23]);
L_547f08:;
  x[10] = x[19] + (12);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (fz) ? (uint64_t)0ULL : (uint64_t)(x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[26] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[1] & 0xfcULL);
  x[9] = (uint32_t)((uint32_t)x[11] & 0x1fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_547f40;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_547f58;
L_547f40:;
  x[9] = x[19] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (fz) ? (uint64_t)0ULL : (uint64_t)(x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x548170UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_548170
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x8ULL);
L_547f58:;
  x[9] = x[19] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[0] = (fz) ? (uint64_t)0ULL : (uint64_t)(x[9]);
  x[2] = (uint32_t)((uint32_t)x[8] + (480));
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f96a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9FLoadClutPKjii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[27];
  x[9] = x[9] + (x[8] << 5);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[9] + (5424))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_548100;
  x[11] = 0x547fa8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914a6dUL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x914a6dUL);
  switch (x[11]) { case 0x547fa8ULL: goto L_547fa8; case 0x548100ULL: goto L_548100; case 0x54811cULL: goto L_54811c; case 0x548124ULL: goto L_548124; default: abort(); }  // jump table
L_547fa8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 5;
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5426))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5428))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5430))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5432))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (5));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5434))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (6));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5436))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (7));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5438))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5440))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5442))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (10));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5444))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (11));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5446))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (12));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5448))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (13));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5450))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (14));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (5452))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (5424))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (15));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5454))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_5480e8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  x[22] = x[22] + x[8];
L_5480e8:;
  x[0] = x[22] + (12);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[5] = (uint32_t)((uint32_t)x[26] << 2);
  x[1] = (uint32_t)(0ULL);
  goto L_548138;
L_548100:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_54811c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  x[22] = x[22] + x[8];
L_548124:;
  x[0] = x[22] + (12);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[5] = (uint32_t)((uint32_t)x[26] << 1);
  x[1] = (uint32_t)(0x1ULL);
L_548138:;
  x[2] = (uint32_t)(0ULL);
  x[6] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f95ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10FLoadTPagePKjiiiiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[23] << 1);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (6448))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_547d74(0x547d74UL, (void *)&asm_547d74);
