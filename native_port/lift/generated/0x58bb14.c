#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x48bb14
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

static lift_x01 asm_48bb14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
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
  sp = sp + (-16);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  x[10] = sp;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  x[8] = x[8] * x[9];
  x[8] = x[8] + (280);
  x[9] = (uint32_t)((uint32_t)x[8] << 3);
  x[19] = x[8] << 3;
  x[0] = x[10] - x[9];
  sp = x[0];
  x[10] = sp;
  x[20] = x[10] - x[9];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a600UL)), &t, 8); }
  sp = x[20];
  x[21] = x[8] << 1;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  x[9] = sp;
  x[8] = x[9] - x[8];
  sp = x[8];
  x[1] = (uint32_t)(0ULL);
  x[2] = x[19];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a5f8UL)), &t, 8); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  x[2] = x[19];
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (1528))), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = x[21];
  x[0] = x[19];
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac03f8UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d20UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cc8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5858UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1536))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ab0UL)), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[4]), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[0] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[4]);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[6] - (uint32_t)x[5]);
  v[0] = (u128)(uint64_t)(0xc1800000ULL);
  x[3] = (uint32_t)(0x48ULL);
  x[5] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[5] + 1) : (uint64_t)(uint32_t)x[5]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[3] = x[0] + x[2] * x[3];
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[5] >> 1));
  x[4] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0x47800000ULL);
  x[14] = (uint32_t)(0xffffULL);
  x[15] = (uint32_t)(0x8400ULL);
  x[16] = (uint32_t)(0x2ULL);
  x[17] = (uint32_t)(0x41800000ULL);
  v[0] = (u128)(uint64_t)(0x41800000ULL);
  x[1] = (uint32_t)(0x3b800000ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[28]), &t, 4); }
  x[2] = x[3] + (456);
  x[3] = x[3] + (460);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[5]));
  x[5] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)(0ULL + 1));
  x[6] = (uint32_t)(0x43800000ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[27]), &t, 4); }
  goto L_48bcd4;
L_48bcb0:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[19]), &t, 2); }
L_48bcb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[7] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[0] = x[0] + (72);
  x[19] = x[19] + (2);
  x[20] = (uint32_t)((uint32_t)x[7] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (320);
  if (fc) goto L_48c200;
L_48bcd4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 2); x[7] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[7]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_48bd00;
  if ((((uint32_t)x[7] >> 0) & 1) == 0) goto L_48bcf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); v[2] = (u128)t; }
  v[1] = lift_vf(2, v[1], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (32))), &t, 8); }
L_48bcf4:;
  if ((((uint32_t)x[7] >> 1) & 1) != 0) goto L_48bd98;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 4); v[1] = (u128)t; }
  goto L_48be18;
L_48bd00:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 1); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48bed4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[7] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 4); v[1] = (u128)t; }
  v[3] = (u128)(uint64_t)(0ULL);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[2] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[1] = (u128)(uint64_t)(0ULL);
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_48bd50;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[20] = (uint32_t)(int32_t)t; }
  v[3] = (u128)(uint64_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[7]);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_48bd50;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[3] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[3])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[3] = lift_fbits((lift_f32(v[2]) / lift_f32(v[3])));
L_48bd50:;
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[7] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[7]), 4); x[7] = (uint64_t)t; }
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_48bed0;
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[20] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[7]);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_48bed0;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[3]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[2])));
  goto L_48bed0;
L_48bd98:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 4); v[3] = (u128)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[6]);
  x[7] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc((lift_f32(v[1]) * 256.0)));
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[5] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  { double a = lift_f32(v[3]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[3] = lift_fbits(((!fz && fn == fv)) ? lift_f32(v[5]) : lift_f32(v[3]));
  if ((!fz && fn == fv)) goto L_48bdc8;
  { double a = lift_f32(v[3]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48bdd8;
L_48bdc8:;
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { double a = lift_f32(v[3]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits((fn) ? lift_f32(v[2]) : lift_f32(v[3]));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[0] + (32))), &t, 4); }
L_48bdd8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 4); v[4] = (u128)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[6]);
  x[7] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc((lift_f32(v[3]) * 256.0)));
  v[2] = lift_fbits((lift_f32(v[3]) * lift_f32(v[2])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[5] = lift_fbits((lift_f32(v[4]) - lift_f32(v[2])));
  { double a = lift_f32(v[4]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[3] = lift_fbits(((!fz && fn == fv)) ? lift_f32(v[5]) : lift_f32(v[4]));
  if ((!fz && fn == fv)) goto L_48be08;
  { double a = lift_f32(v[3]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48be18;
L_48be08:;
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { double a = lift_f32(v[3]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits((fn) ? lift_f32(v[2]) : lift_f32(v[3]));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[0] + (36))), &t, 4); }
L_48be18:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[7] = (uint64_t)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_48be60;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[20] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[7]);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_48be60;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 4); v[2] = (u128)t; }
  v[4] = (u128)(uint64_t)((uint32_t)x[1]);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  goto L_48be6c;
L_48be60:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[1]);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
L_48be6c:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[7] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[7]), 4); x[7] = (uint64_t)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_48bec4;
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[20] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[7]);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_48bec4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[3]), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 4); v[2] = (u128)t; }
  v[4] = (u128)(uint64_t)((uint32_t)x[1]);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  goto L_48bed0;
L_48bec4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[1]);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
L_48bed0:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (28))), &t, 4); }
L_48bed4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[7] = (uint64_t)r; }
  x[7] = (uint32_t)x[7];
  if (!fz) goto L_48bfb8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 8); x[20] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c014;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c01c;
  x[7] = (uint32_t)(0ULL);
  x[20] = x[20] + (4);
  x[22] = x[11];
  goto L_48bf18;
L_48bf08:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[23] = (uint64_t)t; }
  x[20] = x[20] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c020;
L_48bf18:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[1] = (u128)t; }
  x[23] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[23]));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  x[23] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)(x[22]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  x[26] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[22] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (-2))), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  x[24] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[22] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  x[25] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[22] + (6))), &t, 2); }
  if ((((uint32_t)x[26] >> 31) & 1) != 0) goto L_48bf08;
  if ((((uint32_t)x[25] >> 31) & 1) != 0) goto L_48bf08;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48bf08;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48bf08;
  x[22] = x[22] + (8);
  x[7] = (uint32_t)((uint32_t)x[7] + (1));
  goto L_48bf08;
L_48bfb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 1); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48bfd0;
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[20]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (48))), &t, 4); }
  goto L_48c090;
L_48bfd0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fc && !fz)) goto L_48c000;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[3] = (u128)t; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { double a = lift_f32(v[4]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_48c084;
L_48c000:;
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_48c038;
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  x[20] = (uint32_t)((uint32_t)x[4]);
  goto L_48c054;
L_48c014:;
  x[7] = (uint32_t)(0ULL);
  goto L_48c028;
L_48c01c:;
  x[7] = (uint32_t)(0ULL);
L_48c020:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[23] = (uint64_t)t; }
L_48c028:;
  { uint16_t t = (uint16_t)((uint32_t)x[7]); memcpy((void *)(x[19]), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (48))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (54))), &t, 2); }
  goto L_48bcb4;
L_48c038:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[1] = (u128)t; }
  x[20] = (uint32_t)((uint32_t)x[5]);
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
L_48c054:;
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[20]));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[2])));
  v[2] = (u128)(uint64_t)((uint32_t)x[13]);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (48))), &t, 4); }
  if (!fz) goto L_48c090;
  v[1] = v[0];
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (48))), &t, 4); }
  goto L_48c090;
L_48c084:;
  x[7] = (uint32_t)(0x47800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[0] + (48))), &t, 4); }
  v[1] = (u128)(uint64_t)((uint32_t)x[7]);
L_48c090:;
  x[7] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[2] = (u128)(uint64_t)((uint32_t)x[13]);
  x[20] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)((0x4ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[20]));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint16_t t = (uint16_t)((uint32_t)x[7]); memcpy((void *)((x[0] + (54))), &t, 2); }
  if (fz) goto L_48bcb0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 8); x[20] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48bcb0;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c1ec;
  x[7] = (uint32_t)(0ULL);
  x[20] = x[20] + (4);
  x[22] = x[11];
L_48c0d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[3] = (u128)t; }
  x[23] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[23]));
  v[2] = lift_fbits((lift_f32(v[5]) - lift_f32(v[2])));
  v[4] = (u128)(uint64_t)((uint32_t)x[13]);
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[3]) + lift_f32(v[1])));
  x[23] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)(x[22]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  x[26] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[22] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (-2))), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  x[24] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[22] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  x[25] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[22] + (6))), &t, 2); }
  if ((((uint32_t)x[26] >> 31) & 1) != 0) goto L_48c1d4;
  if ((((uint32_t)x[25] >> 31) & 1) != 0) goto L_48c1d4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48c1d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48c1d4;
  x[22] = x[22] + (8);
  x[7] = (uint32_t)((uint32_t)x[7] + (1));
L_48c1d4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c1f0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); v[1] = (u128)t; }
  x[20] = x[20] + (8);
  goto L_48c0d8;
L_48c1ec:;
  x[7] = (uint32_t)(0ULL);
L_48c1f0:;
  { uint16_t t = (uint16_t)((uint32_t)x[7]); memcpy((void *)(x[19]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[23] = (uint64_t)t; }
  goto L_48bcb4;
L_48c200:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[19] = x[8] + (-72);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  goto L_48c23c;
L_48c228:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[7] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  x[8] = (uint32_t)((uint32_t)x[7] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_48c510;
L_48c23c:;
  x[26] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (72)), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (72);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c228;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x46000000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_48c228;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (96))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (96))) + 4), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[9] = (uint64_t)t; }
  x[15] = (uint32_t)(0x47800000ULL);
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[3] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[4]) + lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  v[3] = (u128)(uint64_t)((uint32_t)x[15]);
  { double a = lift_f32(v[0]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (1512))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (1520))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (1516))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (1524))), &t, 4); }
  if (fz) goto L_48c338;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[5] = (u128)t; }
  x[10] = (uint32_t)(0x37800000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[10]);
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[6] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[6])));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((lift_f32(v[5]) - lift_f32(v[0])));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[5])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (1516))), &t, 4); }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (1512))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (1520))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (1524))), &t, 4); }
  x[12] = 0x48d640ULL;
  goto L_48c340;
L_48c338:;
  x[12] = 0x48e1f4ULL;
L_48c340:;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a620UL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5f8UL)), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (128))), 1); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a600UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), 8); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(0xffffffffffffff81ULL);
  x[11] = (uint32_t)(0ULL);
  x[15] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  goto L_48c3ac;
L_48c384:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[7] = (uint64_t)t; }
  x[17] = x[0];
L_48c38c:;
  x[16] = (uint32_t)((uint32_t)x[7] & 0xffULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[16] = (uint32_t)((uint32_t)x[16] + (7));
  x[13] = x[13] + (72);
  x[12] = x[12] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[14] + (320);
  if (fc) goto L_48c458;
L_48c3ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (56))), 1); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[15] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_48c38c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] == 0) goto L_48c38c;
  x[0] = (uint32_t)((uint32_t)x[16] + (-1));
  x[2] = x[0] + (1);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_48c3dc;
  x[1] = x[14];
  x[0] = x[17];
  goto L_48c440;
L_48c3dc:;
  x[3] = x[2] & 0x1fffffffcULL;
  x[0] = x[3] << 3;
  x[4] = 0ULL;
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[3]);
  x[1] = x[14] + x[0];
  x[0] = x[17] + x[0];
  x[17] = x[17] + (16);
  x[5] = x[3];
L_48c3fc:;
  x[6] = x[14] + x[4];
  x[30] = x[6] + (16);
  x[20] = x[6] + (8);
  x[23] = x[6] + (24);
  v[0] = (u128)(uint64_t)(x[6]);
  v[1] = (u128)(uint64_t)(x[30]);
  x[7] = x[17] + x[4];
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[5] = (uint64_t)r; }
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[20] << 64);
  v[1] = (v[1] & (u128)0xffffffffffffffffULL) | ((u128)x[23] << 64);
  x[4] = x[4] + (32);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[7] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[7] + (-16))) + 16), &t, 16); }
  if (!fz) goto L_48c3fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c384;
L_48c440:;
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[0]), &t, 8); }
  x[0] = x[0] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[1] + (8);
  if ((!fz && fn == fv)) goto L_48c440;
  goto L_48c384;
L_48c458:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[17]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  if (fz) goto L_48c228;
L_48c470:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48c4ac;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48c4ac;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (1524))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48c4ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (1516))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (480));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48c4c0;
L_48c4ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (124))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_48c4c0;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + x[9];
  goto L_48c4f8;
L_48c4c0:;
  x[20] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20] + (8)), 4); x[9] = (uint64_t)t; }
  x[20] = x[20] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c4f4;
L_48c4d0:;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x48d304UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_48d304
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20] + (8)), 4); x[8] = (uint64_t)t; }
  x[20] = x[20] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48c4d0;
  x[8] = x[20] + (-8);
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
L_48c4f4:;
  x[8] = x[8] + (12);
L_48c4f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c228;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (1512))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 4); x[10] = (uint64_t)t; }
  goto L_48c470;
L_48c510:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_48c6c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5650UL)), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x1eULL);
  x[26] = (uint32_t)(0x47800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[19] = (uint64_t)t; }
  goto L_48c604;
L_48c54c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[5] = (u128)t; }
  x[10] = (uint32_t)(0x37800000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[10]);
  v[6] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[1]) * lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[6])));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[5]) - lift_f32(v[1])));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[5])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1512))), &t, 4); }
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1520))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (1516))), &t, 4); }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (1524))), &t, 4); }
  x[8] = 0x48d640ULL;
L_48c5cc:;
  x[1] = x[19];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a620UL)), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x48d304UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_48d304
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  x[19] = x[19] + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  if (fc) goto L_48c6c8;
L_48c604:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xcccdULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0x999aULL);
  x[11] = (uint32_t)((uint32_t)x[8] + (-30));
  x[10] = (uint32_t)(({ uint32_t v_ = (uint32_t)(uint32_t)x[10]; unsigned r_ = (1); r_ ? (uint32_t)((v_ >> r_) | (v_ << (32 - r_))) : v_; }));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x19990000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x64ULL);
  if (!fc) {
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 0; fc = 1; fv = 0; }
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] + (7));
L_48c64c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48c664;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[0] = x[0] + (72);
  if (!fz) goto L_48c64c;
L_48c664:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[3] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1512))), &t, 4); }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[3] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (1520))), &t, 4); }
  v[1] = lift_fbits((lift_f32(v[3]) + lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (1516))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (1524))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); v[1] = (u128)t; }
  v[3] = (u128)(uint64_t)((uint32_t)x[26]);
  { double a = lift_f32(v[1]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_48c54c;
  x[8] = 0x48e1f4ULL;
  goto L_48c5cc;
L_48c6c8:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a5f8UL)), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a600UL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48c714;
  sp = x[29] + (-80);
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_48c714:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_48bb14(0x48bb14UL, (void *)&asm_48bb14);
