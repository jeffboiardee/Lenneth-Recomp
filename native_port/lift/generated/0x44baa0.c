#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z27drawCharacterListSmartPhonev @ 0x34baa0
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

static lift_x01 asm_34baa0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (20))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (73))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (65))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_34bc68;
  x[9] = (uint32_t)(0x1010101ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
L_34baf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb24000UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[19] = (uint64_t)t; }
  x[25] = (uint64_t)&LIFT_DATA_AT(0xb24000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xb24050UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xb24030UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xb24000UL);
  if ((uint32_t)x[8] == 0) goto L_34bc98;
  if (x[19] != 0) goto L_34bfb4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (8))), &t, 1); }
  x[9] = (uint32_t)(0x5aULL);
  x[0] = (uint32_t)(0x468ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  x[4] = (uint32_t)((uint32_t)x[20] + (50));
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x26ULL);
  x[2] = (uint32_t)(0x28ULL);
  x[3] = (uint32_t)(0x1deULL);
  x[5] = (uint32_t)(0x271aULL);
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ac94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindowC2Eiiiiiiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[8] + (8))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34aeacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow4InitEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_34bba4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[9] = (uint64_t)t; }
  x[10] = sp + (24);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (x[9] << 2))), &t, 4); }
L_34bba4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1736))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_34bbbc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[9] = (uint64_t)t; }
  x[10] = sp + (24);
  x[11] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (x[9] << 2))), &t, 4); }
L_34bbbc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1744))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_34bbd4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[9] = (uint64_t)t; }
  x[10] = sp + (24);
  x[11] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (x[9] << 2))), &t, 4); }
L_34bbd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1752))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_34bbec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[9] = (uint64_t)t; }
  x[10] = sp + (24);
  x[11] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (x[9] << 2))), &t, 4); }
L_34bbec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (28))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (28))) + 4), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (28))) + 4), &t, 4); }
  if (fz) goto L_34bcd0;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xadc168UL)), &t, 4); }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xadc000UL);
  if (fz) goto L_34bc24;
L_34bc14:;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xadc168UL) + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[12] = (uint64_t)&LIFT_DATA_AT(0xadc168UL);
L_34bc24:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34bc3c;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xadc168UL) + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[11] = (uint64_t)&LIFT_DATA_AT(0xadc168UL);
L_34bc3c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[10] = (uint64_t)t; }
  x[28] = x[26];
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34bce0;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xadc168UL) + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xadc168UL);
  if ((!fc || fz)) goto L_34bcf0;
  goto L_34bcf8;
L_34bc68:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_34baf8;
  x[9] = (uint32_t)((uint32_t)x[9]);
  x[11] = 0x34bc8cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e36d0UL) + (x[9] << 1))), 2); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x8e36d0UL);
  switch (x[11]) { case 0x34bc8cULL: goto L_34bc8c; case 0x34c214ULL: goto L_34c214; case 0x34c220ULL: goto L_34c220; case 0x34c22cULL: goto L_34c22c; default: abort(); }  // jump table
L_34bc8c:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 1); }
  goto L_34baf8;
L_34bc98:;
  if (x[19] == 0) goto L_34bfb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_34bfb4;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1116))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_34bfb4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_34bcc4;
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
L_34bcc4:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1116))), &t, 1); }
  goto L_34bfb4;
L_34bcd0:;
  x[9] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34bc14;
  goto L_34bc24;
L_34bce0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_34be10;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_34bcf8;
L_34bcf0:;
  x[10] = 0ULL;
  goto L_34bdb8;
L_34bcf8:;
  x[10] = x[9] & 0xeULL;
  x[13] = x[10];
  x[11] = (uint64_t)&LIFT_DATA_AT(0xadc16cUL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xb24064UL);
  goto L_34bd24;
L_34bd14:;
  x[11] = x[11] + (8);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[12] = x[12] + (8);
  if (fz) goto L_34bdb0;
L_34bd24:;
  { int32_t t = 0; memcpy(&t, (const void *)(((x[11] + (-4))) + 0), 4); x[16] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[11] + (-4))) + 4), 4); x[17] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34bd38;
  x[14] = x[8] + (x[16] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1728))), 8); x[14] = (uint64_t)t; }
L_34bd38:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34bd48;
  x[15] = x[8] + (x[17] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1728))), 8); x[15] = (uint64_t)t; }
L_34bd48:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[17] = (uint32_t)((uint32_t)x[17] & (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[0]);
  if (fz) goto L_34bd88;
  if ((uint32_t)x[16] != 0) goto L_34bd90;
L_34bd7c:;
  if ((uint32_t)x[17] != 0) goto L_34bd98;
L_34bd80:;
  if ((uint32_t)x[16] == 0) goto L_34bd14;
  goto L_34bda4;
L_34bd88:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (422))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[16] == 0) goto L_34bd7c;
L_34bd90:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (422))), 1); x[14] = (uint64_t)t; }
  if ((uint32_t)x[17] == 0) goto L_34bd80;
L_34bd98:;
  x[15] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (-4))), &t, 4); }
  if ((uint32_t)x[16] == 0) goto L_34bd14;
L_34bda4:;
  x[14] = (uint32_t)((uint32_t)x[14] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[12]), &t, 4); }
  goto L_34bd14;
L_34bdb0:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34be10;
L_34bdb8:;
  x[12] = x[10] << 2;
  x[11] = (uint64_t)&LIFT_DATA_AT(0xb24060UL) + x[12];
  x[12] = (uint64_t)&LIFT_DATA_AT(0xadc168UL) + x[12];
  x[9] = x[9] - x[10];
  x[13] = (uint64_t)&LIFT_DATA_AT(0xadc168UL);
  goto L_34bdec;
L_34bddc:;
  x[11] = x[11] + (4);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[12] = x[12] + (4);
  if (fz) goto L_34be10;
L_34bdec:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34bddc;
  x[10] = x[8] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1728))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_34bddc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (422))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 4); }
  goto L_34bddc;
L_34be10:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x8cULL);
  x[2] = (uint32_t)(0x18ULL);
  x[3] = (uint32_t)(0x3ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x8e36e9UL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x8c7641UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0x8e36e9UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c7641UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb24030UL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xdcULL);
  x[2] = (uint32_t)(0x50ULL);
  x[3] = (uint32_t)(0x3ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x8e36fbUL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x8ca9d5UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xb24030UL);
  x[21] = (uint64_t)&LIFT_DATA_AT(0x8e36fbUL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8ca9d5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x94f6b9UL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb24010UL)), &t, 8); }
  x[23] = (uint64_t)&LIFT_DATA_AT(0x94f6b9UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xb24010UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[28]), &t, 4); }
  x[1] = (uint32_t)(0x8cULL);
  x[2] = (uint32_t)(0x74ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x3ULL);
  x[4] = x[19];
  x[5] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[1] = (uint32_t)(0xdcULL);
  x[2] = (uint32_t)(0xacULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x3ULL);
  x[4] = x[21];
  x[5] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  x[1] = (uint32_t)(0ULL);
  x[2] = x[23];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (8))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (4))), &t, 4); }
  x[1] = (uint32_t)(0x8cULL);
  x[2] = (uint32_t)(0xd0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x3ULL);
  x[4] = x[19];
  x[5] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  x[1] = (uint32_t)(0xdcULL);
  x[2] = (uint32_t)(0x108ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x3ULL);
  x[4] = x[21];
  x[5] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  x[1] = (uint32_t)(0ULL);
  x[2] = x[23];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (8))), &t, 4); }
  x[1] = (uint32_t)(0x8cULL);
  x[2] = (uint32_t)(0x12cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x3ULL);
  x[4] = x[19];
  x[5] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (24))), &t, 8); }
  x[1] = (uint32_t)(0xdcULL);
  x[2] = (uint32_t)(0x164ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x3ULL);
  x[4] = x[21];
  x[5] = x[22];
  x[26] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  x[1] = (uint32_t)(0ULL);
  x[2] = x[23];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[27] = (uint64_t)t; }
L_34bfb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_34c1dc;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (8))), &t, 8); }
  x[28] = 0ULL;
  v[8] = (u128)(uint64_t)(0x3f800000ULL);
  v[9] = (u128)(uint64_t)(0ULL);
  v[10] = (u128)(uint64_t)(0x41200000ULL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xb24010UL);
  goto L_34c008;
L_34bfe0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (x[28] << 3))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (x[28] << 2))), &t, 4); }
  v[0] = (u128)(uint64_t)(0ULL);
L_34bff4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[28] << 3))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7548UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetAlphaEf
L_34bffc:;
  x[28] = x[28] + (1);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34c180;
L_34c008:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_34bfe0;
  x[9] = x[8] + (x[28] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_34bffc;
  { int32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xadc168UL) + (x[28] << 2))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x64ULL);
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2020))), 4); x[20] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[23] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[20]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[20]) : 0);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540fc8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Get_HpColorIdii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (x[28] << 3))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[25] = (uint64_t)t; }
  if (x[25] != 0) goto L_34c0a4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[8]), &t, 8); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xb24010UL);
L_34c0a4:;
  x[0] = x[25];
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x321c3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase16GetCharacterNameEi
  x[2] = x[0];
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  x[23] = x[28] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[19] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = x[19];
  x[3] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7630UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetFrameEi
  x[8] = x[28] << 2;
  { int32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xb24060UL) + (x[8] << 0))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = sp + (20);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 0))), 4); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xd70aULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x3c230000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[10]);
  x[10] = (uint32_t)(0xd70aULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xbc230000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = lift_fbits((fz) ? lift_f32(v[9]) : lift_f32(v[8]));
  v[0] = lift_fbits((fz) ? lift_f32(v[1]) : lift_f32(v[0]));
  v[1] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[10])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { double a = lift_f32(v[1]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = v[8];
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (x[8] << 0))), &t, 4); }
  if ((!fz && fn == fv)) goto L_34c170;
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = (u128)(uint64_t)(0ULL);
  if (fn) goto L_34c170;
  v[0] = v[1];
L_34c170:;
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (x[28] << 2))), &t, 4); }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xb24030UL);
  goto L_34bff4;
L_34c180:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb24000UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xb24000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b354UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow6UpdateEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b3d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow4DrawEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_34c1dc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_34c1dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_34c1d8;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34adecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindowD2Ev
  x[0] = x[19];
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
L_34c1d8:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (8))), &t, 8); }
L_34c1dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34c238;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); v[10] = (u128)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_34c214:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (22))), &t, 1); }
  goto L_34baf8;
L_34c220:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (21))), &t, 1); }
  goto L_34baf8;
L_34c22c:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (23))), &t, 1); }
  goto L_34baf8;
L_34c238:;
  abort();
  x[20] = x[0];
  x[0] = x[19];
  goto L_34c250;
L_34c250:;
  lift_delete((void *)x[0]);
  x[0] = x[20];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_34baa0(0x34baa0UL, (void *)&asm_34baa0);
