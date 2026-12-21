#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16Control_CalamityPv @ 0x58bd28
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

static lift_x01 asm_58bd28(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (48))), &t, 8); }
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (420))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_58bd9c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2296))), 4); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58bd90;
  x[1] = x[21] + (1728);
  x[2] = x[24] << 3;
  x[0] = sp + (8);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_58bd90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (6536))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (6540))), 4); x[9] = (uint64_t)t; }
  goto L_58bdc0;
L_58bd9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2300))), 4); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58bdb8;
  x[1] = x[21] + (1760);
  x[2] = x[24] << 3;
  x[0] = sp + (8);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_58bdb8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (6536))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (6544))), 4); x[9] = (uint64_t)t; }
L_58bdc0:;
  x[21] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58be74;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (37))), &t, 1); }
  if (!fz) goto L_58be74;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2195))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (410))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (2577))), &t, 1); }
  if ((fn != fv)) goto L_58be74;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[24]);
  if (!fz) goto L_58be28;
  x[9] = 0ULL;
  goto L_58be58;
L_58be28:;
  x[9] = x[8] & 0xfffffffeULL;
  x[10] = sp + (8);
  x[10] = x[10] + (8);
  x[11] = x[9];
L_58be38:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (-8))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (-8))) + 8), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (16);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[12] + (2154))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[13] + (2154))), &t, 2); }
  if (!fz) goto L_58be38;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58be74;
L_58be58:;
  x[10] = sp + (8);
  x[10] = x[10] + (x[9] << 3);
  x[8] = x[8] - x[9];
L_58be64:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  x[10] = x[10] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (2154))), &t, 2); }
  if (!fz) goto L_58be64;
L_58be74:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3620UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_58bf1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5180UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_58bf1c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58bf20;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_58bf20;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[19] + (10))), &t, 2); }
  x[1] = (uint32_t)(0x1eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2096))), 1); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0x5aULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (950));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5660UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[20] = (uint64_t)t; }
  x[2] = (uint32_t)(0x121ULL);
  x[3] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (84))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (120))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (156))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5169fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_AutoCameraPviii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_58bf20;
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[8] + (56))), &t, 4); }
  goto L_58bf20;
L_58bf1c:;
  x[26] = (uint32_t)(0ULL);
L_58bf20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (39))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2d58UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58bfbc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58bf60;
  if ((uint32_t)x[8] != 0) goto L_58bfec;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_58c084;
  x[0] = (uint32_t)(0x2dULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f41ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[21]), &t, 4); }
  goto L_58bfe0;
L_58bf60:;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x44ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58bfec;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (39))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58bff4;
L_58bf78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_58bff4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a4aULL);
  x[12] = (uint32_t)(0x640000ULL);
  x[13] = (uint32_t)(0x4b0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6544))), 4); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6728))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (6736))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (30))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_58bffc;
  goto L_58c02c;
L_58bfbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58bfec;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x56ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if ((fn != fv)) goto L_58c354;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
L_58bfe0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (39))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (39))), &t, 1); }
L_58bfec:;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_58bf78;
L_58bff4:;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58c02c;
L_58bffc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_58c02c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_58c02c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58c02c;
  x[9] = (uint32_t)(0x20ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (56))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (33))), &t, 1); }
L_58c02c:;
  x[27] = x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27] + (32)), 1); x[8] = (uint64_t)t; }
  x[27] = x[27] + (32);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x57ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58c088;
  if ((uint32_t)x[8] != 0) goto L_58c088;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[27]), &t, 1); }
  if ((fn != fv)) goto L_58c088;
  x[8] = (uint32_t)((uint32_t)x[24]);
  x[9] = sp + (8);
  x[10] = (uint32_t)(0x4ULL);
  goto L_58c06c;
L_58c060:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[9] = x[9] + (8);
  if (fz) goto L_58c088;
L_58c06c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58c060;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (4))), &t, 2); }
  goto L_58c060;
L_58c084:;
  x[27] = x[19] + (32);
L_58c088:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (35))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_58c11c;
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x916fe2UL) + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58c11c;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = ((!fz && fn == fv)) ? (uint64_t)(uint64_t)&LIFT_DATA_AT(0x9170d6UL) : (uint64_t)((uint64_t)&LIFT_DATA_AT(0x9170e6UL));
  x[1] = (uint32_t)(0ULL);
  x[21] = ((!fz && fn == fv)) ? (uint64_t)(uint64_t)&LIFT_DATA_AT(0x916fb2UL) : (uint64_t)((uint64_t)&LIFT_DATA_AT(0x916fcaUL));
  x[10] = (uint64_t)&LIFT_DATA_AT(0x9170e6UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x9170d6UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x916fcaUL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0x916fb2UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[0] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = x[21];
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (34))), &t, 1); }
L_58c11c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xaULL);
  x[10] = x[8] * x[9];
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x916ff0UL) + (x[10] << 0))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x916ff0UL);
  if ((fn != fv)) goto L_58c180;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f98UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0xaULL);
  x[8] = x[9] + x[8] * x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (-64));
  x[10] = (uint32_t)(0ULL | 0x40ULL);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8] * (uint32_t)x[9]);
  x[2] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 8));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 1); }
L_58c180:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58c1fc;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58c1fc;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[24]);
  if (fc) goto L_58c1a8;
  x[9] = 0ULL;
  goto L_58c1dc;
L_58c1a8:;
  x[9] = x[8] & 0xfffffffeULL;
  x[10] = sp + (8);
  x[10] = x[10] + (8);
  x[11] = (uint32_t)(0x50ULL);
  x[12] = x[9];
L_58c1bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (-8))) + 0), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (-8))) + 8), 8); x[14] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[10] = x[10] + (16);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (2154))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (2154))), &t, 2); }
  if (!fz) goto L_58c1bc;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58c1fc;
L_58c1dc:;
  x[10] = sp + (8);
  x[8] = x[8] - x[9];
  x[9] = x[10] + (x[9] << 3);
  x[10] = (uint32_t)(0x50ULL);
L_58c1ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (2154))), &t, 2); }
  if (!fz) goto L_58c1ec;
L_58c1fc:;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x4fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58c224;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (43))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_58c224;
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (43))), &t, 1); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x9170f6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
L_58c224:;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0xfaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58c2bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_58c2bc;
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (36))), &t, 1); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x917106UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  if ((fn != fv)) goto L_58c2bc;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[24]);
  if (!fz) goto L_58c270;
  x[9] = 0ULL;
  goto L_58c2a0;
L_58c270:;
  x[9] = x[8] & 0xfffffffeULL;
  x[10] = sp + (8);
  x[10] = x[10] + (8);
  x[11] = x[9];
L_58c280:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (-8))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (-8))) + 8), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (16);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[12] + (2154))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[13] + (2154))), &t, 2); }
  if (!fz) goto L_58c280;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58c2bc;
L_58c2a0:;
  x[10] = sp + (8);
  x[10] = x[10] + (x[9] << 3);
  x[8] = x[8] - x[9];
L_58c2ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  x[10] = x[10] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (2154))), &t, 2); }
  if (!fz) goto L_58c2ac;
L_58c2bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58c324;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_58c324;
  x[8] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0x3cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (37))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[0] = 0ULL;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5250b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_SpFinishVoicePvP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3cULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_BgBlackOutP11CHAR_ACTIONbi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1688))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_58c320;
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (1688))), &t, 8); }
L_58c320:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (1688))), &t, 8); }
L_58c324:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58c3a0;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_58c354:;
  x[8] = (uint32_t)((uint32_t)x[26] << 7);
  x[9] = (uint32_t)(0xffffffffffffde44ULL);
  x[10] = (uint32_t)(0x8e39ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[26]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x38e30000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)(0x7fULL);
  x[2] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_58bf78;
  goto L_58bff4;
L_58c3a0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_58bd28(0x58bd28UL, (void *)&asm_58bd28);
