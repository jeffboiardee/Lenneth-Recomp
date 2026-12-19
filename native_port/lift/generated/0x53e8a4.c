#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field11AttribCheckEP8CHARDATA @ 0x43e8a4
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

static lift_x01 asm_43e8a4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48dc8UL)), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48ddcUL)), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48dd0UL)), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48dd4UL)), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (263))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (264))), &t, 1); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((uint32_t)x[9] == 0) goto L_43ea24;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (176))), 4); v[0] = (u128)t; }
  x[19] = x[0];
  v[1] = (u128)(uint64_t)(0ULL);
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48dd8UL)), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_43e950;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_43e934;
  x[9] = (uint32_t)(0x44000000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  goto L_43e950;
L_43e934:;
  x[9] = (uint32_t)(0x45000000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_43e954;
  x[9] = (uint32_t)(0x43000000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
L_43e950:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (176))), &t, 4); }
L_43e954:;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_43e984;
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_43e9b4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (236))), 4); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (160))), &t, 4); }
  if ((((uint32_t)x[8] >> 11) & 1) == 0) goto L_43e9b4;
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_43e9a0;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x15ULL);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] + (-21));
  goto L_43e9b0;
L_43e984:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 4), 4); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 4); }
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_43ea2c;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_43ea24;
  goto L_43ea2c;
L_43e9a0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x15ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xffffffffffffffebULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] + (21));
L_43e9b0:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (236))), &t, 4); }
L_43e9b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_43ea10;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 2); x[10] = (uint64_t)(int64_t)t; }
  if (x[10] == 0) goto L_43ea10;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (164))), 4); v[0] = (u128)t; }
  x[20] = x[9] + x[10];
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48dccUL)), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((((uint32_t)x[8] >> 21) & 1) != 0) goto L_43ea44;
  x[9] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43e9f4;
  v[0] = (u128)(uint64_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (164))), &t, 4); }
L_43e9f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[3] = (u128)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x2ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[0] = lift_fbits((fz) ? lift_f32(v[1]) : lift_f32(v[0]));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  goto L_43ea50;
L_43ea10:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 4), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_43ea2c;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_43ea2c;
L_43ea24:;
  x[0] = (uint32_t)(0xffffULL);
  goto L_43f6a0;
L_43ea2c:;
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  goto L_43f6a0;
L_43ea44:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (156))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (156))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
L_43ea50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (270))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfde0UL)), 8); x[27] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[1] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43f734UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field5SetDDEiP11DEFENCEDATAP11rectint_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2180UL)), 8); x[22] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_43eddc;
L_43ea8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (270))), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = x[8] + (16);
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43f734UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field5SetDDEiP11DEFENCEDATAP11rectint_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[13]));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (246))), 1); x[14] = (uint64_t)t; }
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if ((((uint32_t)x[14] >> 5) & 1) == 0) goto L_43eb14;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 1); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)(0x118ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
  x[14] = x[14] + x[15] * x[16];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (176))), 4); v[0] = (u128)t; }
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[13] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
L_43eb14:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[15]));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 8));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[8] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[8] + (52))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[14]));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[8] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[8] + (44))) + 4), &t, 4); }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (60))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0xffffffffffff8000ULL);
  x[12] = (uint32_t)(0xfffffffffffff800ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x1000000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (64))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)(0x8000ULL);
  x[15] = (uint32_t)(0x800ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac57e8UL)), 8); x[16] = (uint64_t)t; }
  x[14] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[8] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[8] + (68))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[16]), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] + (32768));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (76))), &t, 4); }
  if ((!fz && fn == fv)) goto L_43ebe0;
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (3548))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | 0x800ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (3548))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 4); x[11] = (uint64_t)t; }
L_43ebe0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_43ec08;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (3548))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x800ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (3548))), &t, 2); }
L_43ec08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (76))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_43ec3c;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (5))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (3548))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x800ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (3548))), &t, 2); }
L_43ec3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c70UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ae8UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43ed30;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[24] = (uint64_t)t; }
L_43ec6c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (52))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_43ed14;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (60))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_43ed14;
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_43ed14;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_43ed14;
  x[9] = x[22] + (8);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[25]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43ed14;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 4); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 16), 16); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (112))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (80))) + 16), &t, 16); }
L_43ecd8:;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43f848UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14AttribCheckSubEP8CHARDATAP11DEFENCEDATA
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (36);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[25]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43ed14;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (112))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (80))) + 16), &t, 16); }
  goto L_43ecd8;
L_43ed14:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[22] = x[22] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43ed30;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  goto L_43ec6c;
L_43ed30:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_43edb0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5650UL)), 8); x[9] = (uint64_t)t; }
  x[22] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[24] = x[9] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_43ed7c;
L_43ed60:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[9] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  x[24] = x[24] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_43edb0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_43ed60;
L_43ed7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (32))), 4); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 16), 16); v[1] = (u128)t; }
  x[0] = x[19];
  x[1] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (112))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[25]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43f848UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14AttribCheckSubEP8CHARDATAP11DEFENCEDATA
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  goto L_43ed60;
L_43edb0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (3540))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_43edc4;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x440934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15AttribCheckSub2EP8CHARDATAP11DEFENCEDATA
L_43edc4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (3536))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_43ee14;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x441234UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16AttribSlopeCheckEP8CHARDATAP11DEFENCEDATA
  goto L_43ee20;
L_43eddc:;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_43edf4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_43ea8c;
L_43edf4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_43ea24;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 4); }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_43ea24;
  x[0] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  goto L_43f6a0;
L_43ee14:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff0fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (244))), &t, 4); }
L_43ee20:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[21] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (32))), &t, 4); }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (246))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((((uint32_t)x[10] >> 5) & 1) == 0) goto L_43ee88;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x118ULL);
  x[10] = x[21] + x[10] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (176))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
L_43ee88:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (44))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_43ef20;
  x[8] = x[19] - x[21];
  x[9] = (uint32_t)(0xaf8bULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x8af80000ULL);
  x[8] = x[8] >> 3;
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  if (fz) goto L_43f104;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_43ef28;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1228ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43ef28;
  x[25] = (uint32_t)(0ULL);
  goto L_43ef30;
L_43ef20:;
  x[22] = (uint32_t)(0ULL);
  goto L_43f314;
L_43ef28:;
  x[21] = x[21] + (280);
  x[25] = (uint32_t)(0x1ULL);
L_43ef30:;
  x[22] = (uint32_t)(0ULL);
  x[26] = (uint32_t)((uint32_t)x[25] << 16);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43ef5c;
L_43ef40:;
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  x[21] = x[21] + (280);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint32_t)x[26] + (65536));
  if (fz) goto L_43f314;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43ef40;
L_43ef5c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_43ef40;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (199))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_43ef40;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_43ef8c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (248))), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xc0ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_43ef8c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (176))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fz && fn == fv)) goto L_43ef40;
L_43ef8c:;
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_43ef9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43ef40;
L_43ef9c:;
  if ((((uint32_t)x[8] >> 17) & 1) != 0) goto L_43ef40;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (248))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_43ef40;
  if ((((uint32_t)x[8] >> 11) & 1) == 0) goto L_43efb4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 18) & 1) != 0) goto L_43ef40;
L_43efb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (208))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_43ef40;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_43ef40;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (270))), 1); x[0] = (uint64_t)t; }
  x[1] = x[8] + x[9];
  x[2] = sp + (24);
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[28] = (uint32_t)((uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43f734UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field5SetDDEiP11DEFENCEDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (96))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (88))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[8] + (88))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[8] + (104))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[8] + (104))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 2) & 1) != 0) goto L_43f0a0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (246))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 2) & 1) == 0) goto L_43f0a0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_43f0a0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_43f0a0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_43f0a0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_43f0a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_43f088;
  x[0] = (uint32_t)(0xa68ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (20))), &t, 4); }
  x[22] = x[24];
  x[0] = (uint64_t)lift_new(x[0]);
  x[24] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[24];
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[8]), &t, 8); }
  x[24] = x[22];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[22] = (uint64_t)t; }
L_43f088:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x323510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase17getIsLockEnemyHitEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_43f0a0;
  x[0] = x[19];
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x49b1d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10EventEnemyEP8CHARDATAS1_b
L_43f0a0:;
  x[0] = x[21];
  x[1] = x[19];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x441d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15CharAttribCheckEP8CHARDATAS1_P11DEFENCEDATAi
  x[11] = (uint32_t)((uint32_t)x[28]);
  if ((uint32_t)x[22] != 0) goto L_43ef40;
  if ((uint32_t)x[0] == 0) goto L_43ef40;
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_43f0c8;
L_43f0c0:;
  x[22] = (uint32_t)(0ULL);
  goto L_43ef40;
L_43f0c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (247))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_43f0f8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (246))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_43f0e4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43f0c0;
L_43f0e4:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x60000000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_43f0f8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (3548))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (3548))), &t, 2); }
L_43f0f8:;
  x[8] = (uint32_t)((uint32_t)x[0] & 0xff000000ULL);
  x[22] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[26]);
  goto L_43ef40;
L_43f104:;
  x[25] = 0ULL;
  x[22] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0x1ULL);
  x[26] = (uint32_t)(0x10000ULL);
  goto L_43f134;
L_43f118:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[22] = (uint64_t)t; }
L_43f11c:;
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
L_43f120:;
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[25] = x[25] + (280);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint32_t)x[26] + (65536));
  if (fz) goto L_43f314;
L_43f134:;
  x[8] = x[19] + x[25];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (472))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_43f120;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (479))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_43f120;
  x[28] = x[19] + x[25];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (526))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) == 0) goto L_43f160;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (538))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43f120;
L_43f160:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (488))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_43f120;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_43f120;
  x[8] = x[8] + (280);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  x[22] = x[19] + x[25];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (432))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (436))), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (550))), 1); x[0] = (uint64_t)t; }
  x[1] = x[9] + x[8];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[2] = sp + (24);
  x[24] = (uint32_t)((uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43f734UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field5SetDDEiP11DEFENCEDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (96))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (88))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[8] + (88))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[8] + (104))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[8] + (104))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 2) & 1) != 0) goto L_43f280;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_43f280;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_43f280;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_43f280;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_43f280;
  x[8] = x[19] + x[25];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (482))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43f238;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_43f280;
  x[8] = x[19] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (424))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_43f280;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (82))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_43f280;
L_43f238:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_43f268;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
L_43f268:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x323510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase17getIsLockEnemyHitEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_43f280;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x49b1d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10EventEnemyEP8CHARDATAS1_b
L_43f280:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (528))), 4); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[24]);
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_43f118;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[22] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xc0ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_43f2b0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (524))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_43f2b0;
  x[8] = x[19] + x[25];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fz && fn == fv)) goto L_43f11c;
L_43f2b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x441d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15CharAttribCheckEP8CHARDATAS1_P11DEFENCEDATAi
  x[11] = (uint32_t)((uint32_t)x[24]);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((uint32_t)x[22] != 0) goto L_43f120;
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_43f2d8;
L_43f2d0:;
  x[22] = (uint32_t)(0ULL);
  goto L_43f120;
L_43f2d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (527))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_43f308;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (246))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_43f2f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43f2d0;
L_43f2f4:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x60000000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_43f308;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (3548))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (3548))), &t, 2); }
L_43f308:;
  x[8] = (uint32_t)((uint32_t)x[0] & 0xff000000ULL);
  x[22] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[26]);
  goto L_43f120;
L_43f314:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (160))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xc00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (164))), &t, 4); }
  if ((fz || fn != fv)) goto L_43f350;
  x[9] = (uint32_t)(0x45400000ULL);
  goto L_43f35c;
L_43f350:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xc01ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_43f364;
  x[9] = (uint32_t)(0xffffffffc5400000ULL);
L_43f35c:;
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (160))), &t, 4); }
L_43f364:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xc00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_43f374;
  x[8] = (uint32_t)(0x45400000ULL);
  goto L_43f380;
L_43f374:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xc01ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_43f388;
  x[8] = (uint32_t)(0xffffffffc5400000ULL);
L_43f380:;
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (164))), &t, 4); }
L_43f388:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_43f498;
  if ((((uint32_t)x[22] >> 30) & 1) == 0) goto L_43f4bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1227ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] >> 16);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43f4bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[22] >> 16) & 0xffULL);
  x[11] = (uint32_t)(0x118ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[11] = x[9] + x[10] * x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (249))), 1); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 4) & 1) != 0) goto L_43f4bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43f458;
  x[12] = (uint32_t)(0x118ULL);
  x[12] = x[9] + x[10] * x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (152))), 4); v[3] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[3])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (224))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (156))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[4]) + lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (228))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (202))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43f458;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (202))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xc0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43f458;
  x[12] = (uint32_t)(0x118ULL);
  x[12] = x[9] + x[10] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (144))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (167))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43f458;
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (167))), &t, 1); }
L_43f458:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (246))), 1); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 5) & 1) != 0) goto L_43f6f8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (202))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43f6f8;
  x[11] = x[11] + (248);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 7) & 1) != 0) goto L_43f6d0;
  if ((((uint32_t)x[11] >> 6) & 1) == 0) goto L_43f6f8;
  x[11] = (uint32_t)(0x118ULL);
  x[9] = x[9] + x[10] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (156))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x43800000ULL);
  x[11] = (uint32_t)(0x44800000ULL);
  goto L_43f6e8;
L_43f498:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 21) & 1) == 0) goto L_43f4dc;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffdfffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (244))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (258))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (3548))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffeULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (3548))), &t, 2); }
  goto L_43f4dc;
L_43f4bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_43f4d0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (3548))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffeULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (3548))), &t, 2); }
L_43f4d0:;
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffdfffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (244))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (258))), &t, 1); }
L_43f4dc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (3548))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] & 0xfffffeffULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x4000000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((uint32_t)x[8] & 0x20ULL);
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[12] = (uint32_t)((uint32_t)x[9] & 0xfbffffffULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[11] >> 5));
  x[11] = (uint32_t)((uint32_t)x[12] | 0x8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_43f56c;
  if ((uint32_t)x[10] == 0) goto L_43f56c;
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_43f574;
L_43f518:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff0fULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffbffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[19] + (244))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[19] + (244))) + 4), &t, 4); }
  if ((((uint32_t)x[8] >> 6) & 1) == 0) goto L_43f578;
L_43f52c:;
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_43f588;
L_43f530:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (248))), &t, 4); }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_43f58c;
L_43f540:;
  x[10] = (uint32_t)(0x100ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x4000000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (272))), &t, 1); }
  if (fz) goto L_43f624;
  x[10] = (uint32_t)(0xfffffffffffff3f7ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (244))), &t, 4); }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_43f660;
L_43f564:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[8] = (uint64_t)t; }
  goto L_43f69c;
L_43f56c:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (244))), &t, 4); }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_43f518;
L_43f574:;
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_43f52c;
L_43f578:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffbfULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (248))), &t, 4); }
  if ((((uint32_t)x[8] >> 7) & 1) == 0) goto L_43f530;
L_43f588:;
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_43f540;
L_43f58c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffbffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (248))), &t, 4); }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_43f5d0;
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_43f65c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_43f654;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)(0xfffffffffffffb07ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x8ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[19] + (240))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[19] + (240))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (236))), &t, 4); }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_43f564;
  goto L_43f660;
L_43f5d0:;
  x[10] = (uint32_t)((uint32_t)x[9] & 0xffffff0fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (244))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43f604;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[11] = (uint64_t)t; }
  x[12] = x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xf9ffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[12]), &t, 4); }
L_43f604:;
  if ((((uint32_t)x[9] >> 11) & 1) != 0) goto L_43f65c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_43f65c;
  x[9] = (uint32_t)((uint32_t)x[10] | 0x800ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (244))), &t, 4); }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_43f564;
  goto L_43f660;
L_43f624:;
  x[10] = (uint32_t)(0x808ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_43f65c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfffffffffffff3f7ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (244))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] & 0xffffdfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (248))), &t, 4); }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_43f564;
  goto L_43f660;
L_43f654:;
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (272))), &t, 1); }
L_43f65c:;
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_43f564;
L_43f660:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 4), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_43f67c;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_43f67c;
  x[9] = (uint32_t)(0x4ULL);
  goto L_43f690;
L_43f67c:;
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43f690;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
L_43f690:;
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x8ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
L_43f69c:;
  x[0] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[22]);
L_43f6a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43f710;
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
L_43f6d0:;
  x[11] = (uint32_t)(0x118ULL);
  x[9] = x[9] + x[10] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (156))), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)(0x8000ULL);
  x[10] = (uint32_t)(0x43800000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x442a0000ULL);
L_43f6e8:;
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[9] + (156))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (176))), &t, 4); }
L_43f6f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_43f4dc;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x200000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (258))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (244))), &t, 4); }
  goto L_43f4dc;
L_43f710:;
  abort();
  x[19] = x[0];
  x[0] = x[24];
  goto L_43f728;
L_43f728:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_43e8a4(0x43e8a4UL, (void *)&asm_43e8a4);
