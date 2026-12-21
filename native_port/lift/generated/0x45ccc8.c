#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *); void lift_ndk_ios_base_init(uint64_t, uint64_t);
// _ZN23CMenuBattleSpellExplainC1Ei @ 0x35ccc8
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

static lift_x01 asm_35ccc8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-496);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (416))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (432))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (432))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (448))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (448))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (464))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (464))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (480))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (480))) + 8), &t, 8); }
  x[29] = sp + (480);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dd340UL)), 16); v[0] = (u128)t; }
  x[20] = (uint32_t)((uint32_t)x[1]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  x[8] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (80))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (78))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5e20UL)), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (76))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (84))), &t, 16); }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x3eULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (100))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e3d0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326e4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase11setNameMenuEPKc
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (112))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_35cd7c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 4); x[20] = (uint64_t)t; }
L_35cd7c:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager19getMagicExplanationEi
  x[1] = x[0];
  x[0] = sp + (24);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0a50UL)), 8); x[8] = (uint64_t)t; }
  x[21] = sp + (96);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[0] = x[21] + (128);
  x[9] = x[8] + (64);
  x[8] = x[8] + (24);
  x[23] = x[28] + (64);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[8];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (224))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (112))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (96))), &t, 16); }
  x[1] = x[22];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (16))), &t, 8); }
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  v[0] = (u128)(uint64_t)(x[23]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (368))), &t, 4); }
  x[8] = x[11] + (16);
  x[21] = x[21] + (32);
  x[9] = x[28] + (24);
  x[10] = x[28] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[8] << 64);
  x[0] = x[21];
  x[24] = sp + (96);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (360))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (224))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (112))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (136))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x18ULL);
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (120))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (216))), &t, 4); }
  x[1] = sp + (24);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (24))), 1); x[8] = (uint64_t)t; }
  x[20] = x[25];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35ce74;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35ce74:;
  x[27] = (uint32_t)(0x5ULL);
  goto L_35ce88;
L_35ce7c:;
  x[0] = sp + (72);
  x[1] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_35ce88:;
  x[0] = sp + (96);
  x[1] = sp + (48);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[27]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_35cf4c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35ce7c;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_35cee0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (48))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  goto L_35cf40;
L_35cee0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35d1f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35cf0c;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[25] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[23] != 0) goto L_35cf2c;
  goto L_35cf3c;
L_35cf0c:;
  x[8] = x[23] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_35cf2c:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[23];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_35cf3c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[23] << 0))), &t, 1); }
L_35cf40:;
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  goto L_35ce88;
L_35cf4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[9] = 0xaaaaaaaaaaaaaaaaULL;
  x[8] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = (x[9] & ~0xffffULL) | 0xaaabULL;
  x[8] = x[8] * x[9];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35cfe0;
  x[23] = x[8] + (-3);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_35cfa4;
L_35cf7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (24))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (80))), &t, 8); }
L_35cf9c:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (fc) goto L_35cfe0;
L_35cfa4:;
  x[0] = sp + (24);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_35cf7c;
  x[0] = sp + (72);
  x[1] = sp + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (24))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35cf9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (!fc) goto L_35cfa4;
L_35cfe0:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[22] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x2af8ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[23] = (uint64_t)t; }
  if (x[23] != 0) goto L_35d04c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[23] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[20]), &t, 8); }
L_35d04c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 4); x[1] = (uint64_t)t; }
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getMagicNameEi
  x[1] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_35d204;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35d0b8;
  x[2] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35d0c4;
L_35d08c:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_35d0cc;
  x[3] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_35d0d8;
L_35d0a4:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35d0e0;
  x[4] = x[9] + (1);
  goto L_35d0e4;
L_35d0b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35d08c;
L_35d0c4:;
  x[0] = sp + (72);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35d0cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_35d0a4;
L_35d0d8:;
  x[0] = sp + (72);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35d0e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[4] = (uint64_t)t; }
L_35d0e4:;
  x[5] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c2f8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog11createAbiExEPKcS1_S1_S1_i
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  x[8] = (uint32_t)(0x1ULL);
  x[9] = x[28] + (24);
  x[10] = x[28] + (64);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (116))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (77))), &t, 1); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (184))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[10] = (uint64_t)t; }
  x[9] = x[28] + (104);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (224))), &t, 8); }
  x[10] = x[10] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (120))), &t, 8); }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35d140;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35d140:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35d174;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35d174:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_35d1c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35d1bc;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35d1a8;
L_35d194:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_35d1b4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35d194;
L_35d1a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35d194;
L_35d1b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[0] = (uint64_t)t; }
  goto L_35d1c0;
L_35d1bc:;
  x[0] = x[19];
L_35d1c0:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (80))), &t, 8); }
  lift_delete((void *)x[0]);
L_35d1c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_35d20c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (464))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (464))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (496);
  return lift_x01{x[0], x[1]};
L_35d1f8:;
  x[0] = x[22];
  x[23] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_35d204:;
  x[0] = sp + (72);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_35d20c:;
  abort();
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (80))), &t, 8); }
  goto L_35d2fc;
L_35d290:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_35d36c;
  goto L_35d3b0;
L_35d2fc:;
  x[8] = x[28] + (24);
  x[9] = x[28] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (184))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[28] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (224))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (120))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_35d334;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35d334:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35d290;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_35d3b0;
L_35d36c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35d3c0;
  x[21] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_35d398;
L_35d384:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[21];
  if (fz) goto L_35d3a4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35d384;
L_35d398:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35d384;
L_35d3a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[0] = (uint64_t)t; }
L_35d3a8:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (80))), &t, 8); }
  lift_delete((void *)x[0]);
L_35d3b0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326b38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBaseD2Ev
  x[0] = x[22];
  abort();
L_35d3c0:;
  x[0] = x[20];
  goto L_35d3a8;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_35ccc8(0x35ccc8UL, (void *)&asm_35ccc8);
