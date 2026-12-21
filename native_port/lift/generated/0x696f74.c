#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16Set_LightingBoltP11CHAR_ACTION @ 0x596f74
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

static lift_x01 asm_596f74(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-256);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  x[29] = sp + (240);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[11] = (uint32_t)(0x9ULL);
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2329))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2328))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  if ((uint32_t)x[10] == 0) goto L_597024;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2300))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5975d0;
  x[9] = 0ULL;
  x[19] = (uint32_t)(0ULL);
  x[10] = x[10] + (1760);
  x[11] = sp + (120);
  goto L_596ff8;
L_596fec:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_597014;
L_596ff8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_596fec;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[19] << 3))), &t, 8); }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  goto L_596fec;
L_597014:;
  if ((uint32_t)x[19] == 0) goto L_5975d0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] != 0) goto L_597038;
  goto L_5975d0;
L_597024:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5975d0;
L_597038:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac52c0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x80ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2195))), 1); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[22]);
  x[9] = (uint32_t)(0x1d8ULL);
  x[23] = x[0];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[0] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[20] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  x[8] = (uint32_t)(0x204ULL);
  x[9] = (uint32_t)(0xffffULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[23] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (74))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (80))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (226))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  x[8] = x[9] + (x[10] << 3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[0];
  x[11] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[9] + x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (64))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (96))), &t, 4); }
  if (!fc) goto L_5970e4;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
L_5970d0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + x[11];
  if ((fn != fv)) goto L_5970d0;
L_5970e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_597154;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 1); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[13]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if (fz) goto L_59711c;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 2);
  x[9] = x[9] + (4);
L_59711c:;
  x[8] = x[8] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x151ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] >> 8));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (64))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  goto L_597188;
L_597154:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x28ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10] * (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (64))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xaaabULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[8] = x[8] >> 33;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
L_597188:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (66))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[23] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (72))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (68))), &t, 2); }
  if ((fn != fv)) goto L_597590;
  x[9] = (uint32_t)((uint32_t)x[19]);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x12cULL);
  x[10] = 0ULL;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (72))), &t, 8); }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (52))), &t, 4); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (36))), &t, 4); }
  goto L_5971e0;
L_5971d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_597590;
L_5971e0:;
  x[8] = sp + (120);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 3))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] << 4);
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (56))), &t, 4); }
  goto L_597234;
L_597204:;
  x[8] = (uint32_t)(0x1ULL);
L_597208:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (464))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[12] << 2));
  x[9] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfffffffeULL) | (((uint32_t)x[8] << 1) & 0xfffffffeULL));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (465))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[14] + (467))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[14] + (472);
  if (fz) goto L_5971d0;
L_597234:;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[14]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (64))), 2); x[25] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (66))), 2); x[19] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[28] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x40004ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (20))), &t, 4); }
  x[9] = (uint32_t)(0x8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (24))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[25] << 4);
  x[10] = (uint32_t)((uint32_t)x[19] << 4);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (84))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_597204;
  x[23] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0x3ULL);
  x[22] = (uint32_t)(0x2aULL);
  x[26] = (uint32_t)(0x1b8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (60))), &t, 4); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (100))), &t, 4); }
L_5972b0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ffULL);
  x[9] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (20480));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5972d4;
  x[8] = (uint32_t)(0x28ULL);
  goto L_5972e4;
L_5972d4:;
  x[8] = (uint32_t)((uint32_t)x[8] >> 11);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x28ULL);
  x[8] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
L_5972e4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[20] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[8] * (uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_597324;
  x[8] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_597324;
  x[10] = (uint32_t)(0x10ULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[25] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (100))), &t, 4); }
L_597324:;
  x[8] = x[20] + x[22];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (-34))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = x[26] + (-439);
  x[9] = (uint32_t)(((uint32_t)x[8] >> 27) & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 4), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 52));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_59735c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  goto L_59736c;
L_59735c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
L_59736c:;
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[26] + (-439));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[9]));
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_597440;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[11] = (uint32_t)(0xaaabULL);
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3fULL);
  x[9] = (uint32_t)((uint32_t)x[21] & 0xffULL);
  x[10] = (uint32_t)(0x14ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[10] = x[10] >> 33;
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[28] = (uint64_t)t; }
  x[21] = x[20] + x[22];
  x[8] = (uint32_t)((uint32_t)x[8] + (640));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (x[26] << 0))), &t, 1); }
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (-32))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[8] >> 38;
  x[25] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[10] * (uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (1996))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[9] >> 27) & 0xfULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[19] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[27] = (uint32_t)((uint32_t)x[8] >> 1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0x40ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x3fULL) | (((uint32_t)x[0] >> 0) & 0x3fULL));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[19] >> 4)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[8] >> 7);
  if ((fz || fn != fv)) goto L_597410;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (1996))), 1); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[8] >> 1));
L_597410:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (-30))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (258))), 2); x[27] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[9] = (uint32_t)(0x40ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x3fULL) | (((uint32_t)x[0] >> 0) & 0x3fULL));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((uint32_t)x[9] >> 5) & 0x1ffffffULL);
  if ((fn == fv)) goto L_5974d4;
  x[28] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  goto L_5974d8;
L_597440:;
  x[9] = (uint32_t)(0xaaabULL);
  x[8] = (uint32_t)((uint32_t)x[21] & 0xffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 33;
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (x[26] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ffULL);
  x[9] = (uint32_t)(0x1eULL);
  x[10] = (uint32_t)(0xffffffffffffb9b0ULL);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1eULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 11);
  if ((fn != fv)) goto L_597490;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
L_597490:;
  x[19] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffffffffc010ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[0] & 0x7ffULL) << 4);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 10);
  x[10] = (uint32_t)((uint32_t)x[9] + (-20));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5974cc;
  x[9] = (uint32_t)((uint32_t)x[9] + (20));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
L_5974cc:;
  x[28] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[28]);
  goto L_5974d8;
L_5974d4:;
  x[28] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
L_5974d8:;
  x[21] = x[20] + x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25] << 4);
  x[9] = (uint32_t)((uint32_t)x[19] << 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (-14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[21] + (-12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (420))), 1); x[27] = (uint64_t)t; }
  x[0] = (uint32_t)(0x14ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(-(uint32_t)x[0]) : (uint64_t)(uint32_t)x[0]);
  x[0] = (uint32_t)(0x14ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-8))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)(0xaULL);
  x[10] = (uint32_t)(0x40004ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[24] >> 1);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (-4))), &t, 4); }
  x[10] = (uint32_t)(0x8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[21]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (-10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[11] = (uint64_t)t; }
  x[10] = x[26] + (-438);
  x[26] = x[26] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x12ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_597570;
  x[24] = (uint32_t)((uint32_t)x[24] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (18);
  if ((fn != fv)) goto L_5972b0;
L_597570:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 0), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 4), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[26] + (-439));
  goto L_597208;
L_597590:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2195))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[2] = sp + (116);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[3] = sp + (112);
  x[4] = sp + (116);
  x[1] = (uint32_t)(0ULL);
  x[9] = x[8] + x[9] * x[10];
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2320))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5137f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Get_AnimeControlDataPviPhS0_S0_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[23] + (40))), &t, 8); }
L_5975d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_597600;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (256);
  return lift_x01{x[0], x[1]};
L_597600:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_596f74(0x596f74UL, (void *)&asm_596f74);
