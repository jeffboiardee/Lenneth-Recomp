#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *); void lift_ndk_ios_base_init(uint64_t, uint64_t);
// _ZN21CMenuBattleEquExplainC2Eii @ 0x3598e8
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

static lift_x01 asm_3598e8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  sp = sp + (-640);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dd340UL)), 16); v[0] = (u128)t; }
  x[21] = (uint32_t)((uint32_t)x[2]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  x[8] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (80))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (78))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5538UL)), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (76))), &t, 2); }
  x[8] = x[8] + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (84))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (100))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[0] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (120))), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(x[19] + (108)), &t, 4); }
  x[19] = x[19] + (108);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (-4))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_359998;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[22]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[20] = (uint64_t)t; }
L_359998:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  x[1] = x[0];
  x[0] = sp + (296);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (296);
  x[2] = 0ULL;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (112))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (132))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35bfd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0a50UL)), 8); x[25] = (uint64_t)t; }
  x[10] = 0x359a04ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e3cf8UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[27] = (uint64_t)t; }
  x[24] = sp + (320);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e3cf8UL);
  switch (x[10]) { case 0x359a04ULL: goto L_359a04; case 0x359af0ULL: goto L_359af0; case 0x359bbcULL: goto L_359bbc; case 0x359c88ULL: goto L_359c88; case 0x359e6cULL: goto L_359e6c; case 0x35bfd8ULL: goto L_35bfd8; default: abort(); }  // jump table
L_359a04:;
  x[20] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (280))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (280))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (272))), &t, 8); }
  x[21] = (uint64_t)&LIFT_DATA_AT(0x8e3a81UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8e3a85UL);
  goto L_359a50;
L_359a24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (336))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (320))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (328))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (328))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (280))), &t, 8); }
L_359a44:;
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35a340;
L_359a50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[23] = (uint64_t)t; }
  if (x[23] != 0) goto L_359a7c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[23] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[8]), &t, 8); }
L_359a7c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[23];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f29cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager25getWpnAttackZoneAbleCheckEii
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_359ab8;
  x[0] = sp + (320);
  x[1] = x[21];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_359a24;
  x[0] = sp + (272);
  x[1] = sp + (320);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  goto L_359adc;
L_359ab8:;
  x[0] = sp + (320);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_359a24;
  x[0] = sp + (272);
  x[1] = sp + (320);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
L_359adc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (320))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_359a44;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (336))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_359a44;
L_359af0:;
  x[0] = sp + (272);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_359b1c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_359b1c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_35a620;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_359b50;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[22]), &t, 8); }
L_359b50:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f3c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager17getEquElementNameEi
  x[21] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (272);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_359b90;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[22]), &t, 8); }
L_359b90:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager26getEquElementInfoElseWeponEii
  x[20] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (272);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  goto L_35a634;
L_359bbc:;
  x[0] = sp + (272);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_359be8;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_359be8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_35a9ec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_359c1c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[22]), &t, 8); }
L_359c1c:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f3c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager17getEquElementNameEi
  x[21] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (272);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_359c5c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[22]), &t, 8); }
L_359c5c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager26getEquElementInfoElseWeponEii
  x[20] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (272);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  goto L_35aa00;
L_359c88:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (280))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (280))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (264))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (264))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (248))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (248))) + 8), &t, 8); }
  if (x[20] != 0) goto L_359cb0;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_359cb0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (224);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[26] = (uint64_t)t; }
  x[21] = sp + (320);
  x[9] = x[25] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[26] + (64);
  x[8] = x[25] + (64);
  x[20] = x[21] + (128);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (336))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (320))), &t, 16); }
  x[0] = x[20];
  x[1] = x[22];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[11] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(x[23]);
  x[21] = x[21] + (32);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[11] = x[11] + (16);
  x[9] = x[26] + (24);
  x[10] = x[26] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (592))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (584))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (448))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (336))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (440))), &t, 4); }
  x[1] = sp + (224);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_359d94;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_359d94:;
  x[28] = (uint32_t)(0x5ULL);
  goto L_359da8;
L_359d9c:;
  x[0] = sp + (272);
  x[1] = sp + (248);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_359da8:;
  x[0] = sp + (320);
  x[1] = sp + (248);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_35a050;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_359d9c;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_359e00;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (248))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  goto L_359e60;
L_359e00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35c050;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_359e2c;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[25] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[23] != 0) goto L_359e4c;
  goto L_359e5c;
L_359e2c:;
  x[8] = x[23] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_359e4c:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[23];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_359e5c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[23] << 0))), &t, 1); }
L_359e60:;
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (280))), &t, 8); }
  goto L_359da8;
L_359e6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (280))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (280))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (264))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (264))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (248))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (248))) + 8), &t, 8); }
  if (x[20] != 0) goto L_359e94;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_359e94:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (224);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[26] = (uint64_t)t; }
  x[21] = sp + (320);
  x[9] = x[25] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[26] + (64);
  x[8] = x[25] + (64);
  x[20] = x[21] + (128);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (336))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (320))), &t, 16); }
  x[0] = x[20];
  x[1] = x[22];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[11] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(x[23]);
  x[21] = x[21] + (32);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[11] = x[11] + (16);
  x[9] = x[26] + (24);
  x[10] = x[26] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (592))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (584))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (448))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (336))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (440))), &t, 4); }
  x[1] = sp + (224);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_359f78;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_359f78:;
  x[28] = (uint32_t)(0x5ULL);
  goto L_359f8c;
L_359f80:;
  x[0] = sp + (272);
  x[1] = sp + (248);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_359f8c:;
  x[0] = sp + (320);
  x[1] = sp + (248);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_35a1c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_359f80;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_359fe4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (248))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  goto L_35a044;
L_359fe4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35c058;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35a010;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[25] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[23] != 0) goto L_35a030;
  goto L_35a040;
L_35a010:;
  x[8] = x[23] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_35a030:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[23];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_35a040:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[23] << 0))), &t, 1); }
L_35a044:;
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (280))), &t, 8); }
  goto L_359f8c;
L_35a050:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[9] = 0xaaaaaaaaaaaaaaaaULL;
  x[8] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = (x[9] & ~0xffffULL) | 0xaaabULL;
  x[8] = x[8] * x[9];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a0e4;
  x[23] = x[8] + (-3);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_35a0a8;
L_35a080:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (232))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (232))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (224))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (280))), &t, 8); }
L_35a0a0:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (fc) goto L_35a0e4;
L_35a0a8:;
  x[0] = sp + (224);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_35a080;
  x[0] = sp + (272);
  x[1] = sp + (224);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35a0a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (!fc) goto L_35a0a8;
L_35a0e4:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[22] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x4e20ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[8] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[23] = (uint64_t)t; }
  if (x[23] != 0) goto L_35a15c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[23] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[8]), &t, 8); }
L_35a15c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  x[1] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c07c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35a414;
  x[3] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35a420;
L_35a19c:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_35a43c;
  x[4] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35a448;
L_35a1b4:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35a464;
  x[5] = x[9] + (1);
  goto L_35a468;
L_35a1c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[9] = 0xaaaaaaaaaaaaaaaaULL;
  x[8] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = (x[9] & ~0xffffULL) | 0xaaabULL;
  x[8] = x[8] * x[9];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a25c;
  x[23] = x[8] + (-3);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_35a220;
L_35a1f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (232))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (232))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (224))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (280))), &t, 8); }
L_35a218:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (fc) goto L_35a25c;
L_35a220:;
  x[0] = sp + (224);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (280))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_35a1f8;
  x[0] = sp + (272);
  x[1] = sp + (224);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35a218;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (!fc) goto L_35a220;
L_35a25c:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[22] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[2] = (uint32_t)(0x4e20ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[8] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[23] = (uint64_t)t; }
  if (x[23] != 0) goto L_35a2d4;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[23] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[8]), &t, 8); }
L_35a2d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  x[1] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c084;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35a428;
  x[3] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35a434;
L_35a314:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_35a450;
  x[4] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35a45c;
L_35a32c:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35a540;
  x[5] = x[9] + (1);
  goto L_35a544;
L_35a340:;
  x[0] = sp + (248);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_35a374;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_35a374:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_35b0b4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_35a3a8;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[22]), &t, 8); }
L_35a3a8:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f3c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager17getEquElementNameEi
  x[21] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (248);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_35a3e8;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[22]), &t, 8); }
L_35a3e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f2c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager22getEquElementInfoWeponEii
  x[20] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (248);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  goto L_35b0c8;
L_35a414:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a19c;
L_35a420:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35a428:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a314;
L_35a434:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35a43c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[4] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a1b4;
L_35a448:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35a450:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[4] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a32c;
L_35a45c:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35a464:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[5] = (uint64_t)t; }
L_35a468:;
  x[6] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c3434UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog12createItemExEPKcS1_S1_S1_S1_i
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (408))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (336))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (344))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_35a4d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (424))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35a4d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35a500;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35a500:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (272))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35bfd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (280))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35bfcc;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35a534;
L_35a520:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35bfc4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35a520;
L_35a534:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35a520;
L_35a540:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[5] = (uint64_t)t; }
L_35a544:;
  x[6] = (uint32_t)(0x1ULL);
  x[7] = (uint32_t)(0x2ULL);
  x[0] = x[22];
  x[2] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c368cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog18createItemExBattleEPKcS1_S1_S1_S1_ii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (408))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (336))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (344))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_35a5b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (424))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35a5b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35a5e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35a5e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (272))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35bfd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (280))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35bfcc;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35a614;
L_35a600:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35bfc4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35a600;
L_35a614:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35a600;
L_35a620:;
  x[0] = sp + (272);
  x[2] = (uint32_t)(0x5ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e7b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
L_35a634:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  if (x[20] != 0) goto L_35a65c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_35a65c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (200);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[26] = (uint64_t)t; }
  x[21] = sp + (320);
  x[9] = x[25] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[26] + (64);
  x[8] = x[25] + (64);
  x[20] = x[21] + (128);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (336))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (320))), &t, 16); }
  x[0] = x[20];
  x[1] = x[22];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[11] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(x[23]);
  x[21] = x[21] + (32);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[11] = x[11] + (16);
  x[9] = x[26] + (24);
  x[10] = x[26] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (592))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (584))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (448))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (336))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (440))), &t, 4); }
  x[1] = sp + (200);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35a740;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35a740:;
  x[28] = (uint32_t)(0x5ULL);
  goto L_35a754;
L_35a748:;
  x[0] = sp + (248);
  x[1] = sp + (224);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_35a754:;
  x[0] = sp + (320);
  x[1] = sp + (224);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_35a818;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35a748;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35a7ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[23]), &t, 16); }
  goto L_35a80c;
L_35a7ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[22] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35c060;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35a7d8;
  x[8] = (uint32_t)((uint32_t)x[22] << 1);
  x[25] = x[23];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[22] != 0) goto L_35a7f8;
  goto L_35a808;
L_35a7d8:;
  x[8] = x[22] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((x[23] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[23] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
L_35a7f8:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[22];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_35a808:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[22] << 0))), &t, 1); }
L_35a80c:;
  x[8] = x[23] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (256))), &t, 8); }
  goto L_35a754;
L_35a818:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[9] = 0xaaaaaaaaaaaaaaaaULL;
  x[8] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = (x[9] & ~0xffffULL) | 0xaaabULL;
  x[23] = x[8] * x[9];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a944;
  x[24] = x[23] + (-3);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_35a870;
L_35a848:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (200))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (200))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (256))), &t, 8); }
L_35a868:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (fc) goto L_35a8ac;
L_35a870:;
  x[0] = sp + (200);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_35a848;
  x[0] = sp + (248);
  x[1] = sp + (200);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35a868;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (!fc) goto L_35a870;
L_35a8ac:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35a944;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[23] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x4e20ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[8] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c0ac;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35b7ac;
  x[22] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35b7b8;
L_35a930:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35b7c0;
  x[24] = x[9] + (1);
  goto L_35b7c4;
L_35a944:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[22] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x4e20ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[8] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c08c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35adc8;
  x[23] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35add4;
L_35a9c0:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_35addc;
  x[24] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35ade8;
L_35a9d8:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35adf0;
  x[25] = x[9] + (1);
  goto L_35adf4;
L_35a9ec:;
  x[0] = sp + (272);
  x[2] = (uint32_t)(0x5ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e7b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
L_35aa00:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  if (x[20] != 0) goto L_35aa28;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_35aa28:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (200);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[23] = (uint64_t)t; }
  x[20] = sp + (320);
  x[9] = x[25] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[21] = x[23] + (64);
  x[8] = x[25] + (64);
  x[0] = x[20] + (128);
  x[22] = x[20] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (336))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (320))), &t, 16); }
  x[1] = x[22];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (104))), &t, 8); }
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[11] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(x[21]);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[23] + (24);
  x[11] = x[11] + (16);
  x[10] = x[23] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[20] + (32);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (592))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (584))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (448))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (336))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (96))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (440))), &t, 4); }
  x[1] = sp + (200);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35ab0c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35ab0c:;
  x[26] = (uint32_t)(0x5ULL);
  goto L_35ab20;
L_35ab14:;
  x[0] = sp + (248);
  x[1] = sp + (224);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_35ab20:;
  x[0] = sp + (320);
  x[1] = sp + (224);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[26]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_35abe4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35ab14;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35ab78;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[23]), &t, 16); }
  goto L_35abd8;
L_35ab78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[22] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35c068;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35aba4;
  x[8] = (uint32_t)((uint32_t)x[22] << 1);
  x[20] = x[23];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  x[20] = x[20] + (1);
  if (x[22] != 0) goto L_35abc4;
  goto L_35abd4;
L_35aba4:;
  x[8] = x[22] + (16);
  x[25] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[25];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[25] | 0x1ULL;
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((x[23] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[23] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
L_35abc4:;
  x[0] = x[20];
  x[1] = x[24];
  x[2] = x[22];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_35abd4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (x[22] << 0))), &t, 1); }
L_35abd8:;
  x[8] = x[23] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (256))), &t, 8); }
  goto L_35ab20;
L_35abe4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[9] = 0xaaaaaaaaaaaaaaaaULL;
  x[8] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = (x[9] & ~0xffffULL) | 0xaaabULL;
  x[20] = x[8] * x[9];
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35ad20;
  x[23] = x[20] + (-3);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_35ac3c;
L_35ac14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (200))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (200))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (256))), &t, 8); }
L_35ac34:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (fc) goto L_35ac78;
L_35ac3c:;
  x[0] = sp + (200);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_35ac14;
  x[0] = sp + (248);
  x[1] = sp + (200);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35ac34;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (!fc) goto L_35ac3c;
L_35ac78:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35ad20;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[23] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x4e20ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[8] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c0b4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35b93c;
  x[24] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35b948;
L_35ad04:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35b950;
  x[22] = x[9] + (1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[25] = (uint64_t)t; }
  if (x[25] != 0) goto L_35b978;
  goto L_35b95c;
L_35ad20:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[23] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x4e20ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[8] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c094;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35aec0;
  x[22] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35aecc;
L_35ad9c:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_35aed4;
  x[24] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35aee0;
L_35adb4:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35aee8;
  x[25] = x[9] + (1);
  goto L_35aeec;
L_35adc8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a9c0;
L_35add4:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35addc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a9d8;
L_35ade8:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35adf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[25] = (uint64_t)t; }
L_35adf4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[26] = (uint64_t)t; }
  if (x[26] != 0) goto L_35ae20;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[8]), &t, 8); }
L_35ae20:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[10] = (uint64_t)t; }
  x[26] = x[0];
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[28] = (uint64_t)t; }
  x[10] = sp + (272);
  x[10] = x[10] | 0x1ULL;
  x[27] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  if (x[28] != 0) goto L_35ae74;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[28] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(x[8]), &t, 8); }
L_35ae74:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  x[7] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(sp), &t, 4); }
  x[0] = x[22];
  x[1] = x[23];
  x[2] = x[24];
  x[3] = x[25];
  x[4] = x[26];
  x[6] = x[27];
  x[5] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c5b60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog19createEquDecExLine3EPKcS1_S1_S1_S1_S1_ii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  goto L_35b888;
L_35aec0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[22] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35ad9c;
L_35aecc:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35aed4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35adb4;
L_35aee0:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35aee8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[25] = (uint64_t)t; }
L_35aeec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[26] = (uint64_t)t; }
  if (x[26] != 0) goto L_35af18;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[8]), &t, 8); }
L_35af18:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  x[26] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[27] = (uint64_t)t; }
  if (x[27] != 0) goto L_35af54;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[27] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[8]), &t, 8); }
L_35af54:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f1d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14getArmorDefendEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (200);
  x[1] = x[29] + (-120);
  x[20] = sp + (200);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[28] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  x[27] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  if (x[28] != 0) goto L_35afbc;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[28] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(x[8]), &t, 8); }
L_35afbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f254UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager19getArmorDefendTrustEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (176);
  x[1] = x[29] + (-120);
  x[20] = sp + (176);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[14] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  x[13] = sp + (272);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[20] = (uint64_t)t; }
  x[13] = x[13] | 0x1ULL;
  x[28] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[21] = (fz) ? (uint64_t)x[13] : (uint64_t)(x[12]);
  if (x[20] != 0) goto L_35b03c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[8]), &t, 8); }
L_35b03c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (16))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  x[1] = x[22];
  x[2] = x[24];
  x[3] = x[25];
  x[4] = x[26];
  x[6] = x[27];
  x[7] = x[28];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp), &t, 8); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c54b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16)); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog19createEquArmExLine3EPKcS1_S1_S1_S1_S1_S1_S1_ii
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35b090;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35b090:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35b0a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35b0a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  goto L_35baf8;
L_35b0b4:;
  x[0] = sp + (248);
  x[2] = (uint32_t)(0x5ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e7b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
L_35b0c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (232))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (232))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (216))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (216))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (200))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (200))) + 8), &t, 8); }
  if (x[20] != 0) goto L_35b0f0;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_35b0f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (176);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[23] = (uint64_t)t; }
  x[20] = sp + (320);
  x[9] = x[25] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[21] = x[23] + (64);
  x[8] = x[25] + (64);
  x[0] = x[20] + (128);
  x[22] = x[20] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (336))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (320))), &t, 16); }
  x[1] = x[22];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (96))), &t, 8); }
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[11] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(x[21]);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[23] + (24);
  x[11] = x[11] + (16);
  x[10] = x[23] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[20] + (32);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (592))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (584))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (448))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (336))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (88))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (440))), &t, 4); }
  x[1] = sp + (176);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35b1d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35b1d4:;
  x[21] = (uint32_t)(0x5ULL);
  goto L_35b1e8;
L_35b1dc:;
  x[0] = sp + (224);
  x[1] = sp + (200);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_35b1e8:;
  x[0] = sp + (320);
  x[1] = sp + (200);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[21]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_35b2ac;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (232))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (232))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35b1dc;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35b240;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (200))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[23]), &t, 16); }
  goto L_35b2a0;
L_35b240:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[22] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35c070;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35b26c;
  x[8] = (uint32_t)((uint32_t)x[22] << 1);
  x[20] = x[23];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  x[20] = x[20] + (1);
  if (x[22] != 0) goto L_35b28c;
  goto L_35b29c;
L_35b26c:;
  x[8] = x[22] + (16);
  x[25] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[25];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[25] | 0x1ULL;
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((x[23] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[23] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
L_35b28c:;
  x[0] = x[20];
  x[1] = x[24];
  x[2] = x[22];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_35b29c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (x[22] << 0))), &t, 1); }
L_35b2a0:;
  x[8] = x[23] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (232))), &t, 8); }
  goto L_35b1e8;
L_35b2ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[9] = 0xaaaaaaaaaaaaaaaaULL;
  x[8] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = (x[9] & ~0xffffULL) | 0xaaabULL;
  x[20] = x[8] * x[9];
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35b3e0;
  x[21] = x[20] + (-3);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_35b304;
L_35b2dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (176))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (184))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (184))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (232))), &t, 8); }
L_35b2fc:;
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[21] = (uint64_t)r; }
  if (fc) goto L_35b340;
L_35b304:;
  x[0] = sp + (176);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (232))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (232))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_35b2dc;
  x[0] = sp + (224);
  x[1] = sp + (176);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35b2fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[21] = (uint64_t)r; }
  if (!fc) goto L_35b304;
L_35b340:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35b3e0;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x4e20ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c0bc;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35bbd0;
  x[24] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35bbdc;
L_35b3cc:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35bbe4;
  x[22] = x[9] + (1);
  goto L_35bbe8;
L_35b3e0:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x4e20ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c09c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35b490;
  x[25] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35b49c;
L_35b464:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_35b4a4;
  x[22] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35b4b0;
L_35b47c:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35b4b8;
  x[24] = x[9] + (1);
  goto L_35b4bc;
L_35b490:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[25] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35b464;
L_35b49c:;
  x[0] = sp + (224);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35b4a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[22] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35b47c;
L_35b4b0:;
  x[0] = sp + (224);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35b4b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[24] = (uint64_t)t; }
L_35b4bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[26] = (uint64_t)t; }
  if (x[26] != 0) goto L_35b4e8;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[8]), &t, 8); }
L_35b4e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  x[26] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[27] = (uint64_t)t; }
  if (x[27] != 0) goto L_35b524;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[27] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[8]), &t, 8); }
L_35b524:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f1b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getWeaponAttackEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (176);
  x[1] = x[29] + (-120);
  x[20] = sp + (176);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[28] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  x[23] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  if (x[28] != 0) goto L_35b58c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[28] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(x[8]), &t, 8); }
L_35b58c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f1e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager17getWpnAttackTrustEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (152);
  x[1] = x[29] + (-120);
  x[20] = sp + (152);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[11] = (uint64_t)t; }
  x[12] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[28] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[10]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c0a4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35b628;
  x[21] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35b634;
L_35b5f8:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_35b63c;
  x[27] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35b648;
L_35b610:;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35b650;
  x[22] = x[9] + (1);
  goto L_35b654;
L_35b628:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[21] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35b5f8;
L_35b634:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35b63c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[27] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35b610;
L_35b648:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35b650:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[22] = (uint64_t)t; }
L_35b654:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_35b680;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[8]), &t, 8); }
L_35b680:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f21cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14getWpnHitTrustEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (128);
  x[1] = x[29] + (-120);
  x[20] = sp + (128);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (128))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[14] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  x[13] = sp + (248);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[20] = (uint64_t)t; }
  x[24] = x[25];
  x[13] = x[13] | 0x1ULL;
  x[25] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[28] = x[26];
  x[26] = (fz) ? (uint64_t)x[13] : (uint64_t)(x[12]);
  if (x[20] != 0) goto L_35b70c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[8]), &t, 8); }
L_35b70c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[7] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[1] = x[24];
  x[4] = x[28];
  x[6] = x[23];
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp), &t, 8); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c4c58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(uint64_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48)); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog19createEquWepExLine3EPKcS1_S1_S1_S1_S1_S1_S1_S1_S1_S1_S1_ii
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (128))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35b788;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35b798;
L_35b764:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35b774;
L_35b76c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35b774:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  goto L_35beac;
L_35b788:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35b764;
L_35b798:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35b76c;
  goto L_35b774;
L_35b7ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[22] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35a930;
L_35b7b8:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35b7c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[24] = (uint64_t)t; }
L_35b7c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[25] = (uint64_t)t; }
  if (x[25] != 0) goto L_35b7f0;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[8]), &t, 8); }
L_35b7f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[10] = (uint64_t)t; }
  x[25] = x[0];
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[27] = (uint64_t)t; }
  x[10] = sp + (272);
  x[10] = x[10] | 0x1ULL;
  x[26] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  if (x[27] != 0) goto L_35b844;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[27] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[8]), &t, 8); }
L_35b844:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  x[7] = (uint32_t)((uint32_t)x[0]);
  x[6] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  x[1] = x[22];
  x[2] = x[24];
  x[3] = x[25];
  x[5] = x[26];
  x[4] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c5e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog19createEquDecExLine2EPKcS1_S1_S1_S1_ii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
L_35b888:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (408))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (336))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (344))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_35b8cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (424))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35b8cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35b8fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35b8fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35bbc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35bbb4;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35b930;
L_35b91c:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35bbac;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35b91c;
L_35b930:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35b91c;
L_35b93c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35ad04;
L_35b948:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35b950:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[25] = (uint64_t)t; }
  if (x[25] != 0) goto L_35b978;
L_35b95c:;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[8]), &t, 8); }
L_35b978:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[21] = (uint64_t)t; }
  x[25] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[26] = (uint64_t)t; }
  if (x[26] != 0) goto L_35b9ac;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[21]), &t, 8); }
L_35b9ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f1d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14getArmorDefendEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (200);
  x[1] = x[29] + (-120);
  x[20] = sp + (200);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[27] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[26] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  if (x[27] != 0) goto L_35ba04;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[27] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[21]), &t, 8); }
L_35ba04:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f254UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager19getArmorDefendTrustEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (176);
  x[1] = x[29] + (-120);
  x[20] = sp + (176);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (88))), &t, 8); }
  x[26] = x[25];
  x[25] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[22] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  x[13] = sp + (272);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = x[13] | 0x1ULL;
  x[27] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[28] = (fz) ? (uint64_t)x[13] : (uint64_t)(x[12]);
  if (x[22] != 0) goto L_35ba88;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[8]), &t, 8); }
L_35ba88:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[5] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  x[1] = x[24];
  x[2] = x[25];
  x[3] = x[26];
  x[6] = x[27];
  x[7] = x[28];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c580cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog19createEquArmExLine2EPKcS1_S1_S1_S1_S1_S1_ii
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35bad8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35bad8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35bae8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35bae8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
L_35baf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (408))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (336))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (344))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_35bb3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (424))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35bb3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[0] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35bb6c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35bb6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35bbc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35bbb4;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35bba0;
L_35bb8c:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35bbac;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35bb8c;
L_35bba0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35bb8c;
L_35bbac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[0] = (uint64_t)t; }
  goto L_35bbb8;
L_35bbb4:;
  x[0] = x[19];
L_35bbb8:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (256))), &t, 8); }
  lift_delete((void *)x[0]);
L_35bbc0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35bfd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  goto L_35bfd4;
L_35bbd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35b3cc;
L_35bbdc:;
  x[0] = sp + (224);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35bbe4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[22] = (uint64_t)t; }
L_35bbe8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[25] = (uint64_t)t; }
  if (x[25] != 0) goto L_35bc14;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[8]), &t, 8); }
L_35bc14:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  x[25] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[26] = (uint64_t)t; }
  if (x[26] != 0) goto L_35bc50;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[8]), &t, 8); }
L_35bc50:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f1b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getWeaponAttackEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (176);
  x[1] = x[29] + (-120);
  x[20] = sp + (176);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[27] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  x[28] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  if (x[27] != 0) goto L_35bcb8;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[27] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[8]), &t, 8); }
L_35bcb8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f1e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager17getWpnAttackTrustEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (152);
  x[1] = x[29] + (-120);
  x[20] = sp + (152);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[11] = (uint64_t)t; }
  x[12] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[20] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[10]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35c0c4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35bd54;
  x[26] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35bd60;
L_35bd24:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_35bd68;
  x[27] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35bd74;
L_35bd3c:;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (80))), &t, 8); }
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35bd7c;
  x[21] = x[9] + (1);
  goto L_35bd80;
L_35bd54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[26] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35bd24;
L_35bd60:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35bd68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[27] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35bd3c;
L_35bd74:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35bd7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[21] = (uint64_t)t; }
L_35bd80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[23] = (uint64_t)t; }
  if (x[23] != 0) goto L_35bdac;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[23] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[8]), &t, 8); }
L_35bdac:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f21cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14getWpnHitTrustEs
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d4a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_35d4a0
  x[0] = sp + (128);
  x[1] = x[29] + (-120);
  x[23] = sp + (128);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (128))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[14] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  x[13] = sp + (248);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[23] = (uint64_t)t; }
  x[26] = x[24];
  x[13] = x[13] | 0x1ULL;
  x[24] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[22] = x[25];
  x[25] = (fz) ? (uint64_t)x[13] : (uint64_t)(x[12]);
  if (x[23] != 0) goto L_35be38;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[23] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[8]), &t, 8); }
L_35be38:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[1] = (uint64_t)t; }
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[1] = x[26];
  x[3] = x[22];
  x[5] = x[28];
  x[6] = x[20];
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp) + 8), &t, 8); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c508cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog19createEquWepExLine2EPKcS1_S1_S1_S1_S1_S1_S1_S1_S1_S1_ii
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (128))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35c02c;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35c03c;
L_35be8c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35be9c;
L_35be94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35be9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
L_35beac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (408))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (336))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (344))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_35bef0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (424))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35bef0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[0] = (uint64_t)t; }
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35bf20;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35bf20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (224))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35bf74;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35bf68;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35bf54;
L_35bf40:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35bf60;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35bf40;
L_35bf54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35bf40;
L_35bf60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (224))), 8); x[0] = (uint64_t)t; }
  goto L_35bf6c;
L_35bf68:;
  x[0] = x[19];
L_35bf6c:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (232))), &t, 8); }
  lift_delete((void *)x[0]);
L_35bf74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35bf84;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35bf84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (272))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35bfd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (280))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35bfcc;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35bfb8;
L_35bfa4:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35bfc4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35bfa4;
L_35bfb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35bfa4;
L_35bfc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (272))), 8); x[0] = (uint64_t)t; }
  goto L_35bfd0;
L_35bfcc:;
  x[0] = x[19];
L_35bfd0:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (280))), &t, 8); }
L_35bfd4:;
  lift_delete((void *)x[0]);
L_35bfd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (128))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (77))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (296))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35bff8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (312))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35bff8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_35c078;
  sp = sp + (640);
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
L_35c02c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35be8c;
L_35c03c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35be94;
  goto L_35be9c;
L_35c050:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_35c058:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_35c060:;
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_35c068:;
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_35c070:;
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_35c078:;
  abort();
L_35c07c:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c084:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c08c:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c094:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c09c:;
  x[0] = sp + (224);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c0a4:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c0ac:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c0b4:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c0bc:;
  x[0] = sp + (224);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35c0c4:;
  x[0] = sp + (272);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
  goto L_35c2d0;
L_35c2d0:;
  x[24] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35c5d0;
  goto L_35c5e0;
L_35c33c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (224))), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_35c7dc;
  goto L_35c828;
L_35c5d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35c5e0;
L_35c5e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35c69c;
  goto L_35c760;
L_35c69c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35c760;
L_35c760:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (408))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (336))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (320))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (448))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (344))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_35c7a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (424))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35c7a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (344))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[0] = (uint64_t)t; }
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35c33c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (224))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35c828;
L_35c7dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35c81c;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35c808;
L_35c7f4:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35c814;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35c7f4;
L_35c808:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35c7f4;
L_35c814:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (224))), 8); x[0] = (uint64_t)t; }
  goto L_35c820;
L_35c81c:;
  x[0] = x[19];
L_35c820:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (232))), &t, 8); }
  lift_delete((void *)x[0]);
L_35c828:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35cb58;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (272))), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_35cb60;
  goto L_35cba4;
L_35cb58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (272))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35cba4;
L_35cb60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (280))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35cbc4;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35cb8c;
L_35cb78:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35cb98;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35cb78;
L_35cb8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35cb78;
L_35cb98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (272))), 8); x[0] = (uint64_t)t; }
L_35cb9c:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (280))), &t, 8); }
  lift_delete((void *)x[0]);
L_35cba4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (296))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35cbb4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (312))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35cbb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326b38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBaseD2Ev
  x[0] = x[24];
  abort();
L_35cbc4:;
  x[0] = x[19];
  goto L_35cb9c;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3598e8(0x3598e8UL, (void *)&asm_3598e8);
