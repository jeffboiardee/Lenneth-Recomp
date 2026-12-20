#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN16CBattleMenuMagic21UpdateMagicItemSelectEv @ 0x34e384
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

static lift_x01 asm_34e384(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[28] = (uint64_t)t; }
  x[19] = x[0];
  if (x[8] == 0) goto L_34e520;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (56))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_34ea2c;
L_34e3c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_34ea2c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b11cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow11GetTopIndexEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (24))), &t, 8); }
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10GetDispMaxEv
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (20))), &t, 4); }
  if ((fn != fv)) goto L_34e8e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  x[20] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[27] = (uint64_t)t; }
  x[24] = (uint32_t)(0ULL);
  x[23] = (uint32_t)((uint32_t)x[8]);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  goto L_34e450;
L_34e41c:;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e38f8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e38fbUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
L_34e440:;
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  x[20] = x[20] + (1);
  if (fz) goto L_34e8e4;
L_34e450:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (56))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[28] + (52))), 4); x[22] = (uint64_t)(int64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[24]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 2))), 4); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b130UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow7GetSSAEEi
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[0];
  if ((fn == fv)) goto L_34e41c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_34e72c;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_34e7a4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[28] = (uint64_t)t; }
  if (x[28] != 0) goto L_34e4a4;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[28] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(x[26]), &t, 8); }
L_34e4a4:;
  x[0] = x[28];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getMagicNameEi
  x[3] = x[0];
  x[0] = x[22];
  x[1] = (uint32_t)(0ULL);
  x[2] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[28] = (uint64_t)t; }
  if (x[28] != 0) goto L_34e4e0;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[28] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(x[27]), &t, 8); }
L_34e4e0:;
  x[0] = x[28];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3237bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15IsMagicRangeAllEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2640UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x8ULL);
  x[8] = (!fz) ? (uint64_t)x[8] : (uint64_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[28] = (uint64_t)t; }
  goto L_34e440;
L_34e520:;
  v[0] = ((u128)0xffffffffffffffffULL << 64) | (u128)0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (156))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (52))), 4); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x468ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x21cULL);
  x[2] = (uint32_t)(0x56ULL);
  x[3] = (uint32_t)(0x488ULL);
  x[4] = (uint32_t)(0x1e6ULL);
  x[5] = (uint32_t)(0x271aULL);
  x[6] = (uint32_t)(0x30ULL);
  x[7] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ac94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindowC1Eiiiiiiii
  x[21] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[19] + (120))), &t, 8); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8e38a3UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0x8c7641UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x8c7649UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8dd450UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0x8e38b4UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x8e38bbUL);
L_34e598:;
  x[1] = (uint32_t)(0x3ULL);
  x[5] = (uint32_t)(0x14ULL);
  x[0] = x[25];
  x[2] = x[22];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b15cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow14CreateSSAEListEiPKciii
  x[1] = x[23];
  x[2] = (uint32_t)(0ULL);
  x[25] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  x[0] = x[25];
  x[1] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  x[0] = x[25];
  x[1] = x[26];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  x[0] = x[25];
  x[1] = x[27];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  x[0] = x[25];
  x[1] = x[28];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  x[0] = x[25];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  x[1] = (uint32_t)(0xfffffffffffffeefULL);
  x[2] = (uint32_t)(0xffffffffffffffe1ULL);
  x[3] = (uint32_t)(0x111ULL);
  x[4] = (uint32_t)(0x1fULL);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9BindTouchEiiii
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (5))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (6))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[25] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34e598;
  x[1] = (uint32_t)(0xb4ULL);
  x[2] = (uint32_t)(0xffffffffffffffe8ULL);
  x[3] = (uint32_t)(0x3ULL);
  x[0] = x[25];
  x[5] = 0ULL;
  x[4] = (uint64_t)&LIFT_DATA_AT(0x8e38c6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8ca9d5UL);
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (136))), &t, 8); }
  x[21] = (uint64_t)&LIFT_DATA_AT(0x8ca9d5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x200ULL);
  x[2] = (uint32_t)(0xffffffffffffffe8ULL);
  x[3] = (uint32_t)(0x3ULL);
  x[5] = 0ULL;
  x[4] = (uint64_t)&LIFT_DATA_AT(0x8e38d6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (144))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x136ULL);
  x[2] = (uint32_t)(0xfffffffffffffffcULL);
  x[3] = (uint32_t)(0x3ULL);
  x[5] = 0ULL;
  x[4] = (uint64_t)&LIFT_DATA_AT(0x8e38e6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (144))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34aeacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow4InitEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (56))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_34e3c0;
  goto L_34ea2c;
L_34e72c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_34e770;
  x[0] = (uint32_t)(0xa0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x352e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuBattleItemPropC1Ev
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[19] + (200))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_34e768;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (80))), &t, 4); }
L_34e768:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (76))), &t, 1); }
L_34e770:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (160))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (152))), &t, 4); }
  if (!fz) goto L_34e86c;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34e798;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (156))), &t, 4); }
L_34e798:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b4bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow5CloseEv
  goto L_34e8cc;
L_34e7a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[24]);
  if (x[0] == 0) goto L_34e7d0;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
L_34e7d0:;
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  x[1] = (uint32_t)(0x4ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  x[0] = (uint32_t)(0x78ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (160))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (152))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (216))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (212))), &t, 4); }
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35ccc8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN23CMenuBattleSpellExplainC1Ei
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[19] + (192))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_34e838;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (80))), &t, 4); }
L_34e838:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_34e84c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
L_34e84c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_34e8e4;
  x[2] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3530b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuBattleItemProp11SetItemCodeEii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_34e8ec;
  goto L_34e974;
L_34e86c:;
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  x[1] = (uint32_t)(0x4ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (212))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34e8bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_34e8bc;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
L_34e8bc:;
  x[0] = (uint32_t)(0x2ULL);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (216))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (212))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
L_34e8cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3530b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuBattleItemProp11SetItemCodeEii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (24))), &t, 4); }
L_34e8e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_34e974;
L_34e8ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (212))), 4); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b11cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow11GetTopIndexEv
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_34e94c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (212))), 4); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b11cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow11GetTopIndexEv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_34e94c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_34e974;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (224))), &t, 1); }
  goto L_34e974;
L_34e94c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (224))), &t, 1); }
L_34e974:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_34e998;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34ea2c;
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (156))), &t, 4); }
  goto L_34ea30;
L_34e998:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b7bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CBackButton7IsClickEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_34e9d8;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b4bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow5CloseEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_34e9cc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35594cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuBattleItemProp8CloseAllEv
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (216))), &t, 8); }
L_34e9cc:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (160))), &t, 4); }
  goto L_34ea30;
L_34e9d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34ea2c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (156))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b4bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow5CloseEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_34ea14;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (216))), &t, 8); }
L_34ea14:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (20))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f55f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20UpdateMagicUseEnablei
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[0] = (uint32_t)(0x1ULL);
  goto L_34ea30;
L_34ea2c:;
  x[0] = (uint32_t)(0ULL);
L_34ea30:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_34e384(0x34e384UL, (void *)&asm_34e384);
