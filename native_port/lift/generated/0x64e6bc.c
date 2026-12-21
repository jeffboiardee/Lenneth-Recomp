#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14Draw_BgFlrGlenv @ 0x54e6bc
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

static lift_x01 asm_54e6bc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-496);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (416))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (432))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (432))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (448))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (448))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (464))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (464))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (480))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (480))) + 8), &t, 8); }
  x[29] = sp + (480);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b2fULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  x[24] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfc40ULL);
  x[25] = (uint32_t)(0xaULL);
  x[19] = sp + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[22] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6854))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(0x3ff6ULL);
  x[28] = (uint32_t)(0x40ULL);
  x[27] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
L_54e72c:;
  x[8] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[26]);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x9ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[25]));
  x[8] = (uint32_t)((uint32_t)x[28] - ((uint32_t)x[8] << 2));
  x[0] = sp + (24);
  x[2] = sp + (20);
  x[3] = sp + (16);
  x[1] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (26))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (24))), 2); x[8] = (uint64_t)t; }
  x[24] = x[24] + (1);
  x[25] = (uint32_t)((uint32_t)x[25] + (-1));
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x16ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + (96));
  x[19] = x[19] + (8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  if (!fz) goto L_54e72c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0xfc40ULL);
  x[10] = (uint32_t)(0x1b2fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[11] = sp + (32);
  x[24] = 0ULL;
  x[25] = (uint32_t)(0xaULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (6880))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)(0x3ff6ULL);
  x[19] = x[11] + (176);
  x[28] = (uint32_t)(0x110ULL);
  x[27] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
L_54e7b4:;
  x[8] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[26]);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x9ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[25]));
  x[8] = (uint32_t)((uint32_t)x[28] - ((uint32_t)x[8] << 2));
  x[0] = sp + (24);
  x[2] = sp + (20);
  x[3] = sp + (16);
  x[1] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (26))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (24))), 2); x[8] = (uint64_t)t; }
  x[24] = x[24] + (1);
  x[25] = (uint32_t)((uint32_t)x[25] + (-1));
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x16ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + (96));
  x[19] = x[19] + (8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  if (!fz) goto L_54e7b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b2aULL);
  x[11] = (uint32_t)(0x5fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6478))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[27] = (uint64_t)t; }
  x[8] = (uint32_t)(0x515fULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[6] = (uint64_t)t; }
  x[2] = (uint32_t)(0x101ULL);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0x10000ULL);
  x[2] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[2]);
  x[4] = (uint32_t)(0x2cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[2] = x[6] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[12] = (uint64_t)t; }
  x[5] = sp + (32);
  x[21] = (uint32_t)(0x2493ULL);
  x[14] = (uint32_t)(0x8080ULL);
  x[26] = 0ULL;
  x[8] = (uint32_t)(0x9ULL);
  x[5] = x[5] + (176);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xffff0000ULL) | 0x92490000ULL);
  x[16] = (uint32_t)(0x3ULL);
  x[17] = (uint32_t)(0x2ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x2c800000ULL);
  x[1] = (uint32_t)(0x2f80ULL);
  x[24] = (uint32_t)(0x2f83ULL);
  x[25] = (uint32_t)(0x8d00ULL);
  x[19] = (uint32_t)(0x8d2fULL);
  goto L_54e8ac;
L_54e898:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(0x14ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = x[5] + (8);
  x[26] = x[7];
  if (fz) goto L_54ee2c;
L_54e8ac:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-168))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[7] = x[26] + (1);
  if ((((uint32_t)x[2] >> 31) & 1) != 0) goto L_54e898;
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-176))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_54e898;
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (2))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[23]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_54e898;
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-174))), 2); x[27] = (uint32_t)(int32_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[23]);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_54e898;
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[27] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (-166))), 2); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-168))), 2); x[30] = (uint32_t)(int32_t)t; }
  x[27] = (uint32_t)((uint32_t)x[26] + (-10));
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0x9ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[30] + ((uint32_t)x[2] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (20))), &t, 4); }
  x[28] = (uint32_t)((uint32_t)x[26] + (-9));
  x[27] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[27] : (uint64_t)((uint32_t)x[8] + 1));
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (2))), 2); x[2] = (uint64_t)t; }
  x[26] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[8]));
  { int16_t t = 0; memcpy(&t, (const void *)(x[5]), 2); x[28] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(0xaaabULL);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[23]);
  x[26] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[26]);
  x[2] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[2] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (10))), 2); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 2); x[28] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[26] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[26] * (uint64_t)(uint32_t)(uint32_t)x[15]);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[2] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-168))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-160))), 2); x[4] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-176))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[26] = x[26] >> 33;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[20] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[26] + (30));
  x[4] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[3]);
  x[11] = (uint32_t)(0x6667ULL);
  x[30] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[2]);
  x[4] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[26]);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x66660000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-166))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[30] << 48)) >> 48) << 1);
  x[4] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[4] * (int64_t)(int32_t)(uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (1384))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (28));
  x[13] = x[4] >> 32;
  x[4] = x[4] >> 63;
  x[20] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[30]);
  x[13] = (uint32_t)((uint32_t)x[4] + (uint64_t)((int32_t)(uint32_t)x[13] >> 4));
  x[4] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[21]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[20] * (int64_t)(int32_t)(uint32_t)x[21]);
  x[4] = x[4] >> 32;
  x[6] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[23]);
  x[11] = x[11] >> 32;
  x[9] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[6] << 16);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[20] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[6] - (uint32_t)x[13]);
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 5));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 4));
  x[9] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[9] >> 31));
  x[11] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[11] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[20] | 0x3ULL;
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[17]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (-174))), 2); x[28] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[13] << 16);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[2]), &t, 8); }
  x[6] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[9]);
  x[3] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[3]);
  x[20] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[4]);
  x[6] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[10]);
  x[4] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[4]);
  x[10] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[2] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[2] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[2] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[2] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[10] = (uint64_t)t; }
  x[4] = (uint32_t)(0x80ULL);
  x[20] = (uint32_t)(0x83ULL);
  x[27] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[27]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (5910))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6478))), 2); x[6] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[2] + (40))), &t, 4); }
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | (((uint32_t)x[3] << 16) & 0xffff0000ULL));
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[6] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[2] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (312))), 8); x[4] = (uint64_t)t; }
  x[27] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[27] * (uint64_t)(uint32_t)(uint32_t)x[15]);
  x[27] = x[27] >> 33;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[20] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] + (30));
  x[2] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[23]);
  x[28] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[27]);
  x[4] = (x[4] & ~0x3ULL) | ((x[20] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[10] = (uint64_t)t; }
  x[15] = (uint32_t)(0xffffffff99999999ULL);
  x[28] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[28] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[30] = x[28] >> 63;
  x[4] = x[28] >> 36;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (312))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[28] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[30]);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[4]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[2]);
  x[28] = (x[28] & ~0x3ULL) | ((x[20] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[22] + (312))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[4] = (uint64_t)t; }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[20] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[9]);
  x[28] = x[4] + (48);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[10] + (1384))), &t, 8); }
  x[2] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[2]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-176))), 2); x[28] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-168))), 2); x[30] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (48))), 8); x[13] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[20] << 16));
  x[9] = (uint32_t)((uint32_t)x[30] + ((uint32_t)x[9] << 16));
  x[2] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[2] << 16));
  x[11] = (uint32_t)((uint32_t)x[30] + ((uint32_t)x[11] << 16));
  x[13] = x[13] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[4] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[4] + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[4] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[4] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[4] + (84))), &t, 4); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[4] + (48))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (5910))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6478))), 2); x[11] = (uint64_t)t; }
  x[3] = (uint32_t)(0x8a00ULL);
  x[6] = (uint32_t)(0x8a2fULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | (((uint32_t)x[11] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[4] + (80))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[4] + (88))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[4] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[4] + (72))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (312))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (312))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (1384))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[22] + (312))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (1384))), 8); x[28] = (uint64_t)t; }
  x[9] = x[28] + (48);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[2] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (48))), 8); x[3] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[5]), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[3] = x[3] | 0x3ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (2))), 2); x[30] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (10))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[28] + (48))), &t, 8); }
  x[3] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[26]);
  x[6] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 48) << 1);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x66660000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[6] + (28));
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[20] = x[11] >> 32;
  x[11] = x[11] >> 63;
  x[26] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[3] * (int64_t)(int32_t)(uint32_t)x[21]);
  x[6] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[4] * (int64_t)(int32_t)(uint32_t)x[21]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[20] >> 4));
  x[20] = x[26] >> 32;
  x[6] = x[6] >> 32;
  x[3] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[3]);
  x[4] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[4]);
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> 5));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[4] >> 4));
  x[3] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[3] >> 31));
  x[4] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[4] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[23]);
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  x[4] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[17]));
  x[6] = (uint32_t)((uint32_t)x[11] << 16);
  x[20] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[3]);
  x[13] = (uint32_t)((uint32_t)x[13] << 16);
  x[9] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[9]);
  x[26] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[6]);
  x[20] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[13]);
  x[6] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[6]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[28] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[28] + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[28] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[28] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (84))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (5910))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (6478))), 2); x[13] = (uint64_t)t; }
  x[6] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[28] + (80))), &t, 4); }
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[9] = (uint32_t)(0x83ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | (((uint32_t)x[13] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[28] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[28] + (88))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (72))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (1384))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1152))), 8); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[27]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[15]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[2] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[30] + (uint32_t)x[23]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[13] = (x[13] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1152))), 8); x[2] = (uint64_t)t; }
  x[13] = x[10] >> 63;
  x[10] = x[10] >> 36;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[20] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[20] = (x[20] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[22] + (1152))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[13] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[3]);
  x[10] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[10]);
  x[6] = x[13] + (48);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[5]), 2); x[6] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[4]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (48))), 8); x[4] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[2] << 16));
  x[10] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[10] << 16));
  x[3] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[3] << 16));
  x[11] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[11] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[13] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[13] + (56))) + 4), &t, 4); }
  x[2] = x[4] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[13] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (84))), &t, 4); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[13] + (48))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5910))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6478))), 2); x[2] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8a00ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[13] + (80))), &t, 4); }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[10] << 16) & 0xffff0000ULL));
  x[10] = (uint32_t)(0x8a2fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[2] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[13] + (88))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (72))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1152))), 8); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(0x30ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1152))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[22] + (1152))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5906))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (48);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | (((uint32_t)x[11] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (24))), &t, 4); }
  x[10] = (uint32_t)(0x4f30ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 4); }
  x[10] = (uint32_t)(0x4f5fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[10] = (uint64_t)t; }
  x[11] = x[10] + (48);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (312))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (312))), 8); x[9] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[22] + (312))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (30))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5908))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (38))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[13] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (22))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (38))), &t, 2); }
  x[10] = (uint32_t)(0x5130ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (24))), &t, 4); }
  x[11] = (uint32_t)(0x6030ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (32))), &t, 4); }
  x[11] = (uint32_t)(0x605fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[2] << 16) & 0xffff0000ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[10] = (uint64_t)t; }
  x[11] = x[10] + (48);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (312))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (312))), 8); x[9] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[22] + (312))), &t, 8); }
  goto L_54e898;
L_54ee2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_54ee60;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (464))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (464))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (496);
  return lift_x01{x[0], x[1]};
L_54ee60:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_54e6bc(0x54e6bcUL, (void *)&asm_54e6bc);
