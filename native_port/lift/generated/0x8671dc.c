#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// etc1_decode_block @ 0x7671dc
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

static lift_x01 asm_7671dc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (-16)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (-16)) + 8), &t, 8); }
  sp = sp + (-16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[12] = (uint64_t)t; }
  x[8] = x[8] << 24;
  x[8] = (x[8] & ~0xff0000ULL) | ((x[9] << 16) & 0xff0000ULL);
  x[8] = (x[8] & ~0xff00ULL) | ((x[10] << 8) & 0xff00ULL);
  x[9] = x[8] | x[11];
  if ((((uint32_t)x[12] >> 1) & 1) != 0) goto L_767248;
  x[15] = (uint32_t)((uint32_t)x[13] & 0xf0ULL);
  x[8] = (uint32_t)((uint32_t)x[13] & 0xfULL);
  x[17] = (uint32_t)((uint32_t)x[16] & 0xf0ULL);
  x[10] = (uint32_t)((uint32_t)x[16] & 0xfULL);
  x[0] = (uint32_t)((uint32_t)x[14] & 0xf0ULL);
  x[11] = (uint32_t)((uint32_t)x[14] & 0xfULL);
  x[15] = (uint32_t)((uint32_t)x[15] | (uint64_t)(uint32_t)((uint32_t)x[13] >> 4));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xf0ULL) | (((uint32_t)x[8] << 4) & 0xf0ULL));
  x[16] = (uint32_t)((uint32_t)x[17] | (uint64_t)(uint32_t)((uint32_t)x[16] >> 4));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xf0ULL) | (((uint32_t)x[10] << 4) & 0xf0ULL));
  x[17] = (uint32_t)((uint32_t)x[0] | (uint64_t)(uint32_t)((uint32_t)x[14] >> 4));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xf0ULL) | (((uint32_t)x[11] << 4) & 0xf0ULL));
  goto L_7672cc;
L_767248:;
  x[10] = (uint32_t)((uint32_t)x[13] & 0xf8ULL);
  x[11] = x[13] & 0x7ULL;
  x[0] = x[16] & 0x7ULL;
  x[2] = x[14] & 0x7ULL;
  x[8] = (uint32_t)((uint32_t)x[13] << 24);
  x[15] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[13] >> 5));
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945ae8UL) + (x[11] << 2))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945ae8UL) + (x[0] << 2))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945ae8UL) + (x[2] << 2))), 4); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[16] << 16) & 0xff0000ULL));
  x[14] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[14] << 8));
  x[2] = (uint32_t)((uint32_t)x[8] >> 19);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 19) & 0x1fULL);
  x[3] = (uint32_t)((uint32_t)x[14] >> 11);
  x[16] = (uint32_t)(((uint32_t)x[2] >> 2) & 0x7ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] >> 11) & 0x1fULL);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xf8ULL) | (((uint32_t)x[8] << 3) & 0xf8ULL));
  x[17] = (uint32_t)(((uint32_t)x[3] >> 2) & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[13] >> 3));
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[2]);
  x[11] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[3]);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xf8ULL) | (((uint32_t)x[14] << 3) & 0xf8ULL));
  x[13] = (uint32_t)((uint32_t)x[8] & 0x1fULL);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 2) & 0x7ULL);
  x[14] = (uint32_t)((uint32_t)x[10] & 0x1fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 2) & 0x7ULL);
  x[0] = (uint32_t)((uint32_t)x[11] & 0x1fULL);
  x[11] = (uint32_t)(((uint32_t)x[11] >> 2) & 0x7ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xf8ULL) | (((uint32_t)x[13] << 3) & 0xf8ULL));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xf8ULL) | (((uint32_t)x[14] << 3) & 0xf8ULL));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xf8ULL) | (((uint32_t)x[0] << 3) & 0xf8ULL));
L_7672cc:;
  x[13] = x[12] >> 1;
  x[4] = x[12] & 0x1ULL;
  x[2] = x[12] & 0x1cULL;
  x[12] = (uint32_t)(0x3ULL);
  x[14] = (uint32_t)(0x1ULL);
  x[13] = x[13] & 0x70ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0ULL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x945a4cUL) + x[13];
  x[12] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(0ULL + 1));
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[9]);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x945a4cUL);
L_767304:;
  x[6] = (uint32_t)((uint32_t)x[0]);
  x[7] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[12]);
  x[6] = x[6] >> (x[13] & 63);
  x[19] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[7] << 2));
  x[7] = (x[7] & ~0xfffffffffffffffcULL) | ((x[6] << 2) & 0xfffffffffffffffcULL);
  x[6] = x[14] >> (x[7] & 63);
  x[7] = x[7] + (15);
  x[7] = x[9] >> (x[7] & 63);
  x[7] = x[7] & 0x2ULL;
  x[7] = (x[7] & ~0x1ULL) | ((x[6] >> 0) & 0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (x[7] << 2))), 4); x[6] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[19] << 1));
  x[7] = x[1] + x[7];
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  x[19] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[19] : (uint64_t)(~0ULL));
  x[19] = (uint32_t)((uint32_t)x[20] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[19] >> 31));
  x[20] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[16]);
  x[6] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[17]);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)(x[7]), &t, 1); }
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)(~0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[20] >> 31));
  x[20] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)(~0ULL));
  x[6] = (uint32_t)((uint32_t)x[20] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[6] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[7] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[7] + (2))), &t, 1); }
  if (!fz) goto L_767304;
  x[16] = x[4] << 1;
  x[9] = (uint32_t)(0ULL);
  x[15] = x[3] + (x[2] << 2);
  x[17] = (uint32_t)((uint32_t)x[16] ^ 0x2ULL);
L_767390:;
  x[2] = (uint32_t)((uint32_t)x[9] >> ((uint32_t)x[13] & 31));
  x[0] = x[9] & x[12];
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[17]);
  x[0] = x[0] + x[16];
  x[3] = (uint32_t)((uint32_t)x[2] << 2);
  x[3] = x[3] + x[0];
  x[4] = x[14] >> (x[3] & 63);
  x[3] = x[3] + (15);
  x[3] = x[14] >> (x[3] & 63);
  x[3] = x[3] & 0x2ULL;
  x[3] = (x[3] & ~0x1ULL) | ((x[4] >> 0) & 0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[3] << 2))), 4); x[3] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[0] << 2));
  x[0] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 1));
  x[0] = x[1] + x[0];
  x[2] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)(~0ULL));
  x[2] = (uint32_t)((uint32_t)x[4] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[2] >> 31));
  x[4] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[10]);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[0]), &t, 1); }
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)(~0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[2] = (uint32_t)((uint32_t)x[2] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[4] >> 31));
  x[4] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)(~0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (1))), &t, 1); }
  x[2] = (uint32_t)((uint32_t)x[4] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[3] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (2))), &t, 1); }
  if (!fz) goto L_767390;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (16);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void etc1_decode_block(byte *param_1,long param_2)
{
  asm_7671dc((uint64_t)(uintptr_t)param_1, (uint64_t)param_2, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_7671dc(0x7671dcUL, (void *)&asm_7671dc);
