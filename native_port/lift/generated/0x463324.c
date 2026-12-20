#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN19CampDataBaseManager14getAllAfterExpEi @ 0x363324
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

static lift_x01 asm_363324(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-448);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (416))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (432))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (432))) + 8), &t, 8); }
  x[29] = sp + (432);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d50UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[1]);
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (352))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (352))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (320))) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (320))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (288))) + 0), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (288))) + 16), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (256))) + 0), 16); v[16] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (256))) + 16), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (224))) + 0), 16); v[18] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (224))) + 16), 16); v[17] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (192))) + 0), 16); v[20] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (192))) + 16), 16); v[19] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (160))) + 0), 16); v[22] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (160))) + 16), 16); v[21] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 0), 16); v[24] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 16), 16); v[23] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (96))) + 0), 16); v[26] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (96))) + 16), 16); v[25] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (64))) + 0), 16); v[28] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (64))) + 16), 16); v[27] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (32))) + 0), 16); v[29] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (32))) + 16), 16); v[30] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[31] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (384))), 4); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (388))), 4); x[22] = (uint64_t)t; }
  if (x[20] != 0) goto L_363404;
  x[0] = (uint32_t)(0xa68ULL);
  { u128 t = (u128)(v[31]); memcpy((void *)((sp) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp) + 16), &t, 16); }
  { u128 t = (u128)(v[30]); memcpy((void *)(((sp + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[29]); memcpy((void *)(((sp + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[28]); memcpy((void *)(((sp + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[27]); memcpy((void *)(((sp + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[26]); memcpy((void *)(((sp + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[25]); memcpy((void *)(((sp + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[24]); memcpy((void *)(((sp + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[23]); memcpy((void *)(((sp + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[22]); memcpy((void *)(((sp + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[21]); memcpy((void *)(((sp + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[20]); memcpy((void *)(((sp + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[19]); memcpy((void *)(((sp + (192))) + 16), &t, 16); }
  { u128 t = (u128)(v[18]); memcpy((void *)(((x[29] + (-208))) + 0), &t, 16); }
  { u128 t = (u128)(v[17]); memcpy((void *)(((x[29] + (-208))) + 16), &t, 16); }
  { u128 t = (u128)(v[16]); memcpy((void *)(((x[29] + (-176))) + 0), &t, 16); }
  { u128 t = (u128)(v[7]); memcpy((void *)(((x[29] + (-176))) + 16), &t, 16); }
  { u128 t = (u128)(v[6]); memcpy((void *)(((x[29] + (-144))) + 0), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)(((x[29] + (-144))) + 16), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[29] + (-112))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[29] + (-112))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[29] + (-80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[29] + (-80))) + 16), &t, 16); }
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-80))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-80))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-112))) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-112))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-144))) + 0), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-144))) + 16), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-176))) + 0), 16); v[16] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-176))) + 16), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-208))) + 0), 16); v[18] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[29] + (-208))) + 16), 16); v[17] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 16); v[20] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (192))) + 16), 16); v[19] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 16); v[22] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (160))) + 16), 16); v[21] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 16); v[24] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (128))) + 16), 16); v[23] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 16); v[26] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (96))) + 16), 16); v[25] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 16); v[28] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (64))) + 16), 16); v[27] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 16); v[30] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (32))) + 16), 16); v[29] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp) + 0), 16); v[31] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_363404:;
  v[0] = lift_vi(0, v[31], v[0], 32, 4);
  v[0] = lift_vi(0, v[29], v[0], 32, 4);
  v[0] = lift_vi(0, v[30], v[0], 32, 4);
  v[0] = lift_vi(0, v[28], v[0], 32, 4);
  v[0] = lift_vi(0, v[27], v[0], 32, 4);
  v[0] = lift_vi(0, v[26], v[0], 32, 4);
  v[0] = lift_vi(0, v[25], v[0], 32, 4);
  v[0] = lift_vi(0, v[24], v[0], 32, 4);
  v[0] = lift_vi(0, v[23], v[0], 32, 4);
  v[0] = lift_vi(0, v[22], v[0], 32, 4);
  v[0] = lift_vi(0, v[21], v[0], 32, 4);
  v[0] = lift_vi(0, v[20], v[0], 32, 4);
  v[0] = lift_vi(0, v[19], v[0], 32, 4);
  v[0] = lift_vi(0, v[18], v[0], 32, 4);
  v[0] = lift_vi(0, v[17], v[0], 32, 4);
  v[0] = lift_vi(0, v[16], v[0], 32, 4);
  v[0] = lift_vi(0, v[7], v[0], 32, 4);
  v[0] = lift_vi(0, v[6], v[0], 32, 4);
  v[0] = lift_vi(0, v[5], v[0], 32, 4);
  v[0] = lift_vi(0, v[4], v[0], 32, 4);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[8] = (uint64_t)t; }
  v[0] = lift_vi(0, v[3], v[0], 32, 4);
  v[0] = lift_vi(0, v[2], v[0], 32, 4);
  v[0] = lift_vi(0, v[1], v[0], 32, 4);
  x[9] = (uint32_t)(0xecULL);
  { uint64_t t = 0; for (int i = 0; i < 4; ++i) t += (uint64_t)((v[0] >> (32 * i)) & 0xffffffffULL); v[0] = (u128)(t & 0xffffffffULL); }
  x[8] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[19] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-220))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  sp = sp + (448);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_363324(0x363324UL, (void *)&asm_363324);
