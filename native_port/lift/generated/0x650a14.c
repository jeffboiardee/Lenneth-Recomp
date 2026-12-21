#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17Draw_TextureGravePmP11SCREEN_INFOP8MAPTABLE @ 0x550a14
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

static lift_x01 asm_550a14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-272);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  x[29] = sp + (256);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[2];
  x[20] = x[1];
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[1]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x140ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_550aac;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1e1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550ab4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x245ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550abc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x281ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550ac4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2adULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550acc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x30bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550ad4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x389ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550adc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x437ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550ae4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x539ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550aec;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ccULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x140ULL);
  x[9] = (uint32_t)(0x180ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  goto L_550af0;
L_550aac:;
  x[8] = (uint32_t)(0xfe80ULL);
  goto L_550af0;
L_550ab4:;
  x[8] = (uint32_t)(0xff00ULL);
  goto L_550af0;
L_550abc:;
  x[8] = (uint32_t)(0xff40ULL);
  goto L_550af0;
L_550ac4:;
  x[8] = (uint32_t)(0xff80ULL);
  goto L_550af0;
L_550acc:;
  x[8] = (uint32_t)(0ULL);
  goto L_550af0;
L_550ad4:;
  x[8] = (uint32_t)(0x40ULL);
  goto L_550af0;
L_550adc:;
  x[8] = (uint32_t)(0x80ULL);
  goto L_550af0;
L_550ae4:;
  x[8] = (uint32_t)(0xc0ULL);
  goto L_550af0;
L_550aec:;
  x[8] = (uint32_t)(0x100ULL);
L_550af0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (26))), &t, 2); }
  x[24] = (uint32_t)(0x1b2fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[0] = sp + (24);
  x[1] = sp + (16);
  x[2] = sp + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (6880))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[24] << 0))), 1); x[9] = (uint64_t)t; }
  x[3] = sp + (8);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (18))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[25] = x[19] + x[9];
  x[16] = (uint32_t)((uint32_t)x[10] + (-394));
  x[17] = (uint32_t)((uint32_t)x[10] + (-393));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (6868))), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[10] + (-320));
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (6854))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[24] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (6856))), 4); x[11] = (uint64_t)t; }
  x[15] = (uint32_t)(0xa2e9ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-1024));
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[14]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  x[12] = x[11] >> 32;
  x[11] = x[11] >> 63;
  x[11] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[12] >> 7));
  x[12] = (uint32_t)((uint32_t)x[11] + (1024));
  x[24] = (uint32_t)((uint32_t)x[12] & 0xfffffffcULL);
  x[11] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[11] + (960));
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  x[11] = (uint32_t)((uint32_t)x[11] + (1983));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[15]));
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (32))) + 16), &t, 16); }
  if ((uint32_t)x[8] == 0) goto L_550ce4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[8]) : 0);
  x[17] = (uint32_t)((uint32_t)x[15] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_550be0;
  if ((uint32_t)x[17] != 0) goto L_550be4;
  goto L_550ce4;
L_550be0:;
  x[17] = (uint32_t)(0x40ULL);
L_550be4:;
  x[0] = (uint32_t)(0ULL | 0xf0ULL);
  x[1] = (uint32_t)(0x8889ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x88880000ULL);
  x[13] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[13] * (uint32_t)x[14]);
  x[14] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[1]);
  x[14] = x[14] >> 32;
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[15] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 9));
  x[13] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[13] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] - (uint64_t)((int32_t)(uint32_t)x[16] >> 1));
  x[14] = (uint32_t)((uint32_t)x[17]);
  if ((fc && !fz)) goto L_550c24;
  x[16] = 0ULL;
  goto L_550ca8;
L_550c24:;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902cd0UL)), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dde20UL)), 16); v[4] = (u128)t; }
  x[16] = x[14] & 0xfffffff8ULL;
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[0] = lift_vsplat(e, 4); }
  { uint64_t e = (uint32_t)((uint32_t)x[15]); v[1] = lift_vsplat(e, 4); }
  { uint64_t e = (uint32_t)((uint32_t)x[24]); v[2] = lift_vsplat(e, 4); }
  { uint64_t e = (uint32_t)((uint32_t)x[13]); v[5] = lift_vsplat(e, 4); }
  x[17] = sp + (32);
  v[6] = ((u128)0x800000008ULL << 64) | 0x800000008ULL;
  x[0] = x[16];
L_550c54:;
  v[16] = v[1];
  v[7] = v[1];
  v[17] = ((u128)0x20000000200ULL << 64) | 0x20000000200ULL;
  { u128 a_ = v[4], b_ = v[0], d_ = v[16], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[16] = r_; }  // mla
  { u128 a_ = v[16], b_ = v[2], d_ = v[17], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[17] = r_; }  // mla
  v[16] = ((u128)0x20000000200ULL << 64) | 0x20000000200ULL;
  { u128 a_ = v[3], b_ = v[0], d_ = v[7], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[7] = r_; }  // mla
  { u128 a_ = v[7], b_ = v[2], d_ = v[16], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[16] = r_; }  // mla
  v[7] = v[5];
  { u128 a_ = v[16], d_ = v[7], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (10 >= 64 ? 0 : e >> 10); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[7] = r_; }  // usra
  v[16] = v[5];
  { u128 a_ = v[17], d_ = v[16], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (10 >= 64 ? 0 : e >> 10); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[16] = r_; }  // usra
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[16] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[16] = r; }
  { u128 r = (v[16] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[7] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[16] = r; }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[0] = (uint64_t)r; }
  v[4] = lift_vi(0, v[4], v[6], 32, 4);
  { u128 t = (u128)(v[16]); memcpy((void *)(x[17]), &t, 16); }
  x[17] = x[17] + (16);
  v[3] = lift_vi(0, v[3], v[6], 32, 4);
  if (!fz) goto L_550c54;
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_550ce4;
L_550ca8:;
  x[0] = (uint32_t)((uint32_t)x[12] >> 2);
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[8] * (uint32_t)x[16]);
  x[17] = sp + (32);
  x[15] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[15]);
  x[12] = x[17] + (x[16] << 1);
  x[17] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[15] << 2);
  x[15] = (uint32_t)((uint32_t)x[17] << 2);
  x[17] = (uint32_t)((uint32_t)x[0] + (512));
  x[14] = x[14] - x[16];
L_550cd0:;
  x[16] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] >> 10));
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 2); }
  x[12] = x[12] + (2);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[15]);
  if (!fz) goto L_550cd0;
L_550ce4:;
  x[26] = (uint32_t)((uint32_t)x[8] + (-1));
  x[27] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[28] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b14ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0ULL);
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[9] = (uint64_t)t; }
  x[11] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff00ULL) | (((uint32_t)x[12] << 8) & 0xff00ULL));
  x[11] = (uint32_t)(0x2cULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[10] = sp + (32);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[11] = (uint32_t)(0xffffULL);
L_550d40:;
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[28]);
  x[14] = (uint32_t)((uint32_t)x[12] << 16);
  x[13] = (uint32_t)((uint32_t)x[13] << 16);
  x[14] = (uint32_t)((uint32_t)x[14] + (65536));
L_550d50:;
  x[16] = x[25] + (4);
  x[15] = (uint32_t)((uint32_t)x[8] << 16);
L_550d58:;
  x[25] = x[16];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[16] = (uint64_t)t; }
L_550d60:;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_550d7c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_550d8c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_550d60;
  goto L_550eec;
L_550d7c:;
  if ((uint32_t)x[16] == 0) goto L_550ebc;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_550d60;
  goto L_550eb4;
L_550d8c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[16] = x[25] + (4);
  if ((((uint32_t)x[12] >> 31) & 1) != 0) goto L_550ea0;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550d58;
  goto L_550db0;
L_550da4:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[17] = (uint32_t)x[17];
  x[16] = x[16] + (6);
  if (fz) goto L_550d58;
L_550db0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[16]), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x3fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_550da4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (1))), 1); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[2] << 1))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[1]);
  x[4] = (uint32_t)((uint32_t)x[3] + (960));
  x[3] = (uint32_t)((uint32_t)x[3] + (1983));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[4]));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x189ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_550da4;
  x[3] = (uint32_t)((uint32_t)x[2] + (uint64_t)((int32_t)(uint32_t)x[3] >> 10));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_550da4;
  x[4] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[2]);
  x[5] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[13]);
  x[2] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[2]);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (2))), 4); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (3))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[3] << 8));
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (2))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[2]);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffffff00ULL) | (((uint32_t)x[2] << 8) & 0xffffff00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (2))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[2]);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[2] << 8));
  x[1] = (uint32_t)((uint32_t)x[1] + (-2));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (1384))), 8); x[2] = (uint64_t)t; }
  x[3] = x[2] + (48);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[1] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[2] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[2] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[2]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[3] = (uint64_t)t; }
  x[1] = (x[1] & ~0x3ULL) | ((x[3] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[2]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  x[2] = (x[2] & ~0x3ULL) | ((x[1] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[21]), &t, 8); }
  goto L_550da4;
L_550ea0:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[17] = (uint32_t)x[17];
  if ((fn != fv)) goto L_550d58;
  x[16] = x[25] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[17] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[16] = x[16] + (10);
  goto L_550d58;
L_550eb4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint64_t)t; }
  goto L_550d50;
L_550ebc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[14]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[24]);
  x[13] = (uint32_t)((uint32_t)x[12] + (512));
  x[12] = (uint32_t)((uint32_t)x[12] + (1535));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[27] + (uint64_t)((int32_t)(uint32_t)x[12] >> 10));
  goto L_550d40;
L_550eec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_550f1c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (272);
  return lift_x01{x[0], x[1]};
L_550f1c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_550a14(0x550a14UL, (void *)&asm_550a14);
