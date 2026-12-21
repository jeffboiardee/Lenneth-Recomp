#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// png_free_data @ 0x85116c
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

static lift_x01 asm_85116c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[20] = x[0];
  x[19] = x[1];
  x[22] = (uint32_t)((uint32_t)x[2]);
  x[23] = (uint32_t)((uint32_t)x[3]);
  if (x[0] == 0) goto L_8512f0;
  if (x[1] == 0) goto L_8512f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (160))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  if (x[1] == 0) goto L_8511e0;
  x[3] = (uint32_t)((uint32_t)x[2] & 0x4000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)((uint32_t)x[22]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8511e0;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_851524;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[23];
  x[21] = x[2] << 6;
  x[21] = x[21] - (x[2] << 3);
  x[1] = x[1] + x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[21] = x[0] + x[21];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (8))), &t, 8); }
L_8511e0:;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x2000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_851348;
L_8511ec:;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x100ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_851374;
L_8511f8:;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x80ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_8513b0;
L_851204:;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x10ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_851498;
L_851210:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[1] = (uint64_t)t; }
  if (x[1] == 0) goto L_851224;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x20ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_851304;
L_851224:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (288))), 8); x[1] = (uint64_t)t; }
  if (x[1] == 0) goto L_851264;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x200ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_851264;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8514cc;
  x[21] = (uint64_t)(((int64_t)((uint64_t)x[23] << 32)) >> 32) << 5;
  x[0] = x[20];
  x[1] = x[1] + x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (288))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[21] = x[0] + x[21];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (8))), &t, 8); }
L_851264:;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_851438;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x1000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_851464;
L_85127c:;
  x[0] = (uint32_t)((uint32_t)x[22] & 0x40ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8512d8;
L_851288:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (336))), 8); x[1] = (uint64_t)t; }
  if (x[1] == 0) goto L_8512cc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8512bc;
  x[21] = (uint32_t)(0x0ULL);
L_85129c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(uint32_t)(uint32_t)x[21] << 3))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (336))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_85129c;
L_8512bc:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (336))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
L_8512cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xffff7fffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 4); }
L_8512d8:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8512e8;
  x[0] = (uint32_t)(0xffffffffffffbddfULL);
  x[22] = (uint32_t)((uint32_t)x[22] & (uint32_t)x[0]);
L_8512e8:;
  x[22] = (uint32_t)((uint32_t)x[2] & ~(uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[19] + (284))), &t, 4); }
L_8512f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_851304:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_851584;
  x[21] = (uint64_t)(((int64_t)((uint64_t)x[23] << 32)) >> 32) << 5;
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (x[21] << 0))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[1] + x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[1] = x[0] + x[21];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (x[21] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1] + (16))), &t, 8); }
  goto L_851224;
L_851348:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (184))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xffffffefULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[22] & 0x100ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8511f8;
L_851374:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (320))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (328))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (320))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xffffbfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[22] & 0x80ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (328))), &t, 8); }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_851204;
L_8513b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (248))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (264))), &t, 8); }
  if (x[1] == 0) goto L_851418;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (281))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_85140c;
  x[24] = 0x0ULL;
  x[21] = (uint32_t)(0x0ULL);
L_8513e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (x[24] << 0))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[24] = x[24] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (281))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_8513e8;
L_85140c:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (272))), &t, 8); }
L_851418:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfffffbffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[22] & 0x10ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_851210;
  goto L_851498;
L_851438:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (240))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xffffffbfULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[22] & 0x1000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_85127c;
L_851464:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfffffff7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[22] & 0x40ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8512d8;
  goto L_851288;
L_851498:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (128))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xffffefffULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (136))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_851210;
L_8514cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (296))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_851264;
  if ((fz || fn != fv)) goto L_85150c;
  x[24] = 0x0ULL;
  x[21] = (uint32_t)(0x0ULL);
L_8514e4:;
  x[1] = x[1] + x[24];
  x[0] = x[20];
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[24] = x[24] + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (296))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (288))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_8514e4;
L_85150c:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (296))), &t, 4); }
  goto L_851264;
L_851524:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (148))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_851560;
  x[24] = 0x0ULL;
  x[21] = (uint32_t)(0x0ULL);
L_851538:;
  x[1] = x[1] + x[24];
  x[0] = x[20];
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[24] = x[24] + (56);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (148))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_851538;
L_851560:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (160))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[22] & 0x2000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (148))), &t, 4); }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8511ec;
  goto L_851348;
L_851584:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8515e8;
  if ((fz || fn != fv)) goto L_8515d4;
  x[21] = 0x0ULL;
  x[24] = (uint32_t)(0x0ULL);
L_85159c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (x[21] << 0))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[1] + x[21];
  x[21] = x[21] + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_85159c;
L_8515d4:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x859ea8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (304))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (312))), &t, 4); }
L_8515e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xffffdfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_851224;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_png_free_data(long param_1,long param_2,uint param_3,uint param_4) LIFT_C_LABEL("png_free_data");
void lift_c_png_free_data(long param_1,long param_2,uint param_3,uint param_4)
{
  asm_85116c((uint64_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)param_4, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_85116c(0x85116cUL, (void *)&asm_85116c);
