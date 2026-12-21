#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x89a688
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

static lift_x01 asm_89a688(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
  sp = sp + (-80);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[19] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (316))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (624))), 8); x[23] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89a7e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_89a900;
  if ((uint32_t)x[0] == 0) goto L_89a920;
L_89a6c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (44))), &t, 4); }
  x[1] = (uint32_t)(0x11ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (52))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (552))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (56))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[1] = (uint64_t)t; }
L_89a708:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89a7c8;
  x[26] = x[19] + (456);
  x[25] = (uint32_t)(0x0ULL);
  x[24] = (uint32_t)(0x76ULL);
L_89a720:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)(0x0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[22] = (uint64_t)t; }
  x[0] = (uint64_t)(((int64_t)((uint64_t)x[22] << 32)) >> 32) << 8;
  x[21] = x[2] + x[0];
  if ((uint32_t)x[1] == 0) goto L_89a748;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (x[0] << 0))), 4); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[1]);
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_89aa6c;
L_89a748:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89aa64;
  x[21] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[20] << 2);
L_89a758:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[2] = (uint64_t)t; }
  x[0] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89a798;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[2] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[2] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_89a798:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (552))), 4); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[21]), &t, 4); }
  x[21] = x[21] + (4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_89a758;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[1] = (uint64_t)t; }
L_89a7b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  x[26] = x[26] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89a720;
L_89a7c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[2] = (uint64_t)t; }
  if ((uint32_t)x[2] != 0) goto L_89aa0c;
  if ((uint32_t)x[1] != 0) goto L_89aa54;
  { uint64_t t = (uint64_t)(0x89b6c0ULL); memcpy((void *)((x[23] + (8))), &t, 8); }
  x[1] = 0x89b6c0ULL;
  goto L_89a820;
L_89a7e4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_89a7f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89aa20;
L_89a7f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x7dULL);
  x[0] = x[19];
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_89a810:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x89ae60ULL); memcpy((void *)((x[23] + (8))), &t, 8); }
  x[1] = 0x89ae60ULL;
L_89a820:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89a8d0;
  x[24] = x[19] + (456);
  x[20] = x[23] + (44);
  x[22] = (uint32_t)(0x0ULL);
  x[25] = (uint32_t)(0x32ULL);
L_89a838:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[26] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_89a854;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_89a894;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_89a8bc;
L_89a854:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (20))), 4); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_89a944;
  x[21] = x[23] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[21] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 8); x[1] = (uint64_t)t; }
  if (x[1] == 0) goto L_89a96c;
L_89a86c:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (48))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[20]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 4); }
  if ((uint32_t)x[0] != 0) goto L_89a9ac;
L_89a88c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (568))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89a8b8;
L_89a894:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 4); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_89a9c0;
L_89a8a0:;
  x[21] = x[23] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[21] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (208))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_89a9e8;
L_89a8ac:;
  x[1] = (uint32_t)(0x0ULL);
  x[2] = 0x100ULL;
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
L_89a8b8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
L_89a8bc:;
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  x[24] = x[24] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[20] + (4);
  if ((!fz && fn == fv)) goto L_89a838;
L_89a8d0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (372))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xfffffffffffffff0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[23] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (76))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_89a900:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89a6c0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (568))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89a6c0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89a6c0;
L_89a920:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (552))), 4); x[2] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89a938;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89a6c0;
L_89a938:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89a708;
  goto L_89a6c0;
L_89a944:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[1] + (44))), &t, 4); }
  x[21] = x[23] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[21] << 3);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[1] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 8); x[1] = (uint64_t)t; }
  if (x[1] != 0) goto L_89a86c;
L_89a96c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = 0x40ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (80))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (48))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[20]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 4); }
  if ((uint32_t)x[0] == 0) goto L_89a88c;
L_89a9ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89a8b8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 4); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_89a8a0;
L_89a9c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[1] + (44))), &t, 4); }
  x[21] = x[23] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[21] << 3);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[1] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (208))), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_89a8ac;
L_89a9e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = 0x100ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[21] + (208))), &t, 8); }
  goto L_89a8ac;
L_89aa0c:;
  if ((uint32_t)x[1] != 0) goto L_89aa44;
  { uint64_t t = (uint64_t)(0x89b3f8ULL); memcpy((void *)((x[23] + (8))), &t, 8); }
  x[1] = 0x89b3f8ULL;
  goto L_89a820;
L_89aa20:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (552))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_89a7f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89a810;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (568))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89a7f4;
  goto L_89a810;
L_89aa44:;
  { uint64_t t = (uint64_t)(0x89b1f0ULL); memcpy((void *)((x[23] + (8))), &t, 8); }
  x[1] = 0x89b1f0ULL;
  goto L_89a820;
L_89aa54:;
  { uint64_t t = (uint64_t)(0x89b4b0ULL); memcpy((void *)((x[23] + (8))), &t, 8); }
  x[1] = 0x89b4b0ULL;
  goto L_89a820;
L_89aa64:;
  x[1] = (uint32_t)((uint32_t)x[20]);
  goto L_89a7b4;
L_89aa6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[2] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[2] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[20] = (uint64_t)t; }
  goto L_89a748;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void FUN_0099a688(long *param_1) LIFT_C_LABEL("FUN_0099a688");
void FUN_0099a688(long *param_1)
{
  asm_89a688((uint64_t)(uintptr_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_89a688(0x89a688UL, (void *)&asm_89a688);
