#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// png_combine_row @ 0x86bc18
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

static lift_x01 asm_86bc18(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-64)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-64)) + 8), &t, 8); }
  sp = sp + (-64);
  x[7] = x[0];
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (560))), 4); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (695))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (608))), 8); x[5] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[6]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (685))), 1); x[9] = (uint64_t)t; }
  x[5] = x[5] + (1);
  if ((uint32_t)x[3] == 0) goto L_86c118;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (648))), 8); x[4] = (uint64_t)t; }
  if (x[4] == 0) goto L_86bc6c;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_86bd38;
  x[19] = (uint32_t)((uint32_t)x[3] >> 3);
  x[19] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[19] * (uint64_t)(uint32_t)(uint32_t)x[6]);
L_86bc64:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86be28;
L_86bc6c:;
  if (x[8] == 0) goto L_86c108;
  x[4] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[6]);
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)(0x7ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[19] = (uint64_t)r; }
  if (!fz) goto L_86bcf8;
  x[20] = (uint32_t)(0x0ULL);
  x[21] = 0x0ULL;
L_86bc84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (684))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_86bcac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 1) & 1) == 0) goto L_86bcac;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_86bcac;
  x[10] = (uint32_t)((uint32_t)x[9] & 0x1ULL);
  if ((uint32_t)x[2] == 0) goto L_86bd70;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86bd68;
L_86bcac:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_86bd28;
  x[3] = (uint32_t)((uint32_t)x[3] >> 3);
  x[2] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[3] * (uint64_t)(uint32_t)(uint32_t)x[6]);
L_86bcbc:;
  x[0] = x[1];
  x[1] = x[5];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_86bcc8:;
  if (x[21] == 0) goto L_86bce4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[19]);
  x[0] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[3] & ~(uint32_t)x[2]);
  x[3] = (uint32_t)((uint32_t)x[3] | (uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[21]), &t, 1); }
L_86bce4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_86bcf8:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_86bd54;
  x[0] = (uint32_t)((uint32_t)x[3] >> 3);
  x[4] = 0xffffffffffffffffULL;
  x[0] = x[4] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[6]);
L_86bd0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7] + (364))), 4); x[4] = (uint64_t)t; }
  x[21] = x[1] + x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[0] << 0))), 1); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[4] >> 16) & 1) == 0) goto L_86bd48;
  x[0] = (uint32_t)(0xffULL);
  x[19] = (uint32_t)((uint32_t)x[0] << ((uint32_t)x[19] & 31));
  goto L_86bc84;
L_86bd28:;
  x[0] = 0x7ULL;
  x[2] = x[0] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[6] * (uint64_t)(uint32_t)(uint32_t)x[3]);
  x[2] = x[2] >> 3;
  goto L_86bcbc;
L_86bd38:;
  x[19] = 0x7ULL;
  x[19] = x[19] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[6] * (uint64_t)(uint32_t)(uint32_t)x[3]);
  x[19] = x[19] >> 3;
  goto L_86bc64;
L_86bd48:;
  x[0] = (uint32_t)(0xffULL);
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[19] & 31)));
  goto L_86bc84;
L_86bd54:;
  x[0] = 0x7ULL;
  x[0] = x[0] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[6] * (uint64_t)(uint32_t)(uint32_t)x[3]);
  x[0] = x[0] >> 3;
  x[0] = x[0] + (-1);
  goto L_86bd0c;
L_86bd68:;
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_86bcac;
  x[10] = (uint32_t)((uint32_t)x[2]);
L_86bd70:;
  x[4] = (uint32_t)((uint32_t)x[9] + (1));
  x[11] = (uint32_t)(0x3ULL);
  x[4] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[4] >> 1));
  x[4] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[4] & 31));
  x[10] = (uint32_t)((uint32_t)x[4] & 0x7ULL);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_86bce4;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_86be38;
  x[4] = (uint32_t)(0x8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(((uint32_t)x[3]) ? ((uint32_t)x[4] / (uint32_t)x[3]) : 0);
  if ((((uint32_t)x[0] >> 16) & 1) == 0) goto L_86bf20;
  if ((uint32_t)x[2] == 0) goto L_86bfcc;
  if (fz) goto L_86c0f8;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
L_86bdb8:;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[2] = (x[9] >> 1) & 0x7fULL;
  x[0] = x[0] + (x[0] << 1);
  x[2] = x[0] + x[2];
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x966e70UL) + (x[2] << 2))), 4); x[3] = (uint64_t)t; }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x966e70UL);
  goto L_86be08;
L_86bdd8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[5]), 1); x[9] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] & ~(uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[9]);
  x[2] = (uint32_t)((uint32_t)x[2] | (uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[1]), &t, 1); }
L_86bdf4:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_86bcc8;
  x[8] = x[8] - x[4];
  x[1] = x[1] + (1);
  x[5] = x[5] + (1);
L_86be08:;
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[0] = (uint64_t)r; }
  x[3] = (uint32_t)(({ uint32_t v_ = (uint32_t)(uint32_t)x[3]; unsigned r_ = (8); r_ ? (uint32_t)((v_ >> r_) | (v_ << (32 - r_))) : v_; }));
  if (fz) goto L_86bdf4;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86bdd8;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[5]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 1); }
  goto L_86bdf4;
L_86be28:;
  x[0] = x[7];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x967478UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_error
L_86be38:;
  x[0] = (uint32_t)((uint32_t)x[3] & 0x7ULL);
  if ((uint32_t)x[0] != 0) goto L_86c17c;
  x[0] = (uint32_t)((uint32_t)x[3] >> 3);
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[19] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[0]);
  x[6] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[6]);
  x[8] = x[1] + x[19];
  x[21] = x[6] - x[19];
  x[19] = x[5] + x[19];
  if ((uint32_t)x[2] == 0) goto L_86be78;
  x[3] = (uint32_t)(0x6ULL);
  x[3] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[9]);
  x[3] = (uint32_t)((uint32_t)x[3] >> 1);
  x[3] = (uint32_t)((uint32_t)x[0] << ((uint32_t)x[3] & 31));
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[3] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((fc) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[21]));
L_86be78:;
  x[1] = (uint32_t)(0x7ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[9]);
  x[5] = (uint32_t)((uint32_t)x[9] >> 1);
  x[5] = (uint32_t)((uint32_t)x[0] << ((uint32_t)x[5] & 31));
  if (fz) goto L_86c060;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86c000;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86bf58;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_86c09c;
  x[0] = x[19] | x[8];
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_86c09c;
  x[1] = (uint32_t)((uint32_t)x[3] | (uint32_t)x[5]);
  if ((((uint32_t)x[1] >> 0) & 1) != 0) goto L_86c09c;
  x[0] = x[0] & 0x3ULL;
  if (x[0] != 0) goto L_86c124;
  x[1] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  if ((uint32_t)x[1] != 0) goto L_86c124;
  x[0] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[3]);
  x[22] = (uint32_t)((uint32_t)x[3]);
  x[0] = x[0] & 0xfffffffcULL;
L_86bed4:;
  x[1] = (uint32_t)((uint32_t)x[3]);
L_86bed8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[2] = (uint64_t)t; }
  x[19] = x[19] + (4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[8] + (4);
  if (!fz) goto L_86bed8;
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_86bce4;
  x[21] = x[21] - x[5];
  x[8] = x[8] + x[0];
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[19] + x[0];
  if (fc) goto L_86bed4;
  x[0] = 0x0ULL;
L_86bf08:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (x[0] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (x[0] << 0))), &t, 1); }
  x[0] = x[0] + (1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86bf08;
  goto L_86bce4;
L_86bf20:;
  if ((uint32_t)x[2] == 0) goto L_86bf98;
  if (fz) goto L_86c0f0;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
L_86bf34:;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[9] = (x[9] >> 1) & 0x7fULL;
  x[0] = x[0] + (x[0] << 1);
  x[0] = x[0] + x[9];
  x[0] = x[0] + (9);
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x966e70UL) + (x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x966e70UL);
  goto L_86be08;
L_86bf58:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[5]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_86bce4;
  x[0] = x[21] - x[3];
  x[5] = 0x0ULL;
  x[1] = x[19] + x[3];
  x[8] = x[8] + x[3];
L_86bf7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[5] << 0))), 1); x[4] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[8] + (x[5] << 0))), &t, 1); }
  x[0] = x[0] - x[3];
  x[5] = x[5] + x[3];
  if ((fc && !fz)) goto L_86bf7c;
  goto L_86bce4;
L_86bf98:;
  if (fz) goto L_86c100;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
L_86bfa8:;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[2] = x[0] << 3;
  x[0] = x[2] - (x[0] << 1);
  x[9] = x[0] + ((uint64_t)(uint8_t)(uint32_t)x[9] << 0);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x966e70UL) + (x[9] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (152))), 4); x[3] = (uint64_t)t; }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x966e70UL);
  goto L_86be08;
L_86bfcc:;
  if (fz) goto L_86c0e8;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
L_86bfdc:;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[2] = x[0] << 3;
  x[0] = x[2] - (x[0] << 1);
  x[9] = x[0] + ((uint64_t)(uint8_t)(uint32_t)x[9] << 0);
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x966ec0UL) + (x[9] << 2))), 4); x[3] = (uint64_t)t; }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x966ec0UL);
  goto L_86be08;
L_86c000:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[5]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (2))), &t, 1); }
  if ((!fc || fz)) goto L_86bce4;
  x[5] = x[19] + x[4];
  x[1] = x[8] + x[4];
  x[21] = x[21] - x[4];
L_86c030:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[5]), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[1]), &t, 1); }
  x[21] = x[21] - x[4];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (1))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (2))), 1); x[0] = (uint64_t)t; }
  x[5] = x[5] + x[4];
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (2))), &t, 1); }
  x[1] = x[1] + x[4];
  if ((fc && !fz)) goto L_86c030;
  goto L_86bce4;
L_86c060:;
  x[3] = (uint32_t)((uint32_t)x[5]);
L_86c064:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[8]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (1))), &t, 1); }
  if ((!fc || fz)) goto L_86bce4;
  x[21] = x[21] - x[3];
  x[19] = x[19] + x[3];
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + x[3];
  if ((fc && !fz)) goto L_86c064;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[8]), &t, 1); }
  goto L_86bce4;
L_86c09c:;
  x[20] = (uint32_t)((uint32_t)x[5]);
  x[22] = (uint32_t)((uint32_t)x[3]);
  x[23] = x[21] - x[20];
  goto L_86c0c8;
L_86c0ac:;
  x[21] = x[21] - x[20];
  x[0] = (uint32_t)((uint32_t)x[23]);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[19] + x[20];
  x[8] = x[8] + x[20];
  x[22] = ((fc && !fz)) ? (uint64_t)x[0] : (uint64_t)(x[22]);
  x[23] = x[23] - x[20];
L_86c0c8:;
  x[0] = x[8];
  x[1] = x[19];
  x[2] = x[22];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[0];
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_86c0ac;
  goto L_86bce4;
L_86c0e8:;
  x[0] = (uint32_t)(0x0ULL);
  goto L_86bfdc;
L_86c0f0:;
  x[0] = (uint32_t)(0x0ULL);
  goto L_86bf34;
L_86c0f8:;
  x[0] = (uint32_t)(0x0ULL);
  goto L_86bdb8;
L_86c100:;
  x[0] = (uint32_t)(0x0ULL);
  goto L_86bfa8;
L_86c108:;
  x[0] = x[7];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9674a0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_error
L_86c118:;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x967458UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_error
L_86c124:;
  x[2] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[3]);
  x[2] = x[2] & 0xfffffffeULL;
L_86c130:;
  x[0] = x[3];
L_86c134:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[1] = (uint64_t)t; }
  x[19] = x[19] + (2);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[0] = (uint64_t)r; }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)(x[8]), &t, 2); }
  x[8] = x[8] + (2);
  if (!fz) goto L_86c134;
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_86bce4;
  x[21] = x[21] - x[5];
  x[8] = x[8] + x[2];
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[19] + x[2];
  if (fc) goto L_86c130;
  x[0] = 0x0ULL;
L_86c164:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (x[0] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (x[0] << 0))), &t, 1); }
  x[0] = x[0] + (1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86c164;
  goto L_86bce4;
L_86c17c:;
  x[0] = x[7];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9674c0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_error
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_png_combine_row(long param_1,byte *param_2,int param_3) LIFT_C_LABEL("png_combine_row");
void lift_c_png_combine_row(long param_1,byte *param_2,int param_3)
{
  asm_86bc18((uint64_t)param_1, (uint64_t)(uintptr_t)param_2, (uint64_t)param_3, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_86bc18(0x86bc18UL, (void *)&asm_86bc18);
