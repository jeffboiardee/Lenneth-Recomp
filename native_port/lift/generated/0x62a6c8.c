#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12Damage_CalcuP11CHAR_ACTIONS0_ii @ 0x52a6c8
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

static lift_x01 asm_52a6c8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[21] = (uint32_t)((uint32_t)x[3]);
  x[22] = (uint32_t)((uint32_t)x[2]);
  x[19] = x[1];
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2086))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  x[10] = (uint32_t)(0x64ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[9] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_52a71c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2084))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  goto L_52a720;
L_52a71c:;
  x[0] = (uint32_t)(0ULL);
L_52a720:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2032))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2276))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x3ULL);
  x[23] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  if ((uint32_t)x[11] != 0) goto L_52a750;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2248))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a760;
L_52a750:;
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
L_52a760:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2279))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a78c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2287))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0x8081ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x80800000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
L_52a78c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2302))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a79c;
  x[8] = 0ULL;
  goto L_52a7e8;
L_52a79c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2304))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a7ac;
  x[8] = (uint32_t)(0x1ULL);
  goto L_52a7e8;
L_52a7ac:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2306))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a7bc;
  x[8] = (uint32_t)(0x2ULL);
  goto L_52a7e8;
L_52a7bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2308))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a7cc;
  x[8] = (uint32_t)(0x3ULL);
  goto L_52a7e8;
L_52a7cc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2310))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a7dc;
  x[8] = (uint32_t)(0x4ULL);
  goto L_52a7e8;
L_52a7dc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2312))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a814;
  x[8] = (uint32_t)(0x5ULL);
L_52a7e8:;
  x[8] = x[19] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2314))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52a814;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2036))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2277))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_52a820;
  goto L_52a830;
L_52a814:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2036))), 4); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2277))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a830;
L_52a820:;
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[24] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
L_52a830:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2280))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a85c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2288))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8081ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x80800000ULL);
  x[8] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[8]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = x[10] >> 32;
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[24] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] >> 31));
L_52a85c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (589))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52a890;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2334))), 1); x[10] = (uint64_t)t; }
  x[11] = 0x201ULL;
  x[11] = (x[11] & ~0xffff0000ULL) | 0x8040000ULL;
  x[8] = x[8] << 3;
  x[11] = (x[11] & ~0xffff00000000ULL) | 0x1000000000ULL;
  x[8] = x[11] >> (x[8] & 63);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[24] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[24] : (uint64_t)(0ULL));
L_52a890:;
  x[25] = (uint32_t)(0x64ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2085))), 1); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(0x851fULL);
  x[10] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[0]);
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[26]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 37);
  x[0] = (uint32_t)((uint32_t)x[8]);
  x[27] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[9] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[24]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[26]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2272))), 1); x[8] = (uint64_t)t; }
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 37);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[23]);
  x[11] = (uint32_t)((uint32_t)x[8] + (-24));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_52a90c;
  x[8] = (uint32_t)((uint32_t)x[9] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  goto L_52a938;
L_52a90c:;
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  if ((uint32_t)x[8] != 0) goto L_52a938;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (428))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[20] + x[8] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (458))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
L_52a938:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a1aULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52a9ac;
  x[11] = (uint32_t)(0x1a11ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[9] + x[11];
  if ((fc && !fz)) goto L_52a988;
  x[12] = (uint32_t)(0x4bULL);
  x[13] = (uint32_t)(0x851fULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[12] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 37);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
L_52a988:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x851fULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (100));
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 37);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
L_52a9ac:;
  if ((uint32_t)x[22] == 0) goto L_52aa04;
  x[11] = (uint32_t)((uint32_t)x[22] << 1);
  x[12] = (uint32_t)(0xaaabULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[14] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 34);
  x[13] = (uint32_t)(0x18ULL);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12] * (uint32_t)x[13]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0bf8UL)), 8); x[12] = (uint64_t)t; }
  x[11] = x[12] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 2); x[11] = (uint64_t)(int64_t)t; }
  if (x[11] == 0) goto L_52aa14;
  x[11] = x[19] + (x[11] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (2312))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52aaec;
  x[8] = (uint32_t)(0xc8ULL);
  goto L_52aa18;
L_52aa04:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2302))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_52aa38;
  x[12] = 0ULL;
  goto L_52aa84;
L_52aa14:;
  x[8] = (uint32_t)(0x64ULL);
L_52aa18:;
  x[9] = (uint32_t)(0x851fULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[23] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  goto L_52ae14;
L_52aa38:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2304))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_52aa48;
  x[12] = (uint32_t)(0x1ULL);
  goto L_52aa84;
L_52aa48:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2306))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_52aa58;
  x[12] = (uint32_t)(0x2ULL);
  goto L_52aa84;
L_52aa58:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2308))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_52aa68;
  x[12] = (uint32_t)(0x3ULL);
  goto L_52aa84;
L_52aa68:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2310))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_52aa78;
  x[12] = (uint32_t)(0x4ULL);
  goto L_52aa84;
L_52aa78:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2312))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_52aabc;
  x[12] = (uint32_t)(0x5ULL);
L_52aa84:;
  x[13] = x[19] + (x[12] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (2314))), 2); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_52aab4;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52aac4;
  x[11] = x[11] & 0x7ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9141c4UL) + (x[11] << 2))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x190ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0x9141c4UL);
  if (fz) goto L_52aaf8;
  goto L_52ab00;
L_52aab4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_52aacc;
L_52aabc:;
  x[11] = (uint32_t)(0x64ULL);
  goto L_52ab00;
L_52aac4:;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  goto L_52aaec;
L_52aacc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2008))), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0xcULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (154))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x9141dcUL) + x[11] * x[13];
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[12] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[14] = (uint64_t)&LIFT_DATA_AT(0x9141dcUL);
L_52aaec:;
  x[11] = (uint32_t)((uint32_t)x[11] + (100));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x190ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52ab00;
L_52aaf8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2020))), 4); x[23] = (uint64_t)t; }
  goto L_52ae14;
L_52ab00:;
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[11] = (uint32_t)(0x851fULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 37);
  x[23] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  if ((uint32_t)x[22] != 0) goto L_52ae14;
  if ((uint32_t)x[21] == 0) goto L_52ae14;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2330))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) == 0) goto L_52ab58;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (6576))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52ab58;
  x[9] = (uint32_t)(0xdULL);
  x[11] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[9]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 34);
  x[23] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
L_52ab58:;
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_52ab6c;
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_52aba4;
L_52ab60:;
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_52abe8;
L_52ab64:;
  if ((((uint32_t)x[10] >> 4) & 1) != 0) goto L_52ac24;
  goto L_52ac44;
L_52ab6c:;
  if ((uint32_t)x[8] == 0) goto L_52ab84;
  x[8] = (uint32_t)((uint32_t)x[23] << 4);
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[23]);
  goto L_52ab90;
L_52ab84:;
  x[9] = (uint32_t)(0x6667ULL);
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[23] << 1));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
L_52ab90:;
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
  x[23] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  if ((((uint32_t)x[10] >> 1) & 1) == 0) goto L_52ab60;
L_52aba4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2337))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (5));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x64ULL);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2337))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (100));
  x[9] = (uint32_t)(0x851fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[8]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[23] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_52ab64;
L_52abe8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2020))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0x64ULL);
  x[12] = (uint32_t)(0xc8ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[11]) : 0);
  x[13] = (uint32_t)(0x851fULL);
  x[8] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[23] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  if ((((uint32_t)x[10] >> 4) & 1) == 0) goto L_52ac44;
L_52ac24:;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52ac44;
  x[1] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
L_52ac44:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2331))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_52ac6c;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52ac6c;
  x[1] = (uint32_t)(0x40ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
L_52ac6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2331))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_52ac94;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52ac94;
  x[1] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
L_52ac94:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2330))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_52acd0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2020))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x851fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x51eb0000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 37);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2016))), &t, 4); }
L_52acd0:;
  if ((((uint32_t)x[8] >> 6) & 1) == 0) goto L_52ad34;
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (589))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_52ad34;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52ad34;
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x913decUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xb4ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xeULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2020))), 4); x[23] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3e14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Recovery_DmeP11CHAR_ACTIONi
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x515fb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_UpDownDmeP11CHAR_ACTIONii
L_52ad34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2330))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 7) & 1) == 0) goto L_52ad74;
  x[8] = (uint32_t)(0x6667ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[23] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[21] = (uint32_t)((uint32_t)x[8] + (1));
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3e14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Recovery_DmeP11CHAR_ACTIONi
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x515fb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_UpDownDmeP11CHAR_ACTIONii
L_52ad74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (589))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52adf0;
  x[10] = 0x52ada0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913ca5UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x913ca5UL);
  switch (x[10]) { case 0x52ada0ULL: goto L_52ada0; case 0x52adacULL: goto L_52adac; case 0x52adb8ULL: goto L_52adb8; case 0x52adc4ULL: goto L_52adc4; case 0x52ade0ULL: goto L_52ade0; default: abort(); }  // jump table
L_52ada0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2334))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_52ade8;
  goto L_52adf0;
L_52adac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2334))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_52ade8;
  goto L_52adf0;
L_52adb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2334))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_52ade8;
  goto L_52adf0;
L_52adc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2334))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_52adf0;
  x[1] = (uint32_t)(0x80ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
  goto L_52ade8;
L_52ade0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2334))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_52adf0;
L_52ade8:;
  x[8] = (uint32_t)(0x1eULL);
  x[23] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[8]);
L_52adf0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2332))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_52ae0c;
  x[1] = (uint32_t)(0x22ULL);
  x[2] = (uint32_t)(0x19ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5121f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Judge_BreakItemP11CHAR_ACTIONii
  x[23] = (uint32_t)(0ULL);
L_52ae0c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x532bbcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Judge_DeleteReverieP11CHAR_ACTION
L_52ae14:;
  x[0] = (uint32_t)((uint32_t)x[23]);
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
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_52a6c8(0x52a6c8UL, (void *)&asm_52a6c8);
