#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN13WindowManager13ButtonDataMgr12updateButtonEv @ 0x3ada94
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

static lift_x01 asm_3ada94(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_3adf5c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (8))) + 8), 8); x[9] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3adf5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[27] = (uint64_t)t; }
  x[22] = 0x8e39ULL;
  x[22] = (x[22] & ~0xffff0000ULL) | 0x38e30000ULL;
  x[22] = (x[22] & ~0xffff00000000ULL) | 0xe38e00000000ULL;
  x[9] = 0ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  x[20] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)(0x48ULL);
  x[22] = (x[22] & ~0xffff000000000000ULL) | 0x8e38000000000000ULL;
L_3adaf4:;
  x[9] = x[9] * x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8008UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7IsTouchEPNS_8StSprVecE
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_3adbe4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 8), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[20]);
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  x[10] = x[10] - x[8];
  x[10] = (uint64_t)((int64_t)x[10] >> 3);
  x[10] = x[10] * x[22];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3adaf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe18UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3adb54;
  x[0] = (uint32_t)(0x3cULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (44))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
L_3adb54:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eec00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CJoyPad8IsRepeatEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[0]);
  if (x[8] != 0) goto L_3adb84;
  x[0] = (uint32_t)(0x3cULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (44))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
L_3adb84:;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eec00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CJoyPad8IsRepeatEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[20] & 0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if (fz) goto L_3adbf4;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9]));
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_3adc38;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 8), 8); x[10] = (uint64_t)t; }
  x[9] = x[10] - x[9];
  x[10] = 0x8e39ULL;
  x[10] = (x[10] & ~0xffff0000ULL) | 0x38e30000ULL;
  x[10] = (x[10] & ~0xffff00000000ULL) | 0xe38e00000000ULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[10] = (x[10] & ~0xffff000000000000ULL) | 0x8e38000000000000ULL;
  x[9] = x[9] * x[10];
  x[10] = x[9] + (-1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3adc3c;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  goto L_3adc3c;
L_3adbe4:;
  x[28] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (48))), &t, 1); }
  goto L_3add44;
L_3adbf4:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_3adc54;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3adc1c;
  x[0] = (uint32_t)(0x3cULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (44))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
L_3adc1c:;
  x[0] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eea60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CJoyPad6IsTrigEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3adccc;
  x[28] = (uint32_t)(0x1ULL);
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[19] + (48))), &t, 1); }
  goto L_3add44;
L_3adc38:;
  x[8] = (uint32_t)(0ULL);
L_3adc3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (48))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3adc60;
L_3adc54:;
  x[28] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  goto L_3add44;
L_3adc60:;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)(int64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_3add3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x44330000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[9] = (uint32_t)(0x48ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (200))), 4); v[0] = (u128)t; }
  x[8] = x[10] + x[8] * x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (220))), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 4); v[5] = (u128)t; }
  v[1] = (u128)(uint64_t)(0xbf000000ULL);
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[5]) - lift_f32(v[4])));
  v[4] = (u128)(uint64_t)(0x41f00000ULL);
  v[4] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_3add10;
  v[0] = lift_fbits((lift_f32(v[2]) - lift_f32(v[4])));
  goto L_3add30;
L_3adccc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3adcf0;
  x[0] = (uint32_t)(0x3cULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (44))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
L_3adcf0:;
  x[0] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eefd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CJoyPad9IsReleaseEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3adfa0;
  x[8] = (uint32_t)(0x1ULL);
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
  x[28] = (uint32_t)(0x3ULL);
  goto L_3add44;
L_3add10:;
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  v[3] = (u128)(uint64_t)(0xc1f00000ULL);
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  { double a = lift_f32(v[2]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = (u128)(uint64_t)(0ULL);
  if ((fn != fv)) goto L_3add30;
  v[0] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
L_3add30:;
  v[2] = (u128)(uint64_t)(0x3e800000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b5244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule23setControllerAutoScrollEff
L_3add3c:;
  x[28] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0x1ULL);
L_3add44:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b5214UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule26autoControllerScrollUpdateEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b5280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule6updateEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 8), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)(0x8e39ULL);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xffff0000ULL) | 0x38e30000ULL);
  x[8] = x[8] - x[23];
  x[8] = x[8] >> 3;
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3adf5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[20] = 0ULL;
  x[8] = x[8] + (x[8] << 3);
  x[22] = 0ULL;
  x[24] = x[8] << 3;
  x[25] = (uint32_t)((uint32_t)x[25] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (4))), &t, 4); }
  goto L_3addf0;
L_3add9c:;
  x[23] = x[23] + x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (16))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e647fUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a90d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7FSprite13changeTextureEPKc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e64a7UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a90d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7FSprite13changeTextureEPKc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e64cfUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a90d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7FSprite13changeTextureEPKc
L_3addd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 8), 8); x[8] = (uint64_t)t; }
  x[22] = x[22] + (1);
  x[20] = x[20] + (72);
  x[8] = x[8] - x[23];
  x[8] = x[8] >> 3;
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3adf5c;
L_3addf0:;
  x[26] = x[23] + x[20];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3ade20;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[20] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_3adf80;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3ade20;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3adf80;
L_3ade20:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4f10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule8isScrollEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3ade34;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3ade70;
L_3ade34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[20] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8008UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7IsTouchEPNS_8StSprVecE
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_3ade4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3ade70;
L_3ade4c:;
  if ((uint32_t)x[27] == 0) goto L_3ade58;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3ade70;
L_3ade58:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3adf10;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3adf10;
L_3ade70:;
  x[8] = x[23] + x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_3adf10;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (9))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_3ade8c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_3adf10;
L_3ade8c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (9))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3aded8;
  if ((uint32_t)x[8] != 0) goto L_3adf10;
  x[27] = x[23] + x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e640aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a90d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7FSprite13changeTextureEPKc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e6431UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a90d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7FSprite13changeTextureEPKc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[27] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e6458UL);
  goto L_3adf0c;
L_3aded8:;
  x[27] = x[23] + x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e64f7UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a90d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7FSprite13changeTextureEPKc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e651eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a90d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7FSprite13changeTextureEPKc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[27] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e6545UL);
L_3adf0c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a90d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7FSprite13changeTextureEPKc
L_3adf10:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[20] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e806cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11IsTriggeredEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_3adf2c;
  if ((uint32_t)x[25] == 0) goto L_3addd0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3addd0;
L_3adf2c:;
  x[8] = x[23] + x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_3addd0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (9))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_3addd0;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (9))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3add9c;
  if ((uint32_t)x[8] == 0) goto L_3add9c;
  goto L_3addd0;
L_3adf5c:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
L_3adf60:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_3adf80:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 4); }
  x[8] = x[23] + x[20];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[0] = (uint64_t)t; }
  goto L_3adf60;
L_3adfa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3adfc4;
  x[0] = (uint32_t)(0x3cULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (44))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
L_3adfc4:;
  x[0] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eee98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CJoyPad6IsPushEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3adc54;
  x[8] = (uint32_t)(0x1ULL);
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
  x[28] = (uint32_t)(0x2ULL);
  goto L_3add44;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
undefined4 __thiscall WindowManager_ButtonDataMgr_updateButton(ButtonDataMgr *self)
{
  return (undefined4)asm_3ada94((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3ada94(0x3ada94UL, (void *)&asm_3ada94);
