#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z20WingValkyrie_ControlPv @ 0x50f7c0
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

static lift_x01 asm_50f7c0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-304);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  x[29] = sp + (288);
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x912eceUL)), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x912ed8UL)), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524d8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = 0xee000000000ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (128))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (138))), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (120))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (46))), 1); x[20] = (uint64_t)t; }
  x[1] = sp + (116);
  x[2] = sp + (112);
  x[3] = sp + (108);
  x[4] = sp + (104);
  x[0] = (uint32_t)((uint32_t)x[20]);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1240))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[28] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] & 0xfeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50f8d8;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52514UL)), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52514UL)), &t, 4); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_50f8d8;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52518UL)), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfffffffffffffffaULL);
  x[11] = (uint32_t)(0ULL | 0x60ULL);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9] * (uint32_t)x[10]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (134))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x4ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)((uint32_t)x[9] + (14));
  x[9] = (uint32_t)(0x1cULL);
  x[1] = sp + (128);
  x[6] = (uint32_t)(0x3cULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x912ec6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1304))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1240))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (1300))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (1304))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 1); x[9] = (uint64_t)t; }
L_50f8d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[27] = (uint64_t)t; }
  x[21] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fc && !fz)) goto L_510314;
  x[11] = 0x50f920ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x912deeUL) + (x[9] << 1))), 2); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  switch (x[11]) { case 0x50f920ULL: goto L_50f920; case 0x50f938ULL: goto L_50f938; case 0x50f9bcULL: goto L_50f9bc; case 0x50f9d8ULL: goto L_50f9d8; case 0x50fa1cULL: goto L_50fa1c; case 0x50fa6cULL: goto L_50fa6c; case 0x50fcbcULL: goto L_50fcbc; case 0x50fd10ULL: goto L_50fd10; case 0x510314ULL: goto L_510314; default: abort(); }  // jump table
L_50f920:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5251cUL)), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52520UL)), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[24] + (1316))), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_510930;
L_50f938:;
  x[12] = (uint32_t)(0x4000400ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (1336))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[27]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[27] + (20))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[27] + (14))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (47))), 1); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (1332))), 4); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[14] = (uint32_t)((uint32_t)x[13] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[12] = x[9] + (x[12] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[13] >> 2)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0x7eULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1728))), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[13]);
  x[13] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[10]) : 0);
  x[13] = (uint32_t)((uint32_t)x[13] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (2154))), &t, 2); }
  if ((fn == fv)) goto L_50fe00;
  x[12] = (uint32_t)(0x3c0ULL);
  x[13] = (uint32_t)(0x5556ULL);
  x[12] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x55550000ULL);
  x[12] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[10]) : 0);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[13] = x[12] >> 63;
  x[12] = x[12] >> 32;
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[13] = (uint32_t)(0xf0ULL);
  x[12] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  goto L_50fe04;
L_50f9bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6698))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x29fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_510930;
  x[9] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (40))), &t, 1); }
  goto L_510930;
L_50f9d8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (1328))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50f9f8;
  x[10] = x[9] + x[10];
  x[11] = (uint32_t)(0x1b48ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_510930;
L_50f9f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (47))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x9ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (40))), &t, 1); }
  x[1] = (uint32_t)(0xaULL);
  x[8] = x[9] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52677cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Set_BackStepParameterP11CHAR_ACTIONii
  goto L_510930;
L_50fa1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x1b28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc524f0UL)), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (x[11] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[9] = (uint64_t)t; }
  x[9] = x[10] + x[9];
  x[10] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (x[10] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1240))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549814UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Free_DyanamicDataCashi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b32ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_510930;
L_50fa6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)(0x18ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (100))), &t, 1); }
  x[2] = x[8] + (41);
  x[10] = x[9] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[20] * (uint64_t)(uint32_t)(uint32_t)x[19]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2320))), 4); x[10] = (uint64_t)(int64_t)t; }
  x[3] = x[8] + (42);
  x[4] = sp + (100);
  x[1] = (uint32_t)(0ULL);
  x[9] = x[9] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1552))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5137f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Get_AnimeControlDataPviPhS0_S0_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1240))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[24] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[27] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[10] = x[9] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[20] * (uint64_t)(uint32_t)(uint32_t)x[19]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2320))), 4); x[10] = (uint64_t)(int64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[24] + (5));
  x[22] = (uint32_t)((uint32_t)x[27] + (44));
  x[9] = x[9] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1552))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (43))), &t, 1); }
  x[10] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (40))), &t, 1); }
  x[4] = (uint32_t)(0xdcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (45))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0x5ULL);
  x[7] = (uint32_t)(0x1eULL);
  x[0] = 0ULL;
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x912ebeUL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x912ebeUL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x912ee8UL)); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x912ebeUL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x912ee8UL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0x913004UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x517358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48)); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_AnimeSplineTexP11CHAR_ACTIONiiiiiPK19tagAnimeSplineParamiiPK9POSRECT3DPKN8xpLibgte7SVECTORESA_iii
  x[8] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 4); }
  x[8] = x[25] + (60);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[4] = (uint32_t)(0xdcULL);
  x[7] = (uint32_t)(0x1eULL);
  x[8] = (uint32_t)(0x5ULL);
  x[0] = 0ULL;
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (84))), &t, 4); }
  x[6] = (uint64_t)&LIFT_DATA_AT(0x913004UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x517358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48)); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_AnimeSplineTexP11CHAR_ACTIONiiiiiPK19tagAnimeSplineParamiiPK9POSRECT3DPKN8xpLibgte7SVECTORESA_iii
  x[22] = (uint32_t)((uint32_t)x[24] + (3));
  x[23] = (uint32_t)((uint32_t)x[27] + (40));
  x[8] = (uint32_t)(0x80ULL);
  x[25] = (uint32_t)(0x6ULL);
  x[4] = (uint32_t)(0x82ULL);
  x[5] = (uint32_t)(0x32ULL);
  x[7] = (uint32_t)(0x28ULL);
  x[0] = 0ULL;
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[6] = (uint64_t)&LIFT_DATA_AT(0x913026UL);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x912f60UL)); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 4); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0x913026UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0x912f60UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x517358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48)); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_AnimeSplineTexP11CHAR_ACTIONiiiiiPK19tagAnimeSplineParamiiPK9POSRECT3DPKN8xpLibgte7SVECTORESA_iii
  x[8] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 4); }
  x[8] = x[27] + (72);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint32_t)((uint32_t)x[22]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  x[4] = (uint32_t)(0x82ULL);
  x[5] = (uint32_t)(0x32ULL);
  x[7] = (uint32_t)(0x28ULL);
  x[0] = 0ULL;
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[6] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x517358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48)); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_AnimeSplineTexP11CHAR_ACTIONiiiiiPK19tagAnimeSplineParamiiPK9POSRECT3DPKN8xpLibgte7SVECTORESA_iii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50fe38;
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[27] = (uint64_t)t; }
  x[8] = 0ULL;
  x[23] = (uint32_t)(0ULL);
  x[10] = x[10] + (1728);
  x[11] = (uint32_t)(0x1ULL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52528UL);
  goto L_50fc88;
L_50fc7c:;
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50fda4;
L_50fc88:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[24] + (x[8] << 1))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 3))), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50fc7c;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50fc7c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50fc7c;
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[8] << 1))), &t, 2); }
  goto L_50fc7c;
L_50fcbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (908))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (1332))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (1336))), 4); x[11] = (uint64_t)t; }
  x[21] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 1));
  x[12] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[11]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[2] + (1332))), &t, 4); }
  if (!fz) goto L_510314;
  x[9] = (uint32_t)(0x6ULL);
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (40))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[2] + (1332))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (1336))), &t, 4); }
  goto L_510314;
L_50fd10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (908))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (1332))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (1336))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  x[12] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[11]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[2] + (1332))), &t, 4); }
  if (!fz) goto L_50fe28;
  x[9] = (uint32_t)(0x7ULL);
  x[10] = (uint32_t)(0x18ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (40))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[2] + (1332))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (1336))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (47))), 1); x[8] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[19] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50f3e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_CharActiveStateP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1240))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (47))), 1); x[8] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2154))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-30));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (254))), &t, 2); }
  goto L_510314;
L_50fda4:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[29] + (-112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[29] + (-112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (-120))), &t, 8); }
  if ((uint32_t)x[23] == 0) goto L_50fe4c;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  x[22] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[23] << 1));
  x[27] = (uint32_t)((uint32_t)x[21]);
  x[21] = (uint32_t)((uint32_t)x[22] << 1);
  x[1] = (uint64_t)(((int64_t)((uint64_t)x[21] << 32)) >> 32) << 3;
  x[0] = (uint32_t)(0x1ULL);
  x[19] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fbc0UL)), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xb0f000UL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[20] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (-120))), &t, 8); }
  if ((fz || fn != fv)) goto L_50ffa8;
  x[9] = x[19] + (-1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_50ff2c;
  x[8] = (uint32_t)(0x1ULL);
  goto L_50ff78;
L_50fe00:;
  x[12] = (uint32_t)(0x1ULL);
L_50fe04:;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[27] + (18))), &t, 2); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50fe30;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50fe78;
  x[13] = 0ULL;
  x[14] = (uint32_t)(0ULL);
  goto L_50fec8;
L_50fe28:;
  x[21] = (uint32_t)(0ULL);
  goto L_510314;
L_50fe30:;
  x[14] = (uint32_t)(0ULL);
  goto L_50feec;
L_50fe38:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[29] + (-112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[29] + (-112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (-120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[27] = (uint64_t)t; }
L_50fe4c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x912ff0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52530UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_510308;
L_50fe78:;
  x[13] = x[12] & 0xfffffffffffffffeULL;
  x[14] = (uint32_t)(0ULL);
  x[15] = (uint32_t)(0ULL);
  x[16] = x[9] + (1736);
  x[17] = x[13];
L_50fe8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[16] + (-8))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[16] + (-8))) + 8), 8); x[1] = (uint64_t)t; }
  x[16] = x[16] + (16);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (-4));
  x[1] = (uint32_t)((uint32_t)x[1] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[15] + 1) : (uint64_t)(uint32_t)x[15]);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  if (!fz) goto L_50fe8c;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  if (fz) goto L_50feec;
L_50fec8:;
  x[15] = x[9] + (1728);
L_50fecc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[13] << 3))), 8); x[16] = (uint64_t)t; }
  x[13] = x[13] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (4))), 2); x[16] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50fecc;
L_50feec:;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[2] + (1332))), &t, 4); }
  if ((fn != fv)) goto L_50ff24;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[2] + (1332))), &t, 4); }
  if (!fz) goto L_50ff24;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (47))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (40))), &t, 1); }
  x[8] = x[9] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (2154))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x510964UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_OpenVoicev
L_50ff24:;
  x[21] = (uint32_t)(0x200ULL);
  goto L_510314;
L_50ff2c:;
  x[10] = x[9] & 0xfffffffffffffffeULL;
  x[13] = x[29] + (-120);
  x[11] = (uint32_t)(0ULL);
  x[8] = x[9] | 0x1ULL;
  x[12] = (uint32_t)((uint32_t)x[22] << 2);
  x[13] = x[13] + (16);
  x[14] = x[10];
L_50ff48:;
  x[15] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[15] = (uint32_t)(((uint32_t)x[23]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[23]) : 0);
  x[16] = (uint32_t)(((uint32_t)x[23]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[23]) : 0);
  x[15] = x[20] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[15] << 3);
  x[16] = x[20] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[16] << 3);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(((x[13] + (-8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(((x[13] + (-8))) + 8), &t, 8); }
  x[13] = x[13] + (16);
  if (!fz) goto L_50ff48;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50ffa8;
L_50ff78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[9] = (uint64_t)t; }
  x[10] = x[29] + (-120);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
L_50ff8c:;
  x[11] = (uint32_t)(((uint32_t)x[19]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[19]) : 0);
  x[11] = x[20] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (x[8] << 3))), &t, 8); }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[21]);
  if (!fz) goto L_50ff8c;
L_50ffa8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524d8UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (60))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[26] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x190ULL);
  x[10] = (uint32_t)(0xd2ULL);
  x[1] = (uint32_t)((uint32_t)x[26] + (-20));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x500000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fbceUL)), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((sp + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (80))) + 4), &t, 4); }
  x[2] = (uint32_t)((uint32_t)x[8] + (50));
  x[9] = x[29] + (-120);
  x[8] = (uint32_t)(0x1aULL);
  x[6] = sp + (120);
  x[7] = (uint32_t)(0x28ULL);
  x[0] = 0ULL;
  x[3] = (uint32_t)((uint32_t)x[27]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xb0fbc0UL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fbcaUL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((sp + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((sp + (68))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xb0fbc0UL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x913048UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e4558UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_FeatherPartycleP11CHAR_ACTIONiiiPK14tagTexPartyclePK9STAND_TEXPKN8xpLibgte7SVECTOREssPPS8_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[2] = (uint64_t)t; }
  x[8] = x[29] + (-120);
  x[1] = (uint32_t)((uint32_t)x[26] + (40));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[6] = sp + (120);
  x[7] = (uint32_t)(0x28ULL);
  x[8] = (uint32_t)(0x1aULL);
  x[0] = 0ULL;
  x[3] = (uint32_t)((uint32_t)x[27]);
  x[4] = x[22];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (76))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0x913048UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e4558UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_FeatherPartycleP11CHAR_ACTIONiiiPK14tagTexPartyclePK9STAND_TEXPKN8xpLibgte7SVECTOREssPPS8_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (14))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (124))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-14));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 4), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-30));
  x[10] = (uint32_t)((uint32_t)x[10] + (8));
  x[26] = (uint32_t)((uint32_t)x[8] + (30));
  x[8] = x[29] + (-120);
  x[11] = (uint32_t)((uint32_t)x[11] + (-16));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[6] = sp + (120);
  x[7] = (uint32_t)(0x32ULL);
  x[8] = (uint32_t)(0x1aULL);
  x[0] = 0ULL;
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[3] = (uint32_t)((uint32_t)x[27]);
  x[4] = x[22];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (124))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0x913048UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e4558UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_FeatherPartycleP11CHAR_ACTIONiiiPK14tagTexPartyclePK9STAND_TEXPKN8xpLibgte7SVECTOREssPPS8_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[1] = (uint64_t)t; }
  x[8] = x[29] + (-120);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[6] = sp + (120);
  x[7] = (uint32_t)(0x32ULL);
  x[8] = (uint32_t)(0x1aULL);
  x[0] = 0ULL;
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[3] = (uint32_t)((uint32_t)x[27]);
  x[4] = x[22];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0x913048UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e4558UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_FeatherPartycleP11CHAR_ACTIONiiiPK14tagTexPartyclePK9STAND_TEXPKN8xpLibgte7SVECTOREssPPS8_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (14))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (124))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-14));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 4), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-30));
  x[10] = (uint32_t)((uint32_t)x[10] + (8));
  x[26] = (uint32_t)((uint32_t)x[8] + (10));
  x[8] = x[29] + (-120);
  x[11] = (uint32_t)((uint32_t)x[11] + (-16));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[6] = sp + (120);
  x[7] = (uint32_t)(0x3cULL);
  x[8] = (uint32_t)(0x1aULL);
  x[0] = 0ULL;
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[3] = (uint32_t)((uint32_t)x[27]);
  x[4] = x[22];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (124))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0x913048UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e4558UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_FeatherPartycleP11CHAR_ACTIONiiiPK14tagTexPartyclePK9STAND_TEXPKN8xpLibgte7SVECTOREssPPS8_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[1] = (uint64_t)t; }
  x[8] = x[29] + (-120);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[6] = sp + (120);
  x[7] = (uint32_t)(0x3cULL);
  x[8] = (uint32_t)(0x1aULL);
  x[0] = 0ULL;
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[3] = (uint32_t)((uint32_t)x[27]);
  x[4] = x[22];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0x913048UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e4558UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_FeatherPartycleP11CHAR_ACTIONiiiPK14tagTexPartyclePK9STAND_TEXPKN8xpLibgte7SVECTOREssPPS8_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[27]);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x912ff0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_510254;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5101d8;
  x[8] = 0ULL;
  goto L_510224;
L_5101d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[11] = (uint64_t)t; }
  x[8] = x[19] & 0xfffffffeULL;
  x[10] = x[29] + (-120);
  x[9] = (uint32_t)(0ULL);
  x[10] = x[10] + (8);
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  x[12] = x[8];
L_5101f4:;
  x[13] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[9]);
  x[14] = (uint32_t)(((uint32_t)x[23]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[23]) : 0);
  x[13] = (uint32_t)(((uint32_t)x[23]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[23]) : 0);
  x[14] = x[20] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[14] << 3);
  x[13] = x[20] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[13] << 3);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(((x[10] + (-8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(((x[10] + (-8))) + 8), &t, 8); }
  x[10] = x[10] + (16);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  if (!fz) goto L_5101f4;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_510254;
L_510224:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[9] = (uint64_t)t; }
  x[10] = x[29] + (-120);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
L_510238:;
  x[11] = (uint32_t)(((uint32_t)x[19]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[19]) : 0);
  x[11] = x[20] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (x[8] << 3))), &t, 8); }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[21]);
  if (!fz) goto L_510238;
L_510254:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5102f0;
  x[23] = (uint32_t)(((uint32_t)x[23]) ? (uint64_t)((int32_t)(uint32_t)x[21] / (int32_t)(uint32_t)x[23]) : 0);
  x[22] = 0ULL;
  x[26] = (uint32_t)(0ULL);
  x[27] = x[29] + (-120);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xb0fbdcUL);
  x[21] = (uint64_t)&LIFT_DATA_AT(0x913064UL);
  goto L_510298;
L_510288:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[22] = x[22] + (1);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5102f0;
L_510298:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[22] << 1))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_510288;
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[19] + (4))), &t, 1); }
  x[8] = x[8] + (x[22] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[26] << 3))), 8); x[6] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0x8ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (252))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[4] = x[19];
  x[5] = x[21];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(sp), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e55d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z21Set_SplinePartycleFthP11CHAR_ACTIONiiiPK9tagSplinePK9STAND_TEXPKN8xpLibgte7SVECTOREis
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52530UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_510288;
L_5102f0:;
  x[0] = x[20];
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[27] = (uint64_t)t; }
L_510308:;
  x[21] = (uint32_t)(0ULL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_510314:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52390UL)), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_5103dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_510348;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_510358;
  x[10] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  goto L_5103a8;
L_510348:;
  x[12] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5103d4;
  goto L_5103dc;
L_510358:;
  x[10] = x[9] & 0xfffffffffffffffeULL;
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = x[11] + (1736);
  x[15] = x[10];
L_51036c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 0), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 8), 8); x[17] = (uint64_t)t; }
  x[14] = x[14] + (16);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (4))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 2); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (-4));
  x[17] = (uint32_t)((uint32_t)x[17] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  if (!fz) goto L_51036c;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  if (fz) goto L_5103cc;
L_5103a8:;
  x[11] = x[11] + (1728);
L_5103ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 3))), 8); x[13] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 2); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5103ac;
L_5103cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5103dc;
L_5103d4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (912))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x510dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_RevengeVoicev
L_5103dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1240))), 8); x[8] = (uint64_t)t; }
  x[3] = x[29] + (-120);
  x[4] = sp + (100);
  x[5] = sp + (96);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1240))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5251cUL)), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[22] = (uint64_t)t; }
  x[19] = x[10] + (352);
  if (fz) goto L_510498;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5104b8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (1316))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2eULL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)(0xaaabULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52520UL)), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (1316))), &t, 4); }
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = x[9] >> 63;
  x[9] = x[9] >> 32;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xc9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (1312))), &t, 4); }
  if ((fn != fv)) goto L_5104b8;
  x[9] = (uint32_t)(0xc8ULL);
  x[10] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52520UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5251cUL)), &t, 4); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[22] != 0) goto L_5104bc;
  goto L_510544;
L_510498:;
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52520UL)), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x87ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x87ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] + (-7));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (1312))), &t, 4); }
L_5104b8:;
  if ((uint32_t)x[22] == 0) goto L_510544;
L_5104bc:;
  x[23] = (uint32_t)(0x101ULL);
  x[20] = x[8] + (20);
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | 0x10000ULL);
  x[24] = (uint32_t)((uint32_t)x[21] | 0x80ULL);
  x[26] = (uint32_t)(0x1ULL);
  { int8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_510538;
L_5104d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52520UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5251cUL)), &t, 4); }
  x[7] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_5104ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-120))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[24]));
  x[0] = x[19];
  x[5] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  x[9] = x[20] + (24);
  x[10] = x[20] + (14);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[20] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[22] = (uint64_t)r; }
  x[22] = (uint32_t)x[22];
  if (fz) goto L_510544;
  { int8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_5104d8;
L_510538:;
  x[7] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  goto L_5104ec;
L_510544:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (200))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51065c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9129d8UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[27]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[27] + (14))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (201))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_51065c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[26] = (uint64_t)t; }
  x[23] = 0ULL;
  x[22] = 0ULL;
  x[25] = (uint32_t)(0x18ULL);
  x[27] = (uint32_t)(0xeULL);
  goto L_510598;
L_510588:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (201))), 1); x[8] = (uint64_t)t; }
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_510660;
L_510598:;
  x[8] = x[28] + x[23] * x[25];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_510588;
  x[20] = x[28] + x[23] * x[25];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-120);
  x[4] = sp + (100);
  x[5] = sp + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 1); x[24] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[26]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (2))), &t, 2); }
  if ((uint32_t)x[24] == 0) goto L_510588;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[9] = (uint64_t)t; }
  x[21] = x[22] + (20);
  x[10] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? ((uint32_t)x[8] / (uint32_t)x[9]) : 0);
  x[9] = (uint32_t)(0x101ULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[20] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { int8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_510630;
L_510614:;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[27] : (uint64_t)(x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  x[24] = (uint32_t)x[24];
  x[21] = x[21] + x[8];
  if (fz) goto L_510588;
  { int8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_510614;
L_510630:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-120))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x280ULL);
  x[0] = x[19];
  x[5] = x[21];
  x[7] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  goto L_510614;
L_51065c:;
  x[22] = 0ULL;
L_510660:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[28]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (45))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (45))), &t, 1); }
  if (!fz) goto L_510760;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (43))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (41))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (42))), 1); x[14] = (uint64_t)t; }
  x[11] = x[9] + (8);
  x[12] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = x[11] + (x[13] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (43))), &t, 1); }
  if ((fc && !fz)) goto L_510728;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (43))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (5))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  if ((fc && !fz)) goto L_5106f4;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_51071c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 4) & 1) != 0) goto L_5106fc;
  x[11] = (uint32_t)(0xaULL);
  x[12] = (uint32_t)(0x305ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52534UL)), &t, 4); }
  x[10] = x[9] + (32);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52538UL)), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (40))), &t, 2); }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_51071c;
L_5106f4:;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (5))), &t, 1); }
  goto L_51071c;
L_5106fc:;
  x[10] = (uint32_t)(0x4ULL);
  x[12] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[28] + (200))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (41))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (41))), &t, 1); }
  x[10] = x[11] + ((uint64_t)(uint8_t)(uint32_t)x[10] << 3);
L_51071c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (43))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (42))), &t, 1); }
L_510728:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[22] = x[9] + x[10];
  if (fz) goto L_510754;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[12] & 0xffULL);
L_510740:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + x[11];
  if (!fc) goto L_510740;
L_510754:;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (45))), &t, 1); }
L_510760:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (200))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_510930;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (9))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_510784;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (9))), &t, 1); }
  if (!fz) goto L_510788;
L_510784:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (8))), &t, 1); }
L_510788:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (33))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5107a0;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (33))), &t, 1); }
  if (!fz) goto L_5107a4;
L_5107a0:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (32))), &t, 1); }
L_5107a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (57))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5107bc;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (57))), &t, 1); }
  if (!fz) goto L_5107c0;
L_5107bc:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (56))), &t, 1); }
L_5107c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (81))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5107d8;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (81))), &t, 1); }
  if (!fz) goto L_5107dc;
L_5107d8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (80))), &t, 1); }
L_5107dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (105))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5107f4;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (105))), &t, 1); }
  if (!fz) goto L_5107f8;
L_5107f4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (104))), &t, 1); }
L_5107f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (129))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_510810;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (129))), &t, 1); }
  if (!fz) goto L_510814;
L_510810:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (128))), &t, 1); }
L_510814:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (153))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_51082c;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (153))), &t, 1); }
  if (!fz) goto L_510830;
L_51082c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (152))), &t, 1); }
L_510830:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (177))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_510848;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (177))), &t, 1); }
  if (!fz) goto L_51084c;
L_510848:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (176))), &t, 1); }
L_51084c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_510930;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_510930;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (47))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x34ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (798))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (201))), 1); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5108e8;
  x[11] = (uint32_t)(0x18ULL);
  x[9] = x[10] + (-1);
  x[10] = x[28] + x[10] * x[11];
  x[10] = x[10] + (-16);
  x[11] = (uint32_t)(0x1ULL);
  goto L_5108bc;
L_5108ac:;
  x[9] = x[9] + (-1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (-24);
  if ((fz || fn != fv)) goto L_5108e8;
L_5108bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-24))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5108ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (-20))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (-8))), 8); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (-23))), 2); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (1))), &t, 2); }
  goto L_5108ac;
L_5108e8:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (8))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (202))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[28] + (24))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (10))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (9))), &t, 1); }
L_510930:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_510960;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_510960:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_50f7c0(0x50f7c0UL, (void *)&asm_50f7c0);
