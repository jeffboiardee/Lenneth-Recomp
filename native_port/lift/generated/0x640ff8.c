#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z11Draw_DmeBarPmiiiiiii @ 0x540ff8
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

static lift_x01 asm_540ff8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(sp + (-96)), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  if ((((uint32_t)x[6] >> 31) & 1) != 0) goto L_5413c4;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[6] >> 1);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[5]));
  x[14] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13] * (uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x1ULL);
  x[12] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(((uint32_t)x[6]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[6]) : 0);
  x[15] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[6] >> 2)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[4] + (1));
  x[14] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[4] = ((!fz && fn == fv)) ? (uint64_t)x[15] : (uint64_t)(x[12]);
  x[9] = (uint32_t)((uint32_t)x[2] << 16);
  if ((uint32_t)x[7] == 0) goto L_541060;
  x[10] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  goto L_5410c8;
L_541060:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1020ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x28000000ULL);
  x[15] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1384))), 8); x[16] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[17] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[2]);
  x[3] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[14]);
  x[5] = x[16] + (32);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[12] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[16] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[16] + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[13] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] << 16);
  x[12] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[9]);
  x[5] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[16] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)(((x[16] + (16))) + 4), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[17]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[16] + (24))), &t, 4); }
  x[12] = x[13] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[16]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  x[12] = x[12] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[16]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[0]), &t, 8); }
L_5410c8:;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(0x4ULL);
  x[5] = (uint32_t)(0x2ULL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0x914830UL) + (x[4] << 3);
  x[3] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[3]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (2))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (1))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[6] = (uint64_t)t; }
  x[19] = (uint32_t)(0x10000ULL);
  x[16] = (uint32_t)(0x6667ULL);
  x[20] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[23] = (uint32_t)(0xeeefULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[2] << 16));
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  x[15] = (uint32_t)(0xffffffULL);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | 0x66660000ULL);
  x[17] = (uint32_t)(0x50ULL);
  x[19] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[20]);
  x[20] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[4] << 2));
  x[21] = (uint32_t)((uint32_t)x[5] + ((uint32_t)x[5] << 2));
  x[22] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[6] << 2));
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | 0xffee0000ULL);
L_54112c:;
  x[24] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[22] * (int64_t)(int32_t)(uint32_t)x[16]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[27] = (uint64_t)t; }
  x[25] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[21] * (int64_t)(int32_t)(uint32_t)x[16]);
  x[29] = x[24] >> 63;
  x[24] = x[24] >> 33;
  x[26] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[20] * (int64_t)(int32_t)(uint32_t)x[16]);
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[29]);
  x[29] = x[25] >> 63;
  x[25] = x[25] >> 33;
  x[25] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[29]);
  x[29] = x[26] >> 63;
  x[26] = x[26] >> 33;
  x[26] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[29]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1384))), 8); x[29] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xff00ULL) | (((uint32_t)x[25] << 8) & 0xff00ULL));
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xff0000ULL) | (((uint32_t)x[26] << 16) & 0xff0000ULL));
  x[26] = x[29] + (24);
  x[28] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((x[27] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((x[29] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(((x[29] + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[29]), 8); x[24] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[29] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((x[29] + (16))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[29] + (11))), &t, 1); }
  x[24] = x[24] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[29]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[24] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[20] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[4]);
  x[21] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[5]);
  x[24] = x[24] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[29]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[24] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[6]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[23]);
  x[29] = (x[29] & ~0x3ULL) | ((x[24] >> 0) & 0x3ULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[19]);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(x[0]), &t, 8); }
  if (!fc) goto L_54112c;
  if ((uint32_t)x[7] != 0) goto L_5413c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[1] + (-1));
  x[16] = (uint32_t)((uint32_t)x[9] + (-131072));
  x[12] = (uint32_t)(0x98b8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1384))), 8); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x40600000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[2]);
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  x[17] = x[14] + (24);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[13] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[16]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[14] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (8))) + 4), &t, 4); }
  x[13] = x[17] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[13] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[11] + (65536));
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[10]);
  x[13] = x[13] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[13] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1384))), 8); x[14] = (uint64_t)t; }
  x[17] = x[14] + (24);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[13] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[14] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[14] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (16))), &t, 4); }
  x[15] = (uint32_t)((uint32_t)x[1] + (-2));
  x[13] = x[13] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[13] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[9] + (-65536));
  x[17] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-196608));
  x[13] = x[13] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[13] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1384))), 8); x[14] = (uint64_t)t; }
  x[2] = x[14] + (24);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[13] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[2] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[14] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[14] + (8))) + 4), &t, 4); }
  x[13] = x[2] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[13] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[10] + (1));
  x[16] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[16]);
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  x[13] = x[13] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[13] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1384))), 8); x[14] = (uint64_t)t; }
  x[2] = x[14] + (24);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[13] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[2] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[17]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[14] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[14] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (16))), &t, 4); }
  x[12] = x[2] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[11] + (131072));
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
  x[12] = x[12] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1020ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x40000000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (196608));
  x[14] = (x[14] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1384))), 8); x[14] = (uint64_t)t; }
  x[17] = x[14] + (24);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[12] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[14] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (16))), &t, 4); }
  x[15] = (uint32_t)((uint32_t)x[1] + (-4));
  x[12] = x[12] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1020ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x28000000ULL);
  x[12] = x[12] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[15]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[15] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[14] = (uint64_t)t; }
  x[16] = x[14] + (32);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[14] + (8))) + 4), &t, 4); }
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (24))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[0]), &t, 8); }
L_5413c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[28] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_540ff8(0x540ff8UL, (void *)&asm_540ff8);
