#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z23DrawPolyFT4_DynamicPartPmssssiiPK10STAND_TEX2S2_PK11CHAR_ACTIONi @ 0x5404d8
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

static lift_x01 asm_5404d8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[24] = (uint32_t)((uint32_t)x[2]);
  x[2] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  if (x[0] == 0) goto L_540928;
  x[21] = x[7];
  if (x[7] == 0) goto L_540928;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (16))), 8); x[27] = (uint64_t)t; }
  x[20] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[4]);
  x[23] = (uint32_t)((uint32_t)x[4]);
  x[26] = (uint32_t)((uint32_t)x[3]);
  x[25] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint32_t r = (uint32_t)((uint32_t)x[20]) & (uint32_t)(0x100ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x1ULL);
  x[2] = sp + (32);
  x[3] = sp + (28);
  x[4] = sp + (36);
  x[0] = (uint32_t)((uint32_t)x[6]);
  x[1] = x[27];
  x[22] = (uint32_t)((uint32_t)x[6]);
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((sp + (12))), &t, 4); }
  x[28] = (uint32_t)((!fz) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[12] = (uint32_t)((uint32_t)x[28] * (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (10))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[10] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[8] >> 10));
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (13))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[26] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[9] >> 10));
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[27] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[28]);
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[9] = (uint32_t)((uint32_t)x[10] << 16);
  x[11] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[27] << 0));
  if ((((uint32_t)x[12] >> 5) & 1) != 0) goto L_540654;
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[10] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 4); }
  goto L_54067c;
L_540654:;
  x[10] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (20))), &t, 4); }
L_54067c:;
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (7))), 1); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0xff01ULL);
  x[13] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[15] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5406cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5406f4;
L_5406cc:;
  x[14] = (uint32_t)((uint32_t)x[23] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_540770;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_540750;
  if ((uint32_t)x[14] != 0) goto L_54079c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[15]);
  goto L_5407a4;
L_5406f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[15] = (uint64_t)(int64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[23] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
  x[16] = (uint32_t)(0ULL);
  x[15] = x[14] + (x[15] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6464))), 2); x[15] = (uint64_t)t; }
  if ((fc && !fz)) goto L_540958;
  x[17] = x[23] & 0xfcULL;
  x[2] = 0x54073cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9146baUL) + (x[17] << 0))), 1); x[3] = (uint64_t)t; }
  x[2] = x[2] + (x[3] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[4] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9146baUL);
  switch (x[2]) { case 0x54073cULL: goto L_54073c; case 0x540764ULL: goto L_540764; case 0x54076cULL: goto L_54076c; case 0x540778ULL: goto L_540778; case 0x540788ULL: goto L_540788; case 0x540798ULL: goto L_540798; case 0x5407a8ULL: goto L_5407a8; case 0x5407c0ULL: goto L_5407c0; case 0x5407c4ULL: goto L_5407c4; case 0x5407d4ULL: goto L_5407d4; case 0x540820ULL: goto L_540820; case 0x540840ULL: goto L_540840; case 0x54086cULL: goto L_54086c; case 0x540980ULL: goto L_540980; case 0x540998ULL: goto L_540998; default: abort(); }  // jump table
L_54073c:;
  x[16] = x[14] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[22] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6512))), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5407c0;
  goto L_5407c4;
L_540750:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[20] & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
  x[14] = x[14] + ((uint64_t)(uint32_t)(uint32_t)x[15] << 1);
L_540764:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6512))), 2); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[15]);
L_54076c:;
  goto L_5407a4;
L_540770:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[14] = (uint64_t)t; }
L_540778:;
  x[16] = (uint32_t)((uint32_t)x[20] & 0x3ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
L_540788:;
  x[14] = x[14] + ((uint64_t)(uint32_t)(uint32_t)x[16] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6528))), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
L_540798:;
  goto L_5407a4;
L_54079c:;
  x[15] = (uint32_t)(0ULL);
  x[16] = (uint32_t)(0ULL);
L_5407a4:;
  x[14] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_5407a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (2128))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
  x[15] = x[14] + ((uint64_t)(uint32_t)(uint32_t)x[15] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6448))), 2); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5407c4;
L_5407c0:;
  x[16] = (uint32_t)(0ULL);
L_5407c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (32))), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (x[4] == 0) goto L_540820;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[2] = (uint64_t)t; }
L_5407d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[3] = (uint64_t)t; }
  if (!fz) goto L_540834;
  { int8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[17] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[17] >> 31) & 1) == 0) goto L_54083c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (2261))), 1); x[17] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[17] + (-1));
  x[1] = (uint32_t)((uint32_t)x[1] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_54083c;
  x[1] = (uint32_t)(0x1b26ULL);
  x[16] = (uint64_t)&LIFT_DATA_AT(0x914790UL) + (x[17] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (x[1] << 0))), 1); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (-2))), 2); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] & 0x1ULL);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
  x[16] = x[14] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[16] << 1);
  goto L_54085c;
L_540820:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[3] = (uint64_t)t; }
  if (fz) goto L_540844;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_540854;
L_540834:;
  x[16] = x[14] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[17] << 1);
  goto L_54085c;
L_54083c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (2185))), 1); x[17] = (uint64_t)t; }
L_540840:;
  if (x[17] != 0) goto L_540848;
L_540844:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[17] = (uint64_t)t; }
L_540848:;
  x[16] = x[14] + (x[16] << 5);
  x[16] = x[16] + (x[17] << 1);
  goto L_54085c;
L_540854:;
  x[16] = x[14] + (x[16] << 5);
  x[16] = x[16] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[17] << 1);
L_54085c:;
  x[17] = (uint32_t)(0x1530ULL);
  x[16] = x[16] + x[17];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[16] = (uint64_t)t; }
L_54086c:;
  x[12] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  if ((((uint32_t)x[17] >> 0) & 1) != 0) goto L_540880;
  x[11] = (uint32_t)(0x2c000000ULL);
  goto L_5408a0;
L_540880:;
  x[11] = (x[17] >> 1) & 0x3ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x912a40UL) + (x[11] << 2))), 4); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x9fULL);
  x[13] = (uint32_t)((uint32_t)x[15] & (uint32_t)x[13]);
  x[15] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[13]);
  x[11] = (uint32_t)(0x2e000000ULL);
L_5408a0:;
  x[12] = (uint32_t)((uint32_t)x[12] << 16);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[12] = (uint32_t)((uint32_t)x[12] + (-65536));
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[3]);
  x[13] = (uint32_t)((uint32_t)x[9] << 8);
  x[12] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[12] >> 16));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[10] >> 16));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[16] << 16));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[15] << 16));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1384))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[14] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
L_540928:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5409b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_540958:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5409a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[4] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[22] & 0x7ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5409b0;
  x[16] = (uint32_t)((uint32_t)x[16] | 0x8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5407c0;
  goto L_5407c4;
L_540980:;
  x[16] = (uint32_t)((uint32_t)x[20] & 0x3ULL);
  x[16] = x[14] + ((uint64_t)(uint32_t)(uint32_t)x[16] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6528))), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5407c0;
  goto L_5407c4;
L_540998:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5407c0;
  goto L_5407c4;
L_5409a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[4] = (uint64_t)t; }
  goto L_5407c4;
L_5409b0:;
  x[16] = (uint32_t)((uint32_t)x[16] + (12));
  goto L_5407c4;
L_5409b8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5404d8(0x5404d8UL, (void *)&asm_5404d8);
