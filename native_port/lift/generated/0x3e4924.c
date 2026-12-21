#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN8CSprSSBP10StInfoSSAE6ActionEv @ 0x2e4924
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

static lift_x01 asm_2e4924(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (56))), &t, 8); }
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f68UL)), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[20] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_2e4998;
  x[0] = (uint32_t)(0x74ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[0]), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (20))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (36))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (52))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (63))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
L_2e4998:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (16))), &t, 16); }
  x[26] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  if (x[0] != 0) goto L_2e49f8;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { u128 t = 0; memcpy(&t, (const void *)((x[26] + (832))), 16); v[0] = (u128)t; }
  x[8] = 0ULL;
  v[1] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[0]) + 16), &t, 16); }
L_2e49d4:;
  x[9] = x[0] + x[8];
  x[8] = x[8] + (20);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (96))), &t, 16); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (112))), &t, 2); }
  if (!fz) goto L_2e49d4;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (112))), &t, 1); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[25]), &t, 8); }
L_2e49f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12500))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x30f4ULL);
  x[27] = x[19] + x[10];
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0x14ULL);
  x[9] = x[0] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (112))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2e4a44;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[0] + x[8] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[2] = (u128)t; }
  v[2] = lift_vf(2, v[2], v[0], 2);
  goto L_2e4a48;
L_2e4a44:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[2] = (u128)t; }
L_2e4a48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (124))), 8); v[1] = (u128)t; }
  v[8] = (u128)(uint32_t)(v[2] >> (32 * 1));
  { u128 t = (u128)(v[2]); memcpy((void *)((sp + (16))), &t, 16); }
  { u128 e_ = (v[2] >> 0) & (u128)0xffffffffffffffffULL; v[2] = (v[2] & ~((u128)0xffffffffffffffffULL << 64)) | (e_ << 64); }  // mov
  { u128 e_ = (v[1] >> 0) & (u128)0xffffffffffffffffULL; v[0] = (v[0] & ~((u128)0xffffffffffffffffULL << 64)) | (e_ << 64); }  // mov
  v[0] = lift_vf(2, v[2], v[0], 4);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[27] + (20))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (12))), &t, 4); }
  if ((uint32_t)x[20] == 0) goto L_2e4e30;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_2e4a90;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_2e4a90;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2264))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2e4a90;
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ac3b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel8setAlphaEi
L_2e4a90:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (36))), &t, 4); }
  x[1] = sp + (44);
  x[2] = sp + (40);
  x[3] = sp + (36);
  x[0] = x[19];
  x[20] = sp + (36);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7dccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE5isHitEPiS1_S1_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); v[0] = (u128)t; }
  x[24] = (uint32_t)((uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee9a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor9IsReleaseEi
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee924UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor6IsTrigEi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[22] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee89cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor6IsPushEi
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4b1c;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[27]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12536))), 4); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0x1ULL);
  x[23] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12536))), &t, 4); }
  x[21] = (uint32_t)((uint32_t)x[21] | (uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_2e4b84;
  goto L_2e4b40;
L_2e4b1c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12536))), 4); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[0]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (12536))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  x[24] = (uint32_t)((uint32_t)x[24] | (uint32_t)x[8]);
  x[20] = (uint32_t)((uint32_t)x[20] | (uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_2e4b84;
L_2e4b40:;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { u128 t = 0; memcpy(&t, (const void *)((x[26] + (832))), 16); v[0] = (u128)t; }
  x[8] = 0ULL;
  v[1] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[0]) + 16), &t, 16); }
L_2e4b60:;
  x[9] = x[0] + x[8];
  x[8] = x[8] + (20);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (96))), &t, 16); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (112))), &t, 2); }
  if (!fz) goto L_2e4b60;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (112))), &t, 1); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[25]), &t, 8); }
L_2e4b84:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12500))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[0] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (113))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | ~(uint32_t)x[24]);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2e4c64;
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_2e4c84;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[19] + (24))), &t, 4); }
  if ((uint32_t)x[8] != 0) goto L_2e4db0;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 2); }
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_2e4be4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4be4;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (13))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (16))), &t, 1); }
L_2e4be4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4dac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_2e4dac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (43))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_2e4c04;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (42))), &t, 1); }
L_2e4c04:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (13))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4da4;
L_2e4c0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 31) & 1) != 0) goto L_2e4c34;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (196))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_2e4c34;
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (56))), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7398UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE12setAnimeInfoEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[1] = (uint64_t)t; }
L_2e4c34:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7398UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE12setAnimeInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (152))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (160))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (162))), &t, 2); }
  if ((uint32_t)x[9] != 0) goto L_2e4dac;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (13))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (42))), &t, 1); }
  goto L_2e4dac;
L_2e4c64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2e4cbc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_2e4cd4;
L_2e4c84:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_2e4cc4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2e4cbc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4cbc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 1); }
  if ((uint32_t)x[9] != 0) goto L_2e4cd4;
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12))), &t, 1); }
  goto L_2e4cd4;
L_2e4cbc:;
  x[8] = (uint32_t)(0x1ULL);
  goto L_2e4cd4;
L_2e4cc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4e30;
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 1); }
L_2e4cd4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (20))), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_2e4e30;
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2e4e30;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4d14;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_2e4e30;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (152))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (160))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (163))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (41))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_2e4e38;
  goto L_2e4d8c;
L_2e4d14:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[1] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (41))), &t, 2); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7398UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE12setAnimeInfoEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (148))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (160))), &t, 1); }
  x[9] = (uint32_t)(0x100ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (152))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (162))), &t, 2); }
  if (!fn) goto L_2e4d80;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4d7c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2e4d70;
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (156))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_2e4e38;
  goto L_2e4d8c;
L_2e4d70:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7398UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE12setAnimeInfoEi
  x[8] = (uint32_t)(0ULL);
L_2e4d7c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (160))), &t, 1); }
L_2e4d80:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (156))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_2e4e38;
L_2e4d8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2264))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2e4e38;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[0] = (u128)t; }
  v[1] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ac578UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel11setPositionEff
  goto L_2e4e38;
L_2e4da4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2e4c0c;
L_2e4dac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
L_2e4db0:;
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (14))), &t, 1); }
  if (!fz) goto L_2e4dd8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2e4dd8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_2e4dd8;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (15))), &t, 1); }
L_2e4dd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (124))), 4); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[3] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (20))), &t, 4); }
  v[1] = lift_vf(2, v[3], v[0], 2);
  v[0] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_2e4e30;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 4); v[2] = (u128)t; }
  v[3] = (u128)(uint32_t)(v[1] >> (32 * 1));
  v[2] = lift_fbits((lift_f32(v[8]) + lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_2e4e30;
  { u128 t = 0; memcpy(&t, (const void *)(sp), 16); v[3] = (u128)t; }
  { u128 e_ = (v[2] >> 0) & (u128)0xffffffffULL; v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | (e_ << 32); }  // mov
  v[3] = lift_vf1(0, v[3], 2);
  v[1] = lift_vf(3, v[3], v[1], 2);
  v[0] = lift_vf(0, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (12520))), &t, 8); }
L_2e4e30:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_2e4d8c;
L_2e4e38:;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); v[8] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CSprSSBP_StInfoSSAE_Action(StInfoSSAE *self)
{
  asm_2e4924((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_2e4924(0x2e4924UL, (void *)&asm_2e4924);
