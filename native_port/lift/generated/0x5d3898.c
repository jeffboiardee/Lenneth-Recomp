#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x4d3898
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

static lift_x01 asm_4d3898(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp + (-48)), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (153))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((uint32_t)x[8] != 0) goto L_4d38c8;
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (136))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (132))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (112))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (153))), &t, 1); }
L_4d38c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4d38ec;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_4d38ec:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32259cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase14getWMTopicModeEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1868UL)), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4d390c;
  x[8] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[9]), &t, 2); }
  goto L_4d3910;
L_4d390c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint64_t)t; }
L_4d3910:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (154))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (158))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (156))), &t, 2); }
  if ((uint32_t)x[9] != 0) goto L_4d3960;
  if ((uint32_t)x[10] != 0) goto L_4d3960;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1130UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4d395c;
  if ((((uint32_t)x[8] >> 12) & 1) != 0) goto L_4d39d8;
  if ((((uint32_t)x[8] >> 14) & 1) != 0) goto L_4d39ec;
  if ((((uint32_t)x[8] >> 15) & 1) == 0) goto L_4d3b5c;
  x[8] = (uint32_t)(0xc00ULL);
  goto L_4d3b78;
L_4d395c:;
  x[10] = (uint32_t)(0ULL);
L_4d3960:;
  if ((((uint32_t)x[8] >> 15) & 1) != 0) goto L_4d3988;
  if ((((uint32_t)x[8] >> 13) & 1) != 0) goto L_4d39b0;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_4d3a00;
  if ((uint32_t)x[10] == 0) goto L_4d3a14;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0x2ULL);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[10] + (-2));
  goto L_4d3a18;
L_4d3988:;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x4ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)(0xffffffffffffffe0ULL);
  x[12] = (uint32_t)(0xfffffffffffffff0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[13] = (uint32_t)(0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (156))), &t, 1); }
  goto L_4d3a18;
L_4d39b0:;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = (uint32_t)(0x20ULL);
  x[13] = (uint32_t)(0x10ULL);
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  x[12] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[14] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10] + 1));
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (156))), &t, 1); }
  goto L_4d3a18;
L_4d39d8:;
  if ((((uint32_t)x[8] >> 15) & 1) != 0) goto L_4d39f8;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x2000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x200ULL);
  x[9] = (uint32_t)(0x1000ULL);
  goto L_4d3b74;
L_4d39ec:;
  if ((((uint32_t)x[8] >> 15) & 1) == 0) goto L_4d3b68;
  x[8] = (uint32_t)(0xa00ULL);
  goto L_4d3b78;
L_4d39f8:;
  x[8] = (uint32_t)(0xe00ULL);
  goto L_4d3b78;
L_4d3a00:;
  x[11] = (uint32_t)(0xfffffffffffffffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[10] + (2));
  goto L_4d3a18;
L_4d3a14:;
  x[11] = (uint32_t)(0ULL);
L_4d3a18:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (124))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (132))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (136))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (124))), &t, 2); }
  if ((((uint32_t)x[8] >> 12) & 1) != 0) goto L_4d3a54;
  if ((((uint32_t)x[8] >> 14) & 1) != 0) goto L_4d3a70;
  x[11] = (uint32_t)(0ULL);
  if ((((uint32_t)x[12] >> 31) & 1) != 0) goto L_4d3a88;
  if ((uint32_t)x[12] == 0) goto L_4d3a98;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0x2ULL);
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[12] = (uint32_t)((uint32_t)x[12] + (-2));
  goto L_4d3a98;
L_4d3a54:;
  x[11] = (uint32_t)((uint32_t)x[12] + (1));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[13] = (uint32_t)(0x8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12] + 1));
  x[11] = (uint32_t)(0xffULL);
  goto L_4d3a98;
L_4d3a70:;
  x[11] = (uint32_t)((uint32_t)x[12] + (-1));
  x[12] = (uint32_t)(0xfffffffffffffff8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[11] = (uint32_t)(0x1ULL);
  goto L_4d3a98;
L_4d3a88:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0xfffffffffffffffeULL);
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[12] = (uint32_t)((uint32_t)x[12] + (2));
L_4d3a98:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (132))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (157))), &t, 1); }
  x[11] = (uint32_t)(0x600ULL);
  x[12] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x600ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] & ~(uint64_t)(uint32_t)((uint32_t)x[12] >> 15));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (120))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05c0UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4d3af4;
  x[8] = (uint32_t)((uint32_t)x[9] + (2));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)(0x30ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)(0x1ULL);
  goto L_4d3b0c;
L_4d3af4:;
  x[8] = (uint32_t)((uint32_t)x[9] + (-3));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 15));
  x[8] = (uint32_t)(((!fz && fn == fv)) ? ~0ULL : 0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (156))), &t, 2); }
L_4d3b0c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (158))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[10] + (3072));
  x[20] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0] * (uint32_t)x[21]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (88))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (112))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0] * (uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (92))), &t, 4); }
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 1); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_4d3bb8;
L_4d3b50:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (122))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  goto L_4d3bc4;
L_4d3b5c:;
  if ((((uint32_t)x[8] >> 13) & 1) == 0) goto L_4d3bb0;
  x[8] = (uint32_t)(0x400ULL);
  goto L_4d3b78;
L_4d3b68:;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x2000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x600ULL);
  x[9] = (uint32_t)(0x800ULL);
L_4d3b74:;
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
L_4d3b78:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (124))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (3072));
  x[20] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[0] << 6));
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (88))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[0] << 6));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (92))), &t, 4); }
L_4d3bb0:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 1); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_4d3b50;
L_4d3bb8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (122))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4d3c20;
L_4d3bc0:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
L_4d3bc4:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (122))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4d3be8;
L_4d3bd4:;
  x[9] = (uint32_t)(0xffffffffffffffc1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4d3bec;
  x[8] = (uint32_t)(0xffc0ULL);
  goto L_4d3bec;
L_4d3be8:;
  x[8] = (uint32_t)(0x40ULL);
L_4d3bec:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (132))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (122))), &t, 2); }
  if ((uint32_t)x[9] != 0) goto L_4d3c08;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4d3c08;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4d3c50;
L_4d3c08:;
  x[8] = (uint32_t)(0ULL);
L_4d3c0c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (155))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_4d3c20:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4d3c38;
  if ((uint32_t)x[8] == 0) goto L_4d3bd4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  goto L_4d3bc0;
L_4d3c38:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0xfffffffffffffffeULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (122))), &t, 2); }
  goto L_4d3bd4;
L_4d3c50:;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_4d3c0c;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4d3898(0x4d3898UL, (void *)&asm_4d3898);
