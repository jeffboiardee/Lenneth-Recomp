#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN8fine_lib22Lib_SpreadsheetConnect12sendSaveDataEPKviS2_i @ 0x2f46b8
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

static lift_x01 asm_2f46b8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  sp = sp + (-544);
  x[28] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  if (x[1] == 0) goto L_2f4c50;
  x[24] = x[3];
  if (x[3] == 0) goto L_2f4c50;
  x[23] = (uint32_t)((uint32_t)x[2]);
  x[26] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[23];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (16))), &t, 8); }
  x[0] = x[26];
  x[22] = (uint32_t)((uint32_t)x[4]);
  x[25] = x[1];
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  x[27] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[22];
  x[21] = x[0];
  x[0] = x[27];
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  x[19] = x[0];
  x[0] = x[21];
  x[1] = x[25];
  x[2] = x[26];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[19];
  x[1] = x[24];
  x[2] = x[27];
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (24))), &t, 8); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = sp + (136);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2f47a4;
  x[24] = (uint32_t)((uint32_t)x[23]);
  x[25] = x[21];
  x[23] = (uint64_t)&LIFT_DATA_AT(0x8c807aUL);
L_2f476c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[3] = (uint64_t)t; }
  x[0] = sp + (208);
  x[1] = (uint32_t)(0x100ULL);
  x[2] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f455cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2f455c
  x[0] = sp + (208);
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (136);
  x[1] = sp + (208);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  x[25] = x[25] + (1);
  if (!fz) goto L_2f476c;
L_2f47a4:;
  x[0] = sp + (112);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2f4804;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[24] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[22]);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8c807aUL);
L_2f47cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[3] = (uint64_t)t; }
  x[0] = sp + (208);
  x[1] = (uint32_t)(0x100ULL);
  x[2] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f455cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2f455c
  x[0] = sp + (208);
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (112);
  x[1] = sp + (208);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  x[24] = x[24] + (1);
  if (!fz) goto L_2f47cc;
L_2f4804:;
  x[0] = (uint32_t)(0xc0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f440UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3RefC2Ev
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4450UL)), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[22];
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[22] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[22] + (32))) + 16), &t, 16); }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[22] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[22] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[23] + (16)), &t, 16); }
  x[23] = x[23] + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[22] + (96))), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (144))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[22] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[22] + (160))) + 16), &t, 16); }
  x[0] = sp + (88);
  x[19] = sp + (88);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c7f97UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[9] = (uint64_t)t; }
  x[10] = x[19] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[1] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[0] = x[29] + (-160);
  x[19] = x[29] + (-160);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[29] + (-152))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[29] + (-152))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = x[19] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = x[8] >> 1;
  x[1] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[9]);
  x[2] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[10]);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f48b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_2f48b4:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (64))), &t, 8); }
  x[0] = x[29] + (-160);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c7ff8UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2f48fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[29] + (-152))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[29] + (-152))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (-160))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (72))), &t, 8); }
  goto L_2f4918;
L_2f48fc:;
  x[0] = sp + (64);
  x[1] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4918;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_2f4918:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[2] = (uint64_t)t; }
  x[0] = x[22] + (168);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f54a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE6assignIPS6_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS6_NS_15iterator_traitsISC_E9referenceEEE5valueEvE4typeESC_SC_
  x[0] = (uint32_t)(0x100000ULL);
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  x[2] = (uint32_t)(0x100000ULL);
  x[1] = (uint32_t)(0ULL);
  x[23] = x[0];
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[0] = sp + (40);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c8025UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2f4960;
  x[8] = sp + (40);
  x[8] = x[8] | 0x1ULL;
  goto L_2f49a4;
L_2f4960:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] & 0xfffffffffffffffeULL;
  x[1] = x[8] + (-1);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x7ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2f49a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[2] = x[9] - x[8];
  x[0] = sp + (40);
  x[6] = (uint32_t)(0x7ULL);
  x[4] = 0ULL;
  x[5] = x[3];
  x[7] = (uint64_t)&LIFT_DATA_AT(0x8c8029UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8664UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE21__grow_by_and_replaceEmmmmmmPKc
  goto L_2f49dc;
L_2f49a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[8] = (uint64_t)t; }
L_2f49a4:;
  x[9] = (uint32_t)(0x6f72ULL);
  x[10] = (uint32_t)(0x6e41ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x64690000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x72640000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (3))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2f49d4;
  x[8] = (uint32_t)(0xeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 1); }
  goto L_2f49dc;
L_2f49d4:;
  x[8] = (uint32_t)(0x7ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
L_2f49dc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5ed380UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17vpspRevisionCheckv
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[8] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f0c14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_DeviceSystem13getDeviceNameEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 1); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[27] = (uint64_t)t; }
  x[8] = sp + (160);
  x[19] = sp + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f0d64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_DeviceSystem12getOSVersionEv
  x[8] = sp + (40);
  { uint32_t r = (uint32_t)((uint32_t)x[20]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (160))), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] | 0x1ULL;
  x[6] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[27]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); x[8] = (uint64_t)t; }
  x[9] = x[29] + (-160);
  { uint32_t r = (uint32_t)((uint32_t)x[26]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (136))), 1); x[12] = (uint64_t)t; }
  x[9] = x[9] | 0x1ULL;
  x[11] = x[19] | 0x1ULL;
  x[5] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[25]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[7] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (112))), 1); x[8] = (uint64_t)t; }
  x[10] = sp + (136);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = x[10] | 0x1ULL;
  x[9] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[10] = sp + (112);
  x[10] = x[10] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[11]);
  x[1] = (uint32_t)(0x100000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  x[4] = (uint32_t)((uint32_t)x[24]);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp) + 8), &t, 8); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8c807fUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f455cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2f455c
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (160))), 1); x[8] = (uint64_t)t; }
  x[20] = x[21];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4aa0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_2f4aa0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4ab0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_2f4ab0:;
  x[2] = sp + (32);
  x[1] = (uint32_t)(0x100000ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x75ecc8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // base64Encode
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4bb0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfff0UL)), 8); x[10] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = sp + (160);
  x[11] = sp + (160);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (160))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (8))), &t, 16); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (184))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((sp + (184))) + 8), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (8))), 16); v[0] = (u128)t; }
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[19] = x[29] + (-160);
  x[1] = x[22] + (112);
  x[0] = x[29] + (-160);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[29] + (-136))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[29] + (-136))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-160))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-152))), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f56d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2f56d8
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2f4b34;
  if (x[0] == 0) goto L_2f4b40;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  goto L_2f4b3c;
L_2f4b34:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
L_2f4b3c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_2f4b40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (160);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2f4b60;
  if (x[0] == 0) goto L_2f4b6c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  goto L_2f4b68;
L_2f4b60:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
L_2f4b68:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_2f4b6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[0] = x[22] + (40);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 4); }
  x[2] = x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 0);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f5840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIcNS_9allocatorIcEEE6assignIPKcEENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIcNS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6e8210UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7network10HttpClient11getInstanceEv
  x[21] = x[0];
  x[1] = (uint32_t)(0x3cULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6e9094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7network10HttpClient20setTimeoutForConnectEi
  x[0] = x[21];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6e83a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7network10HttpClient13enableCookiesEPKc
  x[0] = x[21];
  x[1] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6e8d80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7network10HttpClient4sendEPNS0_11HttpRequestE
  x[0] = x[20];
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[0] = x[23];
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4bdc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_2f4bdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_2f4c30;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2f4c24;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_2f4c10;
L_2f4bfc:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_2f4c1c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2f4bfc;
L_2f4c10:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_2f4bfc;
L_2f4c1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  goto L_2f4c28;
L_2f4c24:;
  x[0] = x[19];
L_2f4c28:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (72))), &t, 8); }
  lift_delete((void *)x[0]);
L_2f4c30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2f4c80;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (112))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2f4c90;
L_2f4c40:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (136))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4c50;
L_2f4c48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_2f4c50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2f4ca4;
  sp = sp + (544);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_2f4c80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (112))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4c40;
L_2f4c90:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (136))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2f4c48;
  goto L_2f4c50;
L_2f4ca4:;
  abort();
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4d94;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); x[0] = (uint64_t)t; }
  goto L_2f4d90;
L_2f4d4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (112))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4df0;
  goto L_2f4e14;
L_2f4d90:;
  lift_delete((void *)x[0]);
L_2f4d94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_2f4de0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2f4e00;
  x[21] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_2f4dc8;
L_2f4db4:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[21];
  if (fz) goto L_2f4dd4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2f4db4;
L_2f4dc8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_2f4db4;
L_2f4dd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
L_2f4dd8:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (72))), &t, 8); }
  lift_delete((void *)x[0]);
L_2f4de0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2f4d4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (112))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2f4e14;
L_2f4df0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (136))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2f4e34;
L_2f4df8:;
  x[0] = x[19];
  abort();
L_2f4e00:;
  x[0] = x[20];
  goto L_2f4dd8;
L_2f4e14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (136))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2f4df8;
  goto L_2f4e34;
L_2f4e34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2f46b8(0x2f46b8UL, (void *)&asm_2f46b8);
