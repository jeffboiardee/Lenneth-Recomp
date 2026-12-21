#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16Draw_TextureCavePmP11SCREEN_INFOP8MAPTABLEi @ 0x54c9c0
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

static lift_x01 asm_54c9c0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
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
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((sp + (32))), &t, 8); }
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[3]);
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[1]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x140ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_54ca60;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1e1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54ca68;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x245ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54ca70;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x281ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54ca78;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2adULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54ca80;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x30bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54ca88;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x389ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54ca90;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x437ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54ca98;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x539ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54caa0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ccULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x140ULL);
  x[9] = (uint32_t)(0x180ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  goto L_54caa4;
L_54ca60:;
  x[8] = (uint32_t)(0xfe80ULL);
  goto L_54caa4;
L_54ca68:;
  x[8] = (uint32_t)(0xff00ULL);
  goto L_54caa4;
L_54ca70:;
  x[8] = (uint32_t)(0xff40ULL);
  goto L_54caa4;
L_54ca78:;
  x[8] = (uint32_t)(0xff80ULL);
  goto L_54caa4;
L_54ca80:;
  x[8] = (uint32_t)(0ULL);
  goto L_54caa4;
L_54ca88:;
  x[8] = (uint32_t)(0x40ULL);
  goto L_54caa4;
L_54ca90:;
  x[8] = (uint32_t)(0x80ULL);
  goto L_54caa4;
L_54ca98:;
  x[8] = (uint32_t)(0xc0ULL);
  goto L_54caa4;
L_54caa0:;
  x[8] = (uint32_t)(0x100ULL);
L_54caa4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[24] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (64))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (66))), &t, 2); }
  x[21] = (uint32_t)(0x1b2fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[0] = sp + (64);
  x[1] = sp + (56);
  x[2] = sp + (52);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (6880))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[21] << 0))), 1); x[9] = (uint64_t)t; }
  x[3] = sp + (48);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (58))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[8] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (20))), &t, 4); }
  x[11] = (uint32_t)(0xa2e9ULL);
  x[27] = x[20] + x[8];
  x[8] = (uint32_t)((uint32_t)x[9] + (-394));
  x[12] = (uint32_t)((uint32_t)x[9] + (-393));
  x[23] = (uint32_t)((uint32_t)x[9] + (-320));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[21] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (6856))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (6868))), 4); x[28] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (6854))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (-1024));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 39);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  x[26] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[25]);
  x[9] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] + (1535));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[25]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[25]) : 0);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_54cbec;
  x[10] = (uint32_t)(0ULL | 0xf0ULL);
  x[11] = (uint32_t)(0x8889ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x88880000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[28] * (uint32_t)x[23]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[11] >> 32;
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 9));
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 31));
  x[14] = x[20];
  x[8] = (uint32_t)(0ULL);
  x[9] = x[0] + (128);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint64_t)((int32_t)(uint32_t)x[21] >> 1));
  x[11] = (uint32_t)(0xffffffffffffffffULL);
L_54cbb0:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[26]);
  x[13] = (uint32_t)((uint32_t)x[12] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[12] >> 10));
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[9] + (4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[25]);
  x[12] = (uint32_t)(((uint32_t)x[25]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[25]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54cbb0;
L_54cbec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[9] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6832))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[21] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  x[9] = (uint32_t)(0x1000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
  if (fz) goto L_54cc30;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x21ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_54cc30;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (20))), &t, 4); }
L_54cc30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[25] + (-1));
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(sp), 4); x[8] = (uint64_t)t; }
  x[23] = x[0] + (128);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1b14ULL);
  x[10] = x[10] + x[14];
  x[14] = x[15] | 0x3ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 1); x[10] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2cULL);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xff00ULL) | (((uint32_t)x[15] << 8) & 0xff00ULL));
  x[12] = (uint64_t)&LIFT_DATA_AT(0x914ce0UL) + (x[21] << 3);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xff0000ULL) | (((uint32_t)x[10] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  x[13] = x[12] + (2);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[0]), &t, 8); }
  x[14] = x[12] + (3);
  x[15] = x[12] + (6);
  x[16] = x[12] + (1);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[17] = x[12] + (4);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[1] = (uint32_t)(0x270fULL);
  goto L_54ccc8;
L_54ccbc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
L_54ccc8:;
  x[3] = x[27] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  x[2] = (uint32_t)((uint32_t)x[8] << 16);
L_54ccd4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[3]), 2); x[10] = (uint64_t)t; }
  x[27] = x[3];
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_54ce98;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[3] = x[27] + (4);
  if ((((uint32_t)x[1] >> 31) & 1) != 0) goto L_54ce80;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54ccd4;
  { int8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[10] = (uint32_t)(int32_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[5] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[6] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[7] = (uint32_t)(((uint32_t)x[5]) ? (uint64_t)((int32_t)(uint32_t)x[7] / (int32_t)(uint32_t)x[5]) : 0);
  x[10] = (uint32_t)(((uint32_t)x[5]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[5]) : 0);
  x[7] = (uint32_t)((uint32_t)x[7] + (uint32_t)x[6]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[6]);
  x[5] = (uint32_t)((uint32_t)x[10] << 16);
  x[10] = (uint32_t)((uint32_t)x[7] << 16);
  x[6] = (uint32_t)((uint32_t)x[10] + (65536));
  goto L_54cd38;
L_54cd2c:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[4] = (uint64_t)r; }
  x[4] = (uint32_t)x[4];
  x[3] = x[3] + (6);
  if (fz) goto L_54ccd4;
L_54cd38:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)(0ULL);
  if (!fz) goto L_54cd74;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (6832))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_54cd74;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_54cd68;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_54cd70;
L_54cd68:;
  x[21] = (uint32_t)(0x1ULL);
  goto L_54cd74;
L_54cd70:;
  x[21] = (uint32_t)(0ULL);
L_54cd74:;
  x[10] = x[23] + (x[27] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[30] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x189ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_54cd2c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[27] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[25]) ? ((uint32_t)x[27] / (uint32_t)x[25]) : 0);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 2))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54cd2c;
  { int8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[8] = (uint32_t)(int32_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)(x[16]), 1); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[20] = (uint32_t)(int32_t)t; }
  x[30] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[30] / (int32_t)(uint32_t)x[11]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[11]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[20]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20]);
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[5]);
  x[20] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[5]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[6]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[6]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x1ff00ULL) | (((uint32_t)x[8] << 8) & 0x1ff00ULL));
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[11] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[27] + (-1));
  x[20] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[2]);
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffffff00ULL) | (((uint32_t)x[8] << 8) & 0xffffff00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (1384))), 8); x[8] = (uint64_t)t; }
  x[10] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[7] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  goto L_54cd2c;
L_54ce80:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_54ccd4;
  x[8] = (uint32_t)(0x6ULL);
  x[10] = x[27] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[3] = x[10] + (10);
  goto L_54ccd4;
L_54ce98:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_54ccbc;
  if ((uint32_t)x[10] != 0) goto L_54cef8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x270fULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[2]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[26]);
  x[10] = (uint32_t)((uint32_t)x[9] + (512));
  x[9] = (uint32_t)((uint32_t)x[9] + (1535));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  { uint32_t t = 0; memcpy(&t, (const void *)(sp), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[1]));
  x[1] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  goto L_54ccc8;
L_54cef8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_54cf2c;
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
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_54cf2c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_54c9c0(0x54c9c0UL, (void *)&asm_54c9c0);
