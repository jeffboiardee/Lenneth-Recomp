#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18Draw_CurePlumesSubP15CURE_PLUMES_SUB @ 0x58fe20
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

static lift_x01 asm_58fe20(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[26] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_58fe64;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (34))), &t, 2); }
  goto L_5901dc;
L_58fe64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (36))), 1); x[0] = (uint64_t)t; }
  x[1] = sp + (40);
  x[2] = sp + (36);
  x[3] = sp + (32);
  x[4] = sp + (28);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (32))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (798))), 2); x[22] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (32))), &t, 2); }
  if (fz) goto L_59020c;
L_58feb4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5901c4;
  x[8] = x[23] + (x[22] << 3);
  x[21] = (uint32_t)(0ULL);
  x[28] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0ULL);
  x[8] = x[8] + (128);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  x[9] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp) + 8), &t, 8); }
  goto L_58fefc;
L_58fee8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  x[20] = x[20] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5901bc;
L_58fefc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 2); }
  if (!fz) goto L_58ff54;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x917594UL) + (x[8] << 1))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (40))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (34))), &t, 1); }
  if (!fz) goto L_58ff54;
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (33))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
L_58ff54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_590068;
  x[8] = 0x58fee8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x917590UL) + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (x[10] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x917590UL);
  switch (x[8]) { case 0x58fee8ULL: goto L_58fee8; case 0x58ff7cULL: goto L_58ff7c; case 0x58ffacULL: goto L_58ffac; case 0x58fffcULL: goto L_58fffc; default: abort(); }  // jump table
L_58ff7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (35))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (37))), 1); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[21] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[12]) : 0);
  x[22] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[12]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[12]) : 0);
  goto L_59005c;
L_58ffac:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 2); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (46))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (6));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (42))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (44))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[10] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (37))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (35))), 1); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 1); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[11]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (46))), &t, 2); }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  goto L_590070;
L_58fffc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (35))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (37))), 1); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (46))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  x[15] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[16] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (42))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[9]);
  x[15] = (uint32_t)((uint32_t)x[15] << 3);
  x[16] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[10]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[10] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[10]) : 0);
  x[22] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] + (40));
  x[21] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[16]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (46))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[9]);
L_59005c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  goto L_590070;
L_590068:;
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  if ((uint32_t)x[8] == 0) goto L_58fee8;
L_590070:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (46))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[8] >> 27) & 0xfULL);
  x[12] = (uint32_t)((uint32_t)x[9] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[11] = (uint32_t)(((uint32_t)x[10] >> 27) & 0xfULL);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 52));
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (1800))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (3848))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 52));
  x[3] = sp + (52);
  x[4] = sp + (48);
  x[0] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] >> 12));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[23] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[1] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] >> 12));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[23] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[23]));
  x[2] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 12));
  x[5] = sp + (44);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[0] = x[20];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_58fee8;
  x[19] = (uint32_t)((uint32_t)x[21]);
  x[21] = (uint32_t)((uint32_t)x[21] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[22] & 0xffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[10] = (uint64_t)t; }
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[22]);
  x[22] = x[8] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0xfffULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x28ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[8] = ((fn == fv)) ? (uint64_t)(-x[8]) : (uint64_t)x[8];
  x[25] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xff0000ULL) | (((uint32_t)x[10] << 16) & 0xff0000ULL));
  x[23] = x[9] + x[8];
L_590174:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (52))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (48))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x80ULL);
  x[0] = x[23];
  x[5] = x[22];
  x[7] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  x[22] = x[22] + (14);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_590174;
  x[21] = (uint32_t)((uint32_t)x[19]);
  x[22] = (uint32_t)((uint32_t)x[24]);
  goto L_58fee8;
L_5901bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  if ((uint32_t)x[27] != 0) goto L_5901dc;
L_5901c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[0] = x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5901dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5902a4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_59020c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2016))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_58feb4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac47f8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58feb4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2020))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x851fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[11] = (uint32_t)((uint32_t)x[11] << 4);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 37);
  x[1] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (2016))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x515fb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_UpDownDmeP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x503ed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Particle1P11CHAR_ACTION
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0xaULL);
  x[3] = (uint32_t)(0x14ULL);
  x[0] = x[21];
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50219cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_RecoverZanzoP11CHAR_ACTIONiiii
  goto L_58feb4;
L_5902a4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_58fe20(0x58fe20UL, (void *)&asm_58fe20);
