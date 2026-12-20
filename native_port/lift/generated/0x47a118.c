#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN12CMenuCampGod12UpdateScreenEv @ 0x37a118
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

static lift_x01 asm_37a118(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-480);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (416))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (432))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (432))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (448))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (448))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (464))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (464))) + 8), &t, 8); }
  x[29] = sp + (464);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-112))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (104))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x364484UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14getTransferNumEv
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37b4b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_37b4b8
  x[0] = sp + (72);
  x[1] = x[29] + (-128);
  x[20] = sp + (72);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (72);
  x[2] = (uint32_t)(0x2ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e4460UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (72))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[0] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (8))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x364484UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14getTransferNumEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4c20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule9registPosEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b472cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule14resetScrollValEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule15resetButtonListEv
  x[8] = sp + (48);
  x[9] = sp + (96);
  x[8] = x[8] | 0x1ULL;
  x[22] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  x[28] = (uint32_t)(0ULL);
  x[20] = x[19] + (160);
  x[27] = x[19] + (168);
  x[10] = x[19] + (192);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  x[8] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (36))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  goto L_37a21c;
L_37a210:;
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_37a540;
L_37a21c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3620bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager16getPartyMemberIDEi
  x[24] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_37a24c;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << ((uint32_t)x[24] & 31));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x1000000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_37a210;
L_37a24c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[26] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9a4;
  x[8] = x[8] + (x[26] << 4);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[23] = x[26] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x43260000ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[9] = (uint32_t)(0x8000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x44120000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  x[9] = (uint32_t)(0x8000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x43ad0000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[8] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[28]));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x437b0000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[9] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[0] = v[8];
  v[1] = v[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d808UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaNameEi
  x[2] = x[0];
  x[0] = x[25];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (96);
  x[1] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[3] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37b4b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_37b4b8
  x[0] = sp + (48);
  x[1] = x[29] + (-128);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  x[2] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_37a380;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_37a380:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15GetHeroAptitudeEi
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37b4b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_37b4b8
  x[0] = sp + (96);
  x[1] = x[29] + (-128);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  x[2] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_37a3ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_37a3ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f40UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] << 1);
  x[9] = (uint32_t)((uint32_t)x[8] + (-2));
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 2))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 2))), 4); v[1] = (u128)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e2a06UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7f40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11SetOffsetUVEPKcff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9e4;
  x[8] = x[8] + (x[26] << 4);
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b48c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule9addButtonEPN8CSprSSBP10StInfoSSAEE
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 8), 8); x[9] = (uint64_t)t; }
  x[23] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[21];
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a9fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 3))), 8); x[0] = (uint64_t)t; }
  v[0] = v[8];
  v[1] = v[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37aa04;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 3))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b48c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule9addButtonEPN8CSprSSBP10StInfoSSAEE
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9] + 1));
  x[28] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[28] + 1) : (uint64_t)(uint32_t)x[28]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  goto L_37a210;
L_37a540:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[21] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_37a588;
  x[22] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[21];
  x[23] = (uint32_t)((uint32_t)x[21] + (1));
L_37a55c:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_37a93c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[23] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  if ((fc && !fz)) goto L_37a55c;
L_37a588:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f40UL)), 8); x[9] = (uint64_t)t; }
  x[8] = sp + (48);
  x[8] = x[8] | 0x1ULL;
  x[24] = 0xffffffffffffffebULL;
  x[25] = x[9] + (20);
  x[9] = sp + (96);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  x[8] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  goto L_37a5e8;
L_37a5b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9] + 1));
  x[28] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[21] + 1) : (uint64_t)(uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
L_37a5dc:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  x[25] = x[25] + (8);
  if (fc) goto L_37a878;
L_37a5e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[22] = x[24] + (24);
  x[8] = sp + (96);
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (313))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_37a5dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[26] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a944;
  x[8] = x[8] + (x[26] << 4);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a94c;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[28]);
  x[28] = x[26] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[9] = (uint32_t)(0x8000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x44120000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  x[9] = (uint32_t)(0x8000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x43ad0000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[8] = (uint32_t)(0x43260000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[21]));
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x437b0000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a954;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d808UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaNameEi
  x[2] = x[0];
  x[0] = x[23];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a95c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (96);
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[3] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37b4b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_37b4b8
  x[0] = sp + (48);
  x[1] = x[29] + (-128);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  x[2] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_37a738;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_37a738:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a964;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15GetHeroAptitudeEi
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37b4b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_37b4b8
  x[0] = sp + (96);
  x[1] = x[29] + (-128);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  x[2] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (96))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_37a7a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_37a7a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a96c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (-4))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (-4))) + 4), 4); v[1] = (u128)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e2a06UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7f40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11SetOffsetUVEPKcff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a974;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a97c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a984;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a98c;
  x[8] = x[8] + (x[26] << 4);
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a994;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b48c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule9addButtonEPN8CSprSSBP10StInfoSSAEE
  goto L_37a5b4;
L_37a878:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[22] = (uint32_t)((uint32_t)x[10]);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a8e0;
  x[21] = (uint32_t)((uint32_t)x[10] + (1));
L_37a898:;
  x[23] = x[22] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_37a99c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[21]);
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_37a898;
L_37a8e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule15addScrollMaxValEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4c2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule15attachRegistPosEv
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (72))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[19] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_37a908;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_37a908:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_37aa0c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (464))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (464))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (480);
  return lift_x01{x[0], x[1]};
L_37a93c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[0] = (uint64_t)t; }
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a944:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a94c:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a954:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a95c:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a964:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a96c:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a974:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a97c:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a984:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a98c:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a994:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a99c:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9a4:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9ac:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9b4:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9bc:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9c4:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9cc:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9d4:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9dc:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9e4:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9ec:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9f4:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37a9fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[0] = (uint64_t)t; }
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37aa04:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[0] = (uint64_t)t; }
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_37aa0c:;
  abort();
  goto L_37aa88;
L_37aa88:;
  x[19] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (72))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_37aa9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_37aa9c:;
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_37a118(0x37a118UL, (void *)&asm_37a118);
