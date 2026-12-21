#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// etc1_decode_image @ 0x767ea4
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

static lift_x01 asm_767ea4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-384);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  x[29] = sp + (368);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((sp + (92))), &t, 4); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (64))), &t, 8); }
  x[10] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[4] & 0xfffffffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  if (!fz) goto L_768278;
  x[8] = (uint32_t)((uint32_t)x[3] + (3));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xfffffffcULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[8] = (uint64_t)r; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  if (fz) goto L_768280;
  x[9] = (uint32_t)((uint32_t)x[4] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (96))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[5] << 2);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[5]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (184))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[5]);
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  x[9] = x[9] + (2);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (56))), &t, 8); }
  x[9] = x[29] + (-144);
  x[20] = (uint32_t)((uint32_t)x[4]);
  x[21] = x[0];
  x[10] = 0ULL;
  x[27] = (uint32_t)(0ULL);
  x[9] = x[9] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((sp + (20))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (76))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  goto L_767f80;
L_767f5c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] + (4));
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[8] = (uint64_t)t; }
  x[10] = x[10] + (1);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (76))), &t, 4); }
  if (fc) goto L_768280;
L_767f80:;
  x[8] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x4ULL);
  x[22] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (40))), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_767f5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0ULL);
  x[12] = 0ULL;
  x[9] = x[10] * x[9];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-176))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (88))), &t, 4); }
  goto L_767ff4;
L_767fc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 8), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (172))), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[21] = (uint64_t)t; }
  x[12] = x[12] + (4);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[22] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[9] = (uint64_t)t; }
  if (fc) goto L_767f5c;
L_767ff4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (152))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((sp + (152))) + 8), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (100))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (172))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[11] << 2));
  x[11] = (uint32_t)(0x4ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  x[25] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[29] + (-144);
  x[0] = x[21];
  x[26] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7671dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // etc1_decode_block
  x[21] = x[21] + (8);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (104))), &t, 8); }
  if ((uint32_t)x[22] == 0) goto L_767fc4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (172))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[11] = (uint64_t)t; }
  x[8] = x[8] + (1);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[23] + (-1));
  x[12] = x[10] << 1;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[13] = (uint64_t)t; }
  x[8] = x[8] & 0x1fffffff0ULL;
  x[14] = x[10] + (1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (144))), &t, 8); }
  x[8] = x[12] + x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[20]);
  x[28] = x[13] + x[11];
  x[11] = x[13] + x[9];
  x[9] = x[12] + x[9];
  x[9] = x[10] + x[9];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[29] + (-160))), &t, 8); }
  x[11] = x[14] & 0x1fffffff0ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[23] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-168))), &t, 8); }
  x[8] = x[11] << 1;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[8] = x[8] + x[11];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(0ULL);
  x[21] = 0ULL;
  x[25] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[26] << 1));
  x[8] = x[13] + x[8];
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[29] + (-152))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  goto L_7680f8;
L_7680dc:;
  x[2] = x[25];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_7680e4:;
  x[21] = x[21] + (1);
  x[22] = (uint32_t)((uint32_t)x[22] + (3));
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[19]);
  if (fc) goto L_767fc4;
L_7680f8:;
  x[8] = (uint32_t)((uint32_t)x[21] + ((uint32_t)x[21] << 1));
  x[9] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[8] << 2);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[19]);
  x[10] = x[29] + (-144);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[10] + x[8];
  x[0] = x[28] + x[9];
  if (fz) goto L_7680dc;
  if ((uint32_t)x[26] == 0) goto L_7680e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xfULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_76815c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (184))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[29] + (-176))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[29] + (-176))) + 8), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[21] * (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 8); x[10] = (uint64_t)t; }
  x[8] = x[11] + x[8];
  x[10] = x[10] + x[9];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_7681a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_7681a8;
L_76815c:;
  x[8] = (uint32_t)(0ULL);
L_768160:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[12] = (uint32_t)((uint32_t)x[10] >> 2);
  x[10] = (uint32_t)((uint32_t)x[10] << 3);
  x[11] = (uint32_t)((uint32_t)x[11] >> 3);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x7ffULL) | (((uint32_t)x[10] >> 0) & 0x7ffULL));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x7e0ULL) | (((uint32_t)x[12] << 5) & 0x7e0ULL));
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = x[1] + (3);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[0]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (1))), &t, 1); }
  x[0] = x[0] + (2);
  if (!fc) goto L_768160;
  goto L_7680e4;
L_7681a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[10] = (uint64_t)t; }
  x[9] = x[22] & 0x3fffffffULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  x[0] = x[0] + x[10];
  x[10] = x[29] + (-144);
  x[9] = x[10] + (x[9] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[23] << 0);
  x[1] = x[1] + x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[10] = (uint64_t)t; }
L_7681d0:;
  { uint64_t a_ = (uint64_t)(x[9]); u128 r_[3] = {};
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 0), 1); r_[0] |= (u128)t << 0; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 1), 1); r_[1] |= (u128)t << 0; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 2), 1); r_[2] |= (u128)t << 0; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 3), 1); r_[0] |= (u128)t << 8; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 4), 1); r_[1] |= (u128)t << 8; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 5), 1); r_[2] |= (u128)t << 8; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 6), 1); r_[0] |= (u128)t << 16; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 7), 1); r_[1] |= (u128)t << 16; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 8), 1); r_[2] |= (u128)t << 16; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 9), 1); r_[0] |= (u128)t << 24; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 10), 1); r_[1] |= (u128)t << 24; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 11), 1); r_[2] |= (u128)t << 24; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 12), 1); r_[0] |= (u128)t << 32; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 13), 1); r_[1] |= (u128)t << 32; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 14), 1); r_[2] |= (u128)t << 32; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 15), 1); r_[0] |= (u128)t << 40; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 16), 1); r_[1] |= (u128)t << 40; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 17), 1); r_[2] |= (u128)t << 40; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 18), 1); r_[0] |= (u128)t << 48; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 19), 1); r_[1] |= (u128)t << 48; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 20), 1); r_[2] |= (u128)t << 48; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 21), 1); r_[0] |= (u128)t << 56; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 22), 1); r_[1] |= (u128)t << 56; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 23), 1); r_[2] |= (u128)t << 56; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 24), 1); r_[0] |= (u128)t << 64; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 25), 1); r_[1] |= (u128)t << 64; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 26), 1); r_[2] |= (u128)t << 64; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 27), 1); r_[0] |= (u128)t << 72; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 28), 1); r_[1] |= (u128)t << 72; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 29), 1); r_[2] |= (u128)t << 72; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 30), 1); r_[0] |= (u128)t << 80; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 31), 1); r_[1] |= (u128)t << 80; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 32), 1); r_[2] |= (u128)t << 80; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 33), 1); r_[0] |= (u128)t << 88; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 34), 1); r_[1] |= (u128)t << 88; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 35), 1); r_[2] |= (u128)t << 88; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 36), 1); r_[0] |= (u128)t << 96; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 37), 1); r_[1] |= (u128)t << 96; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 38), 1); r_[2] |= (u128)t << 96; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 39), 1); r_[0] |= (u128)t << 104; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 40), 1); r_[1] |= (u128)t << 104; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 41), 1); r_[2] |= (u128)t << 104; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 42), 1); r_[0] |= (u128)t << 112; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 43), 1); r_[1] |= (u128)t << 112; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 44), 1); r_[2] |= (u128)t << 112; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 45), 1); r_[0] |= (u128)t << 120; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 46), 1); r_[1] |= (u128)t << 120; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 47), 1); r_[2] |= (u128)t << 120; }
    v[0] = r_[0]; v[1] = r_[1]; v[2] = r_[2]; }
  x[9] = x[9] + (48);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  { u128 a_ = v[0], r_ = 0; for (int i = 0; i < 16; ++i) { uint64_t e = (uint64_t)(a_ >> (8 * i)) & 0xffULL; uint64_t o = e >> 3; r_ |= (u128)(o & 0xffULL) << (8 * i); } v[3] = r_; }  // ushr
  { u128 a_ = v[1], r_ = 0; for (int i = 0; i < 16; ++i) { uint64_t e = (uint64_t)(a_ >> (8 * i)) & 0xffULL; uint64_t o = e >> 2; r_ |= (u128)(o & 0xffULL) << (8 * i); } v[4] = r_; }  // ushr
  { u128 a_ = v[2], r_ = 0; for (int i = 0; i < 16; ++i) { uint64_t e = (uint64_t)(a_ >> (8 * i)) & 0xffULL; uint64_t o = e >> 3; r_ |= (u128)(o & 0xffULL) << (8 * i); } v[0] = r_; }  // ushr
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[3] >> (8 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[3] >> (8 * (i + 8))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[4] >> (8 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[4] >> (8 * (i + 8))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 11) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 11) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 5) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 5) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 5) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 5) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[6] = (v[16] | v[6]);
  v[5] = (v[7] | v[5]);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[7] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[7] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[16] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 11) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[7] = r; }
  { u128 r = (v[16] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 11) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[1] = (v[3] | v[1]);
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[5] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 8) & 0xffffULL) << (16 * i); } v[3] = r_; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[16] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[5] = r; }
  v[2] = (v[4] | v[2]);
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[6] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 8) & 0xffffULL) << (16 * i); } v[4] = r_; }
  { u128 r = (v[5] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[7] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[5] = r; }
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[1] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 8) & 0xffffULL) << (16 * i); } v[4] = (v[4] & (u128)0xffffffffffffffffULL) | (r_ << 64); }
  v[0] = (v[0] | v[5]);
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[2] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 8) & 0xffffULL) << (16 * i); } v[3] = (v[3] & (u128)0xffffffffffffffffULL) | (r_ << 64); }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[4] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[1] = r; }
  { u128 r = (v[1] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[3] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[1] = r; }
  { uint8_t t = (uint8_t)(v[0] >> 0); memcpy((void *)((x[8]) + 0), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 0); memcpy((void *)((x[8]) + 1), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 8); memcpy((void *)((x[8]) + 2), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 8); memcpy((void *)((x[8]) + 3), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 16); memcpy((void *)((x[8]) + 4), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 16); memcpy((void *)((x[8]) + 5), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 24); memcpy((void *)((x[8]) + 6), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 24); memcpy((void *)((x[8]) + 7), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 32); memcpy((void *)((x[8]) + 8), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 32); memcpy((void *)((x[8]) + 9), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 40); memcpy((void *)((x[8]) + 10), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 40); memcpy((void *)((x[8]) + 11), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 48); memcpy((void *)((x[8]) + 12), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 48); memcpy((void *)((x[8]) + 13), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 56); memcpy((void *)((x[8]) + 14), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 56); memcpy((void *)((x[8]) + 15), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 64); memcpy((void *)((x[8]) + 16), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 64); memcpy((void *)((x[8]) + 17), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 72); memcpy((void *)((x[8]) + 18), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 72); memcpy((void *)((x[8]) + 19), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 80); memcpy((void *)((x[8]) + 20), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 80); memcpy((void *)((x[8]) + 21), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 88); memcpy((void *)((x[8]) + 22), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 88); memcpy((void *)((x[8]) + 23), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 96); memcpy((void *)((x[8]) + 24), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 96); memcpy((void *)((x[8]) + 25), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 104); memcpy((void *)((x[8]) + 26), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 104); memcpy((void *)((x[8]) + 27), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 112); memcpy((void *)((x[8]) + 28), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 112); memcpy((void *)((x[8]) + 29), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 120); memcpy((void *)((x[8]) + 30), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 120); memcpy((void *)((x[8]) + 31), &t, 1); }
  x[8] = x[8] + (32);
  if (!fz) goto L_7681d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9]);
  if (!fz) goto L_768160;
  goto L_7680e4;
L_768278:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  goto L_768288;
L_768280:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
L_768288:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_7682b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (384);
  return lift_x01{x[0], x[1]};
L_7682b8:;
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
unsigned long etc1_decode_image(long param_1,long param_2,uint param_3,int param_4,uint param_5,int param_6)
{
  return (unsigned long)asm_767ea4((uint64_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)param_4, (uint64_t)param_5, (uint64_t)param_6, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_767ea4(0x767ea4UL, (void *)&asm_767ea4);
