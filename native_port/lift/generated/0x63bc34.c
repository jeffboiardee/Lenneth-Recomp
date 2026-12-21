#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17Camera_ControlSubv @ 0x53bc34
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

static lift_x01 asm_53bc34(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x19c8ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[10] = (uint64_t)t; }
  x[9] = x[8] + x[9];
  if ((uint32_t)x[10] == 0) goto L_53bd84;
L_53bc78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (369))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_53bdf8;
  x[11] = (uint32_t)((uint32_t)x[10] + (-3));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_53be38;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (370))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53bf20;
  if ((uint32_t)x[11] != 0) goto L_53c09c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (362))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_53bcb0;
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (363))), &t, 1); }
L_53bcb0:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (362))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (371))), 1); x[9] = (uint64_t)t; }
  x[11] = (fz) ? (uint64_t)(uint64_t)&LIFT_DATA_AT(0x914660UL) : (uint64_t)((uint64_t)&LIFT_DATA_AT(0x914670UL));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[12] = (uint64_t)t; }
  x[9] = x[11] + (x[9] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x914618UL)), 8); v[0] = (u128)t; }
  x[11] = x[12] + (24);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-4))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-2))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x60ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[8] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[12] + (12))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (8))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (344))), 8); x[10] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (344))), &t, 8); }
  x[9] = (uint32_t)(0x1b3bULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  if (!fz) goto L_53c09c;
  x[9] = (uint32_t)(0x1b32ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (7))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c090;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1eULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (9))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
  goto L_53c094;
L_53bd84:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6598))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_53bda0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_53bda0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2568))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_53c03c;
L_53bda0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53bde4;
  x[12] = 0ULL;
  x[13] = x[8] + (1728);
  goto L_53bdc4;
L_53bdb8:;
  x[12] = x[12] + (1);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53bde4;
L_53bdc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[12] << 3))), 8); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53bdb8;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (1920))), &t, 4); }
  goto L_53bdb8;
L_53bde4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (360))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53be68;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7988))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-50));
  goto L_53be98;
L_53bdf8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (370))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53bf04;
  if ((uint32_t)x[11] != 0) goto L_53c09c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (371))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (332))), &t, 2); }
  x[10] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (334))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (371))), &t, 1); }
  if (!fz) goto L_53c09c;
  x[10] = (uint32_t)(0x1e01ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (370))), &t, 2); }
  goto L_53c09c;
L_53be38:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53c09c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (352))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53bf94;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53bfb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (354))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (353))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-8));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  goto L_53bfac;
L_53be68:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x80ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6852))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] << 3);
  x[12] = (uint32_t)((uint32_t)x[10] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  x[11] = (uint32_t)(0xffceULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
L_53be98:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x3acULL);
  x[13] = (uint32_t)(0x14ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x3acULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)(0xffffffffffffad30ULL);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11] * (uint32_t)x[13]);
  x[12] = (uint32_t)(0x60b7ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xb60b0000ULL);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[12] >> 32;
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[11] >> 7);
  x[11] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[11] >> 31));
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6854))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (355))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53befc;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53bc78;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (358))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_53bf5c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (357))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0ULL);
  goto L_53bf78;
L_53befc:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (359))), &t, 1); }
  goto L_53bc78;
L_53bf04:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53bfc8;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53bfd4;
  x[11] = (uint32_t)(0x20ULL);
  x[10] = (uint32_t)(0x60ULL);
  goto L_53bfdc;
L_53bf20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (371))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8889ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x88880000ULL);
  x[12] = (uint32_t)((uint32_t)x[10] << 6);
  x[11] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[12] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[11] = x[11] >> 36;
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (32));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (332))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (333))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (334))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (371))), &t, 1); }
  if (!fz) goto L_53c09c;
  goto L_53c034;
L_53bf5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (356))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (357))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  x[13] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[11]) : 0);
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
L_53bf78:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (359))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (358))), &t, 1); }
  if ((fc && !fz)) goto L_53bc78;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (355))), &t, 1); }
  goto L_53bc78;
L_53bf94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (354))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (2));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0xffffffffffffff80ULL);
  x[10] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
L_53bfac:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (354))), &t, 1); }
  goto L_53bfb8;
L_53bfb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (354))), 1); x[10] = (uint64_t)t; }
L_53bfb8:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (332))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (333))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (334))), &t, 1); }
  goto L_53c09c;
L_53bfc8:;
  x[11] = (uint32_t)(0x60ULL);
  x[10] = (uint32_t)(0x20ULL);
  goto L_53bfdc;
L_53bfd4:;
  x[10] = (uint32_t)(0x40ULL);
  x[11] = (uint32_t)(0x40ULL);
L_53bfdc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (371))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x8889ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x88880000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  x[14] = (uint32_t)((uint32_t)x[12] << 6);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[11] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[11] * (uint64_t)(uint32_t)(uint32_t)x[13]);
  x[14] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[14] * (uint64_t)(uint32_t)(uint32_t)x[13]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  x[11] = x[11] >> 36;
  x[13] = x[14] >> 36;
  x[10] = x[10] >> 36;
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (32));
  x[13] = (uint32_t)((uint32_t)x[13] + (32));
  x[10] = (uint32_t)((uint32_t)x[10] + (32));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (332))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[9] + (333))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (334))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (371))), &t, 1); }
  if (!fz) goto L_53c09c;
L_53c034:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (369))), &t, 1); }
  goto L_53c09c;
L_53c03c:;
  if ((((uint32_t)x[11] >> 7) & 1) != 0) goto L_53c670;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x424ULL);
  x[14] = (uint32_t)((uint32_t)x[12] + (-1060));
  x[12] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53bda0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x80ULL);
  x[14] = (uint32_t)((uint32_t)x[12] + (-128));
  x[12] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53bda0;
  x[11] = (uint32_t)((uint32_t)x[11] | 0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6598))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (6606))), &t, 2); }
  goto L_53bda0;
L_53c090:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (7))), &t, 1); }
L_53c094:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 1); }
L_53c09c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2512))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c644;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c644;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0xa0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53c644;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a38ULL);
  x[19] = x[19] + (1216);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[12] = (uint64_t)t; }
  x[11] = x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 4); x[11] = (uint64_t)t; }
  x[10] = x[10] + x[11];
  x[20] = x[10] + (20);
  if ((uint32_t)x[12] == 0) goto L_53c210;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6714))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6718))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x180ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6716))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[11] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[24] << 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 2); x[25] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (18))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[10] + (-1920));
  x[10] = (uint32_t)((uint32_t)x[10] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (247))), 1); x[9] = (uint64_t)t; }
  x[0] = sp + (16);
  x[1] = sp + (8);
  x[2] = sp + (4);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[3] = sp;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[8] = (uint32_t)(0xffffffffffff9c00ULL);
  x[9] = (uint32_t)(0x851fULL);
  x[10] = (uint32_t)((uint32_t)x[25] & 0xfffffff0ULL);
  x[11] = (uint32_t)(0xeULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[24] << 8));
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] | 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[11] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ffeULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[9] = (uint32_t)((uint32_t)x[8] + (-984));
  x[10] = (uint32_t)(0x400ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (10))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)(0x1b2fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6854))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  x[12] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] >> 10));
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (8))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[5] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
L_53c210:;
  x[9] = (uint32_t)(0x1a40ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53c33c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6722))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6726))), 2); x[25] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x180ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6724))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[12] = (uint32_t)((uint32_t)x[10] + (-1920));
  x[10] = (uint32_t)((uint32_t)x[10] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  x[11] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[25] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 2); x[26] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (239))), 1); x[9] = (uint64_t)t; }
  x[0] = sp + (16);
  x[1] = sp + (8);
  x[2] = sp + (4);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[3] = sp;
  x[21] = x[20] + (14);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[8] = (uint32_t)(0xffffffffffff9c00ULL);
  x[9] = (uint32_t)(0x851fULL);
  x[10] = (uint32_t)((uint32_t)x[26] & 0xfffffff0ULL);
  x[11] = (uint32_t)(0xeULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[25] << 8));
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] | 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[11] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ffeULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[9] = (uint32_t)((uint32_t)x[8] + (-984));
  x[10] = (uint32_t)(0x400ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (10))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)(0x1b2fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6854))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  x[12] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] >> 10));
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (8))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[5] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
L_53c33c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6728))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6732))), 2); x[25] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x180ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6730))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[25] << 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 2); x[26] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (18))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[9] + (-1920));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  x[21] = (uint32_t)(0x1b2fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 1); x[8] = (uint64_t)t; }
  x[0] = sp + (16);
  x[1] = sp + (8);
  x[2] = sp + (4);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[3] = sp;
  x[20] = x[20] + (28);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[9] = (uint32_t)((uint32_t)x[26] & 0xfffffff0ULL);
  x[10] = (uint32_t)(0xeULL);
  x[8] = (uint32_t)(0xffffffffffff9c00ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)(0x851fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[25] << 8));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[9] | 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[10] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ffeULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[9] = (uint32_t)((uint32_t)x[8] + (-984));
  x[10] = (uint32_t)(0x400ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (10))), 2); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6854))), 2); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[21] << 0))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] >> 10));
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (8))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[5] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)(0xb8ULL);
  x[0] = sp + (16);
  x[1] = sp + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (18))), &t, 2); }
  x[2] = sp + (4);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[10] = (uint32_t)((uint32_t)x[9] + (-1920));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 1); x[8] = (uint64_t)t; }
  x[3] = sp;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x8080ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x40800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[0] = sp + (16);
  x[1] = sp + (8);
  x[2] = sp + (4);
  x[12] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (14680064));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[9] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (8))) + 4), &t, 4); }
  x[8] = x[12] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[3] = sp;
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6540))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (18))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 1));
  x[10] = (uint32_t)((uint32_t)x[9] + (-1920));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x4040ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x40800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[0] = sp + (16);
  x[1] = sp + (8);
  x[2] = sp + (4);
  x[12] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (14680064));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[9] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (8))) + 4), &t, 4); }
  x[8] = x[12] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[3] = sp;
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6544))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (18))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 1));
  x[10] = (uint32_t)((uint32_t)x[9] + (-1920));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[11] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4080ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x40400000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[9] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (8))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] + (14680064));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (16))), &t, 4); }
  x[8] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[19]), &t, 8); }
L_53c644:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c6a0;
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
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_53c670:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (1920))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53c684;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (1920))), &t, 4); }
L_53c684:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_53bda0;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53bda0;
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  goto L_53bda0;
L_53c6a0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_53bc34(0x53bc34UL, (void *)&asm_53bc34);
