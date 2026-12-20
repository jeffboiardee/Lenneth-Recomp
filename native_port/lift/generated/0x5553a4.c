#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13CFieldMessage13setSceMessageEiiiii14CS_Mes_ConvWinb @ 0x4553a4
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

static lift_x01 asm_4553a4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[3] + 1) : (uint64_t)(uint32_t)x[3]);
  x[8] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[19] = (uint32_t)((uint32_t)x[7]);
  x[21] = (uint32_t)((uint32_t)x[6]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xa0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[0];
  if (!fz) goto L_455430;
  x[8] = (uint32_t)((uint32_t)x[1] + (36));
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) == 0) goto L_455444;
L_4553e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2000000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & ~(uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_455404;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (4))), &t, 4); }
L_455404:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2836))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0xffffffffffff6fefULL);
  x[10] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[20]), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_45544c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2838))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_455454;
  goto L_455464;
L_455430:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_455544;
  x[8] = (uint32_t)(0x18ULL);
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_4553e0;
L_455444:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (4))), &t, 4); }
L_45544c:;
  x[22] = (uint32_t)(0x1ULL);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_455464;
L_455454:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[8] + (-5));
L_455464:;
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[2]));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (2854))), &t, 2); }
  x[2] = (uint32_t)((uint32_t)x[19] & 0x1ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[5]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2836))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[20] + (2838))), &t, 2); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (2824))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[20] + (2828))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x455928UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage16MessageStartInitEib
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[21] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2871))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (2873))), &t, 1); }
  if ((fc && !fz)) goto L_4554c0;
  x[8] = (uint64_t)(int64_t)(int8_t)(uint32_t)x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x903b18UL) + (x[8] << 2))), 4); x[0] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x903b18UL);
  goto L_4554c4;
L_4554c0:;
  x[0] = (uint32_t)(0ULL);
L_4554c4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa498UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager13setWindowTypeEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2874))), 1); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2852))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b2dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager12setFontGroupEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2879))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b349cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager19convFontShadowColorEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (2776))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3828UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager14setShadowColorEj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) == 0) goto L_45550c;
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_45550c;
  x[0] = (uint32_t)(0ULL);
  goto L_455534;
L_45550c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2878))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[22] ^ 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x4ULL);
  x[10] = (uint32_t)((uint32_t)x[11] | (uint64_t)(uint32_t)((uint32_t)x[10] >> 2));
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_455528;
  x[10] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2846))), &t, 2); }
L_455528:;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x10ULL);
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
L_455534:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_455544:;
  x[8] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x128ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_455560;
L_455550:;
  x[8] = (uint32_t)((uint32_t)x[1] + (74));
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_4553e0;
  goto L_455444;
L_455560:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffffffffffef72ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1278))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x27ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4555ac;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = x[10] << (x[9] & 63);
  x[10] = 0x8427ULL;
  x[10] = (x[10] & ~0xffff0000ULL) | 0xc0d20000ULL;
  x[10] = (x[10] & ~0xffff00000000ULL) | 0x8400000000ULL;
  { uint64_t r = (uint64_t)(x[9]) & (uint64_t)(x[10]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4555ac;
  x[8] = (uint32_t)((uint32_t)x[1] + (37));
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_4553e0;
  goto L_455444;
L_4555ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4555c4;
  x[8] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_4553e0;
  goto L_455444;
L_4555c4:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x50ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4555e4;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4555e4;
  x[8] = (uint32_t)(0x9aULL);
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_4553e0;
  goto L_455444;
L_4555e4:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4555f4;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0xaaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455550;
L_4555f4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf93ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_455638;
  x[9] = (uint32_t)((uint32_t)x[8] + (-3988));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_455688;
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x7dULL);
  x[10] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[9] & 31));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x200000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_455680;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4556a0;
L_455628:;
  x[8] = (uint32_t)((uint32_t)x[1] + (53));
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_4553e0;
  goto L_455444;
L_455638:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-3611));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x27ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4556a0;
  x[9] = (uint32_t)(0x1ULL);
  x[8] = x[9] << (x[8] & 63);
  x[9] = 0xe001ULL;
  x[9] = (x[9] & ~0xffff0000ULL) | 0x80000000ULL;
  x[9] = (x[9] & ~0xffff00000000ULL) | 0x8000000000ULL;
  { uint64_t r = (uint64_t)(x[8]) & (uint64_t)(x[9]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4556a0;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x70ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4556a0;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4556a0;
  x[8] = (uint32_t)(0xdeULL);
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_4553e0;
  goto L_455444;
L_455680:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x13ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455550;
L_455688:;
  x[9] = (uint32_t)(0x11e2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455628;
  x[9] = (uint32_t)(0x1040ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455550;
L_4556a0:;
  x[8] = (uint32_t)((uint32_t)x[1]);
  x[9] = (uint32_t)((uint32_t)x[3] + (10));
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_4553e0;
  goto L_455444;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4553a4(0x4553a4UL, (void *)&asm_4553a4);
