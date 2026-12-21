#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5cc63c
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

static lift_x01 asm_5cc63c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 2); x[24] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (2186))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5cc8cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (200))), 8); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5cc8cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  if (fz) goto L_5cc6e0;
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[10] = x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 2);
  x[10] = x[10] + (4);
L_5cc6e0:;
  x[10] = x[19] + x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (44))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5cc8cc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5cc74c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[0] = lift_vi(1, v[0], v[1], 32, 2);
  v[0] = lift_vi(2, v[0], v[0], 32, 2);
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[9] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5cc8cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[8] = (uint64_t)t; }
L_5cc74c:;
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5cc780;
  x[11] = 0ULL;
  x[12] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 4);
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[24];
  x[11] = x[11] - ((uint64_t)(uint32_t)(uint32_t)x[9] << 4);
  x[12] = x[12] + (-16);
L_5cc76c:;
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 0))), 16); v[0] = (u128)t; }
  x[10] = x[10] + (-1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[12]), &t, 16); }
  x[12] = x[12] + (-16);
  if ((!fz && fn == fv)) goto L_5cc76c;
L_5cc780:;
  if ((uint32_t)x[9] == 0) goto L_5cc7c0;
  x[10] = (uint32_t)(0ULL);
  x[8] = x[8] + (13);
  x[11] = (uint32_t)(0x40ULL);
L_5cc790:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (254))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (-5))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (256))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (-3))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (200))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (-1))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (-13))), &t, 8); }
  x[8] = x[8] + (16);
  if (!fz) goto L_5cc790;
L_5cc7c0:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_5cc8cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5cc7e8;
  x[10] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  x[11] = x[8];
  goto L_5cc82c;
L_5cc7e8:;
  x[10] = x[9] & 0x1fffffffeULL;
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[11] = x[8] + (x[10] << 4);
  x[14] = x[8] + (29);
  x[15] = x[10];
L_5cc800:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-16))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[17] = (uint64_t)t; }
  x[14] = x[14] + (32);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  if (!fz) goto L_5cc800;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  if (fz) goto L_5cc848;
L_5cc82c:;
  x[10] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[10]);
  x[11] = x[11] + (13);
L_5cc834:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (16);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if (!fz) goto L_5cc834;
L_5cc848:;
  if ((uint32_t)x[9] == 0) goto L_5cc8cc;
  x[11] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)(0x3cULL);
  x[12] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((uint32_t)x[9]) ? ((uint32_t)x[10] / (uint32_t)x[9]) : 0);
  if ((fc && !fz)) goto L_5cc86c;
  x[11] = (uint32_t)(0ULL);
  goto L_5cc8ac;
L_5cc86c:;
  x[11] = x[12] & 0x1fffffffeULL;
  x[13] = 0ULL;
  x[14] = x[8] + (29);
  x[8] = x[8] + (x[11] << 4);
  x[15] = (uint32_t)(0x40ULL);
  x[16] = x[11];
L_5cc884:;
  x[17] = (uint32_t)((uint32_t)x[13] | 0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[10] * (uint32_t)x[13]);
  x[17] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[10] * (uint32_t)x[17]);
  x[13] = x[13] + (2);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[14] + (-16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)(x[14]), &t, 1); }
  x[14] = x[14] + (32);
  if (!fz) goto L_5cc884;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5cc8cc;
L_5cc8ac:;
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[8] = x[8] + (13);
  x[12] = (uint32_t)(0x40ULL);
L_5cc8b8:;
  x[13] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10] * (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)(x[8]), &t, 1); }
  x[8] = x[8] + (16);
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  if (!fz) goto L_5cc8b8;
L_5cc8cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[21] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (316))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (258))), 2); x[2] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[0] = (uint64_t)t; }
  x[4] = sp + (96);
  x[5] = sp + (92);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_5cc918;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 2);
  x[9] = x[9] + (4);
L_5cc918:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[13] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  if (x[10] == 0) goto L_5cc938;
  x[9] = (uint32_t)((uint32_t)x[10] << 1);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2);
  x[8] = x[8] + (4);
L_5cc938:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (34))), 1); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (33))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (32))), 1); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (28))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[22] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[27] = (uint32_t)((uint32_t)x[24] + (-1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[11] = (uint32_t)(0xa8afULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[16] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x200000ULL);
  x[20] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (421))), 1); x[8] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6528))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6136))), 2); x[8] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6448))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa880ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[10] = (uint32_t)(0xae80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (40))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[9] << 16);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
  x[9] = (uint32_t)(0xaeafULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (13))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5cca38;
  x[11] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (13))), &t, 1); }
L_5cca38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[30] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5cce80;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)((uint32_t)x[10] | 0x200000ULL);
  x[11] = x[11] + (x[12] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (28))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (28))) + 4), 4); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)(0xb0afULL);
  x[27] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[23] >> 10));
  x[25] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[25] >> 10));
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[14]);
  x[14] = (uint32_t)(0xb080ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = x[11] + (128);
  x[19] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[26] >> 10));
  x[23] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[28] >> 10));
  x[22] = x[21] + (29);
  x[17] = (uint32_t)(-(uint32_t)x[24]);
  x[26] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[28] = (uint32_t)((uint32_t)x[9] >> 6);
  x[24] = (uint32_t)((uint32_t)x[13] >> 6);
  x[21] = (uint32_t)((uint32_t)x[12] >> 6);
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[15]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((sp + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5ccb18;
L_5ccac0:;
  x[12] = (uint32_t)((uint32_t)x[21]);
  x[13] = (uint32_t)((uint32_t)x[24]);
  x[14] = (uint32_t)((uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[23]);
  x[9] = (uint32_t)((uint32_t)x[19]);
  x[10] = (uint32_t)((uint32_t)x[25]);
  x[11] = (uint32_t)((uint32_t)x[27]);
L_5ccadc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); x[15] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
  x[22] = x[22] + (16);
  x[27] = (uint32_t)((uint32_t)x[11]);
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint32_t)x[10]);
  x[19] = (uint32_t)((uint32_t)x[9]);
  x[23] = (uint32_t)((uint32_t)x[8]);
  x[28] = (uint32_t)((uint32_t)x[14]);
  x[24] = (uint32_t)((uint32_t)x[13]);
  x[21] = (uint32_t)((uint32_t)x[12]);
  if (fz) goto L_5cce20;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5ccac0;
L_5ccb18:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-3))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-5))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (258))), 2); x[2] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  x[5] = sp + (92);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (-13))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_5ccb68;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 2);
  x[8] = x[8] + x[9];
  x[8] = x[8] + (4);
  goto L_5ccb6c;
L_5ccb68:;
  x[8] = x[8] + x[9];
L_5ccb6c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-1))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[30] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[26]);
  if (x[9] == 0) goto L_5ccb90;
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2);
  x[8] = x[8] + (4);
L_5ccb90:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[16]);
  x[10] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[8]);
  x[16] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[14] + (1023));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[14]));
  x[17] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[15] + (1023));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] >> 10));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 10));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[10] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[14] >> 10));
  x[8] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] >> 10));
  if ((uint32_t)x[12] == 0) goto L_5ccc30;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (28))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (28))) + 4), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[15] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[13]);
  x[14] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[13] >> 6);
  x[13] = (uint32_t)((uint32_t)x[14] >> 6);
  x[14] = (uint32_t)((uint32_t)x[15] >> 6);
  goto L_5ccc38;
L_5ccc30:;
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
L_5ccc38:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[30] + (35))), 1); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((sp + (76))), &t, 4); }
  if ((uint32_t)x[15] == 0) goto L_5ccd80;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[30] + (36))), 1); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[21] & 0xffULL);
  x[17] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xff00ULL) | (((uint32_t)x[17] << 8) & 0xff00ULL));
  x[17] = (uint32_t)((uint32_t)x[17] << 5);
  x[0] = (uint32_t)((uint32_t)x[28] & 0xffULL);
  x[17] = (uint32_t)((uint32_t)x[17] & 0x1f00ULL);
  x[1] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  x[2] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0x1fULL) | (((uint32_t)x[21] >> 3) & 0x1fULL));
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xff0000ULL) | (((uint32_t)x[0] << 16) & 0xff0000ULL));
  x[0] = (uint32_t)((uint32_t)x[0] >> 3);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xff00ULL) | (((uint32_t)x[2] << 8) & 0xff00ULL));
  x[2] = (uint32_t)((uint32_t)x[2] << 5);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0x1f0000ULL) | (((uint32_t)x[0] << 16) & 0x1f0000ULL));
  x[0] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[23]));
  x[3] = (uint32_t)((uint32_t)x[14] & 0xffULL);
  x[2] = (uint32_t)((uint32_t)x[2] & 0x1f00ULL);
  x[15] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[27] : (uint64_t)((uint32_t)x[19]));
  x[0] = (uint32_t)((uint32_t)x[0] << 16);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xff0000ULL) | (((uint32_t)x[3] << 16) & 0xff0000ULL));
  x[3] = (uint32_t)((uint32_t)x[3] >> 3);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0x1fULL) | (((uint32_t)x[12] >> 3) & 0x1fULL));
  x[4] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[25]));
  x[6] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[15] = (uint32_t)((uint32_t)x[0] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0));
  x[0] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0x1f0000ULL) | (((uint32_t)x[3] << 16) & 0x1f0000ULL));
  x[3] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[19] : (uint64_t)((uint32_t)x[27]));
  x[5] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[7] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[4] = (uint32_t)((uint32_t)x[4] << 16);
  x[6] = (uint32_t)((uint32_t)x[6] << 16);
  x[0] = (uint32_t)((uint32_t)x[0] << 16);
  x[17] = (uint32_t)((uint32_t)x[17] | 0x3e000000ULL);
  x[3] = (uint32_t)((uint32_t)x[4] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[3] << 0));
  x[4] = (uint32_t)((uint32_t)x[6] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[5] << 0));
  x[0] = (uint32_t)((uint32_t)x[0] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[7] << 0));
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[20] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[20] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[20] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[20] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[20] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[20] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((x[20] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((x[20] + (44))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1384))), 8); x[16] = (uint64_t)t; }
  x[17] = x[16] + (56);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[15] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[15] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[16] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[16] + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[16] + (48))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[15] = (uint64_t)t; }
  x[15] = (x[15] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[16]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[15] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[16] = (uint64_t)t; }
  if (!fz) goto L_5ccd74;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (28))), &t, 4); }
  x[15] = (uint32_t)(0xb680ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (40))), &t, 4); }
  x[15] = (uint32_t)(0xb6afULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (52))), &t, 4); }
L_5ccd74:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] != 0) goto L_5cce14;
  goto L_5ccadc;
L_5ccd80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1384))), 8); x[16] = (uint64_t)t; }
  x[17] = x[16] + (40);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[15] + (1384))), &t, 8); }
  x[15] = (uint32_t)(0x3a000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[16] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[17] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[16] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[16] + (14))), &t, 2); }
  x[15] = x[15] | 0x3ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[16] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[16] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[16] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[16] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[16] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[16] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[16] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[16] + (18))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[16] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[16] + (26))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[16] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[16] + (33))), &t, 1); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[16]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[16] + (34))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (32))), 8); x[15] = (uint64_t)t; }
  x[15] = x[15] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[16]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (32))), 8); x[15] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[17] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_5ccadc;
L_5cce14:;
  x[15] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[22]), &t, 1); }
  goto L_5ccadc;
L_5cce20:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5cce80;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[20] = (uint64_t)t; }
  x[9] = x[20] + (16);
  x[0] = x[20];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (32))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (32))), 8); x[8] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[10] + (32))), &t, 8); }
L_5cce80:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (2186))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5cceb4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[30] + (8))), 1); x[9] = (uint64_t)t; }
  x[19] = x[30];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[30] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
L_5cceb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5ccee8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_5ccee8:;
  abort();
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[27] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[1]);
  x[1] = sp + (20);
  x[2] = sp + (16);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 4); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 4), 4); x[23] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[25] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[24] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5cd198;
  x[19] = x[0];
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x318ULL);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (8))), &t, 8); }
  x[23] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[23] * (uint32_t)x[25]);
  x[21] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[26]);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0xa0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (9))), &t, 1); }
  x[8] = (uint32_t)(0x12ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[19] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((x[19] + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0x5cd1ccULL); memcpy((void *)(x[19]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)(0x64ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0] + (32)), &t, 8); }
  x[0] = x[0] + (32);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[0] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[0] + (32))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (50))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 4); }
  x[9] = 0x5cd1ccULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (4))), &t, 4); }
  x[26] = (uint32_t)((uint32_t)x[23] << 8);
  x[27] = (uint32_t)((uint32_t)x[21] << 8);
  x[28] = (uint32_t)(0x320ULL);
  x[23] = x[8] + (20);
  x[21] = (uint32_t)(0x80ULL);
  goto L_5cd044;
L_5ccfd0:;
  x[0] = (uint32_t)(0xfffffffffffffff0ULL);
  x[1] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[23]), &t, 4); }
  x[0] = (uint32_t)(0xfffffffffffffff8ULL);
  x[1] = (uint32_t)(0x8ULL);
L_5ccfe8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
L_5ccfec:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[23] + (-16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[23] + (-16))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (-8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[0]);
  x[0] = (uint32_t)(0x18ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (-20))), &t, 1); }
  x[0] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[24]);
  x[24] = (uint32_t)((uint32_t)x[24] + (2));
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (16))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x24ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (44);
  if (fz) goto L_5cd0c0;
L_5cd044:;
  x[0] = (uint32_t)(0x18ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (-20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[23] + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (336));
  x[0] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (-4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (32));
  { uint32_t r = (uint32_t)((uint32_t)x[25]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (4))), &t, 4); }
  if (!fz) goto L_5ccfd0;
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5cd0b0;
  x[8] = (uint32_t)(-(uint32_t)x[0]);
  x[0] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)(0x12ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[0] = (uint32_t)(-(uint32_t)x[0]);
  goto L_5ccfec;
L_5cd0b0:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[23]), &t, 4); }
  x[0] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)(0x12ULL);
  goto L_5ccfe8;
L_5cd0c0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[22] = x[0];
  x[3] = x[0] + (896);
  x[4] = x[0] + (898);
  x[5] = x[0] + (900);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (896))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xffffffffffffd800ULL);
  x[0] = (uint32_t)(0x24ULL);
  x[1] = (uint32_t)(0xfff6ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 6));
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 38);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)(0xffffffffffffffc0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x40ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x3fULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[20] = (uint32_t)((uint32_t)x[8] + (64));
  x[21] = (uint32_t)((uint32_t)x[20] | 0x7f00ULL);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (76))), &t, 2); }
  x[0] = (uint32_t)(0x29ULL);
  x[1] = (uint32_t)(0xffecULL);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (78))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[21] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x2000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x2000ULL);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[27] = (uint64_t)t; }
L_5cd198:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5cd1c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_5cd1c8:;
  abort();
  sp = sp + (-224);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  x[29] = sp + (208);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[20] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + (160);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (104))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[8] = x[0] + (512);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-84))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  x[8] = x[0] + (514);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (84))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x12ULL);
  x[27] = (uint32_t)((uint32_t)x[8] + (520));
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[9] = (uint64_t)&LIFT_DATA_AT(0x919ef4UL) + x[9] * x[10];
  x[12] = (uint32_t)(0x6ULL);
  x[10] = x[9] + (2);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x919ef4UL) + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  x[9] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (64))), &t, 8); }
  x[9] = x[8] + (6);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (56))), &t, 8); }
  x[9] = x[8] + (12);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  x[9] = x[8] + (14);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (40))), &t, 8); }
  x[9] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
  x[9] = x[8] + (8);
  x[8] = x[8] + (10);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[24] = (uint64_t)t; }
  x[23] = x[0];
  x[22] = 0ULL;
  x[28] = (uint32_t)(0ULL);
  x[26] = x[0] + (516);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x919ef4UL);
  goto L_5cd2d4;
L_5cd2bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-84))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-84))), &t, 4); }
L_5cd2c8:;
  x[22] = x[22] + (44);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x318ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5cd474;
L_5cd2d4:;
  x[25] = x[21] + x[22];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (36))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (36))), &t, 4); }
  if ((!fz && fn == fv)) goto L_5cd2c8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (34))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (-2));
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (34))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (40))), &t, 4); }
  if ((fn != fv)) goto L_5cd314;
  x[8] = (uint32_t)((uint32_t)x[9] + (-6));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (34))), &t, 2); }
L_5cd314:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_5cd2bc;
  x[19] = x[21] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[8] = (uint64_t)t; }
  x[5] = x[26];
  x[8] = (uint32_t)((uint32_t)x[8] + (120));
  x[9] = (uint32_t)((uint32_t)x[8] & 0x8000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (14))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[24]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 8), 8); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (4))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (4))) + 4), 4); x[10] = (uint64_t)t; }
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (16))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[12] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[19] + (4))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[9] >> 8);
  x[0] = (uint32_t)((uint32_t)x[8] >> 8);
  x[2] = (uint32_t)((uint32_t)x[10] >> 8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5cd3a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (34))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[12] = (uint64_t)t; }
  goto L_5cd3bc;
L_5cd3a8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5cd3d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (34))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[13] = (uint64_t)t; }
L_5cd3bc:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x20ULL);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)(0x3ULL);
  goto L_5cd3ec;
L_5cd3d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (34))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x50ULL);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)(0x5ULL);
L_5cd3ec:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[12] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[13]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[13] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[9] + (127));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] << 1);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffff00ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 9);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff0000ULL);
  x[7] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[23] + (520))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (516))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (512))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (514))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  x[5] = x[9] + (20);
  x[3] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[4] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  goto L_5cd2c8;
L_5cd474:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x7fULL);
  x[26] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[24] = x[0];
  x[3] = x[0] + (896);
  x[4] = x[0] + (898);
  x[5] = x[0] + (900);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (896))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xffffffffffffd800ULL);
  x[10] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 6));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[19] = (uint64_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 38);
  x[9] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[26] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[11] = (uint32_t)(0xffffffffffffffc0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 6);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x40ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[23] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3fULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[0] = (uint32_t)(0x200ULL);
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[25] = (uint32_t)((uint32_t)x[8] + (64));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)(0x1f40ULL);
  x[4] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[3] = (uint32_t)((uint32_t)x[25]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  x[8] = (uint32_t)(0xd0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[22] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)(0x200ULL);
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)(0x2260ULL);
  x[4] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[3] = (uint32_t)((uint32_t)x[25]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-84))), 4); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5cd664;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2210))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5cd614;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (428))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x18ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2210))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] << 4);
  x[10] = x[20] + x[10] * x[11];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (460))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (462))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[4] = (uint64_t)t; }
  x[5] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (64))) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (64))) + 4), 4); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)(0xa8ULL);
  x[2] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[9] * (uint32_t)x[8]);
  x[3] = (uint32_t)((uint32_t)x[1]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5cd614;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x529a8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Jug_DeffenceP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5cd614;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2211))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5cd614;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xeULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
L_5cd614:;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x12ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5cd664;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2210))), &t, 1); }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (224);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  return lift_x01{x[0], x[1]};
L_5cd664:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (224);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5cc63c(0x5cc63cUL, (void *)&asm_5cc63c);
