#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12Draw_RotWordPv @ 0x50b7b4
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

static lift_x01 asm_50b7b4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_50b7ec;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (38))), &t, 2); }
  goto L_50bd7c;
L_50b7ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (113))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (114))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (310))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (306))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (308))), 2); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1996))), 1); x[24] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[26] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[25] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6492))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6146))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | 0x200000ULL);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 4); }
  if (x[23] == 0) goto L_50bc04;
  x[16] = (uint32_t)((uint32_t)x[24] >> 1);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[21]);
  x[17] = (uint32_t)((uint32_t)x[16] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[16] = (uint64_t)t; }
  x[14] = x[25] + (x[26] << 3);
  x[15] = (uint32_t)(0x6667ULL);
  x[17] = x[14] + (128);
  x[14] = (uint32_t)((uint32_t)x[28] - ((uint32_t)x[1] >> 10));
  x[8] = x[19] + (104);
  x[9] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[23] << 2));
  x[10] = x[19] + (72);
  x[11] = (uint32_t)(0x30ULL);
  x[12] = (uint32_t)(0x60ULL);
  x[13] = (uint32_t)(0x2e000000ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x66660000ULL);
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  x[2] = (uint32_t)(0x3ULL);
  goto L_50b938;
L_50b920:;
  x[14] = (uint32_t)((uint32_t)x[3] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (-16))), &t, 1); }
L_50b928:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  x[8] = x[8] + (1);
  x[10] = x[10] + (2);
  if (fz) goto L_50bc04;
L_50b938:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_50b928;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-16))), 1); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] != 0) goto L_50b920;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 1); x[3] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[8] + (-8))), &t, 1); }
  if (fz) goto L_50b96c;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[2] : (uint64_t)(~0ULL));
  goto L_50b994;
L_50b96c:;
  x[4] = (uint32_t)((uint32_t)x[14] + (1));
  x[3] = (uint32_t)((uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[8]), &t, 1); }
  if ((uint32_t)x[14] == 0) goto L_50b98c;
  x[14] = (uint32_t)((uint32_t)x[4] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50b928;
  x[3] = (uint32_t)(0x10ULL);
L_50b98c:;
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[8] + (-8))), &t, 1); }
  x[3] = (uint32_t)(0xffffULL);
L_50b994:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (-16))), 2); x[4] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (-32))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[3]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[10] + (-16))), &t, 2); }
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[10] + (-32))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[4]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)(x[10]), &t, 2); }
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
  if ((uint32_t)x[14] == 0) goto L_50baa4;
  x[4] = (uint32_t)((uint32_t)x[14] + (1024));
  x[14] = (uint32_t)((uint32_t)x[14] & 0xfffULL);
  x[4] = (uint32_t)((uint32_t)x[4] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 1))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)((uint32_t)x[3] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[3]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> 7));
  x[5] = (uint32_t)((0 - (uint32_t)x[3] * (uint32_t)x[14]));
  x[6] = (uint32_t)((0 - (uint32_t)x[3] * (uint32_t)x[4]));
  x[14] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[14]);
  x[3] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[4]);
  x[4] = (uint32_t)((uint32_t)x[6] - (uint32_t)x[5]);
  x[7] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[6]);
  x[21] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[5]);
  x[24] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[6]);
  x[6] = (uint32_t)((uint32_t)x[6] - (uint32_t)x[14]);
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[3]);
  x[25] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[14]);
  x[3] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[3]);
  x[14] = (uint32_t)((uint32_t)x[4] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint32_t)x[7] + (4095));
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[4]));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[21] + (4095));
  x[7] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[7]));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint32_t)x[24] + (4095));
  x[4] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[21]));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[6] + (4095));
  x[24] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[24]));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint32_t)x[5] + (4095));
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[6]));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[25] + (4095));
  x[5] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[5]));
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint32_t)x[3] + (4095));
  x[28] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[4] >> 12));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[6] >> 12));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[5] >> 12));
  x[5] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[25]));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[3]));
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 12));
  x[30] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[7] >> 12));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[24] >> 12));
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[5] >> 12));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> 12));
  goto L_50bad0;
L_50baa4:;
  x[14] = (uint32_t)((uint32_t)x[3] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[3]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 7));
  x[4] = (uint32_t)(-(uint32_t)x[3]);
  x[5] = (uint32_t)((uint32_t)x[3]);
  x[6] = (uint32_t)((uint32_t)x[3]);
  x[7] = (uint32_t)((uint32_t)x[4]);
  x[28] = (uint32_t)((uint32_t)x[3]);
  x[30] = (uint32_t)((uint32_t)x[4]);
  x[14] = (uint32_t)((uint32_t)x[4]);
L_50bad0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[26] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50bb40;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[25] = (uint64_t)t; }
  if ((uint32_t)x[26] != 0) goto L_50bb64;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 1); x[21] = (uint64_t)t; }
  x[24] = (uint32_t)(0x18ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[26] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[21]);
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[24] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[24]);
  x[25] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[25]);
  x[21] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[26]);
  x[24] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[24] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[25] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[25] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[26] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[21] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[21] = x[24] >> 63;
  x[24] = (uint64_t)((int64_t)x[24] >> 35);
  x[21] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[21]);
  x[24] = x[25] >> 63;
  x[25] = (uint64_t)((int64_t)x[25] >> 35);
  x[24] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[24]);
  x[25] = x[26] >> 63;
  x[26] = (uint64_t)((int64_t)x[26] >> 35);
  x[25] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[25]);
  goto L_50bb64;
L_50bb40:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 1); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[26] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[24]);
  x[25] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[25]);
  x[26] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[26]);
  x[21] = (uint32_t)((uint32_t)x[24] >> 4);
  x[24] = (uint32_t)((uint32_t)x[25] >> 4);
  x[25] = (uint32_t)((uint32_t)x[26] >> 4);
L_50bb64:;
  x[21] = (uint32_t)((uint32_t)x[21] & 0xffULL);
  x[24] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[25] = (uint32_t)((uint32_t)x[25] & 0xffULL);
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[27]);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xff00ULL) | (((uint32_t)x[24] << 8) & 0xff00ULL));
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[27]);
  x[26] = (uint32_t)((uint32_t)x[30] + (uint32_t)x[1]);
  x[28] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[27]);
  x[7] = (uint32_t)((uint32_t)x[7] + (uint32_t)x[1]);
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[27]);
  x[6] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[1]);
  x[3] = (uint32_t)((uint32_t)x[5] + ((uint32_t)x[3] << 16));
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xff0000ULL) | (((uint32_t)x[25] << 16) & 0xff0000ULL));
  x[14] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[26] << 16));
  x[7] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[7] << 16));
  x[4] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[6] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (36))), &t, 4); }
  x[3] = (uint32_t)((uint32_t)x[21] | (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1384))), 8); x[3] = (uint64_t)t; }
  x[4] = x[3] + (48);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[14] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[3] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[3] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[3]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (40))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[4] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[3]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (40))), 8); x[14] = (uint64_t)t; }
  x[3] = (x[3] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[17] + (40))), &t, 8); }
  goto L_50b928;
L_50bc04:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (115))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_50bc7c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (240))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50bc74;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (306))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0xffffffffffffcec0ULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 7);
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] << 6));
  x[11] = (uint32_t)(0x8889ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x88880000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[11] = (uint32_t)(0xe21dULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x532a0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[0] = (uint64_t)t; }
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 38);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[2] = x[8] >> 37;
  x[3] = (uint32_t)((uint32_t)x[9] + (64));
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (115))), 1); x[8] = (uint64_t)t; }
L_50bc74:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (115))), &t, 1); }
L_50bc7c:;
  if ((uint32_t)x[22] != 0) goto L_50bd7c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50bce4;
  if ((uint32_t)x[8] != 0) goto L_50bd4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2195))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549814UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Free_DyanamicDataCashi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  if (x[20] == 0) goto L_50bd4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2192))), 1); x[8] = (uint64_t)t; }
  x[9] = x[20] + x[8];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (2193))), &t, 1); }
  if (fz) goto L_50bd3c;
  if ((uint32_t)x[8] != 0) goto L_50bd4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (2576))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_50bd54;
  goto L_50bd60;
L_50bce4:;
  x[1] = (uint32_t)(0x80ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_50bd4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x19f8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0xc0ULL);
  x[3] = (uint32_t)(0xc0ULL);
  x[4] = (uint32_t)(0xc0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[0] = x[20];
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2223))), &t, 1); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x912ab0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5033b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_DamageStringsP11CHAR_ACTIONPKchhh
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_50bd54;
  goto L_50bd60;
L_50bd3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (2577))), &t, 1); }
L_50bd4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_50bd60;
L_50bd54:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
L_50bd60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_50bd7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_50b7b4(0x50b7b4UL, (void *)&asm_50b7b4);
