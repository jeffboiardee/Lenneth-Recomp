#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// jinit_master_decompress @ 0x88a0a0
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

static lift_x01 asm_88a0a0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = 0x30ULL;
  x[29] = sp;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (32))), &t, 8); }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (576))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (296))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x889a64ULL); memcpy((void *)(x[21]), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0x889c28ULL); memcpy((void *)((x[21] + (8))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (16))), &t, 4); }
  x[0] = 0x889c28ULL;
  if (fz) goto L_88a118;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (44))), &t, 4); }
  x[1] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_88a118:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x889c64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jpeg_calc_output_dimensions
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = 0x500ULL;
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[20] = x[0];
  x[1] = (uint32_t)(0x0ULL);
  x[2] = 0x200ULL;
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[3] = x[20] + (512);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[19] + (440))), &t, 8); }
  x[0] = -x[3];
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[0] = (uint64_t)r; }
  if (fz) goto L_88aac4;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (512))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88ac20;
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (513))), &t, 1); }
  if (fz) goto L_88ac74;
  x[1] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (514))), &t, 1); }
  if (fz) goto L_88aca4;
  x[1] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (515))), &t, 1); }
  if (fz) goto L_88ac14;
  x[1] = (uint32_t)(0x4ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (516))), &t, 1); }
  if (fz) goto L_88ac98;
  x[1] = (uint32_t)(0x5ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (517))), &t, 1); }
  if (fz) goto L_88ac8c;
  x[1] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (518))), &t, 1); }
  if (fz) goto L_88ac80;
  x[1] = (uint32_t)(0x7ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (519))), &t, 1); }
  if (fz) goto L_88acb0;
  x[1] = (uint32_t)(0x8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (520))), &t, 1); }
  if (fz) goto L_88ac68;
  x[1] = (uint32_t)(0x9ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (521))), &t, 1); }
  if (fz) goto L_88ac5c;
  x[1] = (uint32_t)(0xaULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (522))), &t, 1); }
  if (fz) goto L_88ac50;
  x[1] = (uint32_t)(0xbULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (523))), &t, 1); }
  if (fz) goto L_88ac44;
  x[1] = (uint32_t)(0xcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (524))), &t, 1); }
  if (fz) goto L_88ac38;
  x[1] = (uint32_t)(0xdULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (525))), &t, 1); }
  if (!fz) goto L_88ac2c;
  x[1] = (uint32_t)(0xeULL);
  x[2] = (uint32_t)(0xf1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (526))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[0]);
L_88a248:;
  x[5] = (uint32_t)(0x100ULL);
  x[4] = (uint32_t)((uint32_t)x[0]);
  x[8] = (uint32_t)(0xfULL);
  x[0] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[0]);
  x[5] = (uint32_t)(0xf0ULL);
L_88a25c:;
  x[6] = 0x88acf0ULL;
  { uint64_t e = (uint32_t)((uint32_t)x[1]); v[0] = lift_vsplat(e, 4); }
  x[7] = 0x88ad70ULL;
  x[10] = 0x88ade0ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[4] = (u128)t; }
  x[6] = 0x88ad00ULL;
  x[4] = x[4] + (512);
  x[11] = 0x88ae10ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[3] = (u128)t; }
  x[6] = 0x88ad10ULL;
  x[4] = x[20] + x[4];
  x[12] = 0x88ae40ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[2] = (u128)t; }
  x[6] = 0x88ad20ULL;
  v[4] = lift_vi(0, v[0], v[4], 32, 4);
  x[9] = x[4] + (32);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[1] = (u128)t; }
  x[6] = 0x88ad30ULL;
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[6] = (u128)t; }
  x[6] = 0x88ad40ULL;
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  x[8] = 0x88b030ULL;
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[7] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[7] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[7]), 16); v[4] = (u128)t; }
  x[7] = 0x88ad80ULL;
  v[6] = lift_vi(0, v[0], v[6], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[3] = r; }
  { u128 r = (v[3] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[3] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[2] = (u128)t; }
  x[6] = 0x88ad50ULL;
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[7] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[16] = r; }
  { u128 r = (v[16] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[3] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[16] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[7]), 16); v[3] = (u128)t; }
  x[7] = 0x88ad90ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[5] = (u128)t; }
  x[6] = 0x88ad60ULL;
  v[4] = lift_vi(0, v[0], v[4], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[1] = (u128)t; }
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  x[6] = x[4];
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  v[5] = lift_vi(0, v[0], v[5], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[6] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[17] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[17] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[7]), 16); v[6] = (u128)t; }
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  x[7] = 0x88ada0ULL;
  { u128 t = (u128)(v[16]); memcpy((void *)(x[6]), &t, 16); }
  x[6] = x[6] + (16);
  { u128 t = 0; memcpy(&t, (const void *)(x[7]), 16); v[2] = (u128)t; }
  x[7] = 0x88adb0ULL;
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[5] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[7] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[7] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[7]), 16); v[5] = (u128)t; }
  x[7] = 0x88adc0ULL;
  v[6] = lift_vi(0, v[0], v[6], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[17] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[19] = r; }
  { u128 r = (v[19] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[7] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[19] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[17] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[17] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[7]), 16); v[1] = (u128)t; }
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[3] = (u128)t; }
  x[7] = 0x88add0ULL;
  v[5] = lift_vi(0, v[0], v[5], 32, 4);
  x[10] = 0x88adf0ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[7]), 16); v[4] = (u128)t; }
  { u128 t = (u128)(v[19]); memcpy((void *)(x[6]), &t, 16); }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[6] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[7] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[7] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[2] = (u128)t; }
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  x[10] = 0x88ae00ULL;
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[17] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[16] = r; }
  { u128 r = (v[16] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[7] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[16] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[11]), 16); v[6] = (u128)t; }
  x[11] = 0x88ae20ULL;
  v[4] = lift_vi(0, v[0], v[4], 32, 4);
  x[7] = x[4] + (48);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[5] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[18] = r; }
  { u128 r = (v[18] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[18] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[1] = (u128)t; }
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[11]), 16); v[5] = (u128)t; }
  x[11] = 0x88ae30ULL;
  x[6] = 0x88ae70ULL;
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[17] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[17] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[12]), 16); v[3] = (u128)t; }
  x[12] = 0x88ae50ULL;
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[18] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[7] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[17] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[7] = r; }
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[11]), 16); v[4] = (u128)t; }
  v[6] = lift_vi(0, v[0], v[6], 32, 4);
  x[10] = x[4] + (64);
  v[5] = lift_vi(0, v[0], v[5], 32, 4);
  x[11] = x[4] + (80);
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[18] = r; }
  { u128 r = (v[18] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[18] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[12]), 16); v[2] = (u128)t; }
  x[12] = 0x88ae60ULL;
  v[4] = lift_vi(0, v[0], v[4], 32, 4);
  { u128 t = (u128)(v[16]); memcpy((void *)(x[9]), &t, 16); }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[6] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[17] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[5] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[17] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[12]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[7]); memcpy((void *)(x[7]), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[7] = (u128)t; }
  x[6] = 0x88ae80ULL;
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[6] = r; }
  { u128 r = (v[6] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[6] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[18] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[5] = r; }
  { u128 r = (v[5] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[17] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[5] = r; }
  x[12] = 0x88b020ULL;
  x[9] = x[4] + (96);
  x[7] = x[4] + (112);
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 t = (u128)(v[5]); memcpy((void *)(x[10]), &t, 16); }
  x[10] = 0x88afa0ULL;
  v[7] = lift_vi(0, v[0], v[7], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[3] = r; }
  { u128 r = (v[3] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[3] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[6] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[1] = r; }
  { u128 r = (v[1] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[3] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[1] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[3] = (u128)t; }
  x[6] = 0x88ae90ULL;
  { u128 t = (u128)(v[1]); memcpy((void *)(x[11]), &t, 16); }
  x[11] = 0x88afe0ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[2] = (u128)t; }
  x[6] = 0x88aea0ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[1] = (u128)t; }
  x[6] = 0x88aeb0ULL;
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[17] = (u128)t; }
  x[6] = 0x88aec0ULL;
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[6] = (u128)t; }
  x[6] = 0x88aed0ULL;
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[7] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[19] = r; }
  { u128 r = (v[19] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[19] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[5] = (u128)t; }
  x[6] = 0x88aee0ULL;
  v[17] = lift_vi(0, v[0], v[17], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[4] = (u128)t; }
  x[6] = 0x88aef0ULL;
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[7] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[7] = r; }
  v[6] = lift_vi(0, v[0], v[6], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[16] = (u128)t; }
  x[6] = 0x88af00ULL;
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[19] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[18] = r; }
  { u128 r = (v[18] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[7] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[18] = r; }
  v[5] = lift_vi(0, v[0], v[5], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[3] = (u128)t; }
  x[6] = 0x88af10ULL;
  v[4] = lift_vi(0, v[0], v[4], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[17] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[19] = r; }
  { u128 r = (v[19] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[6] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[19] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[2] = (u128)t; }
  x[6] = 0x88af20ULL;
  v[16] = lift_vi(0, v[0], v[16], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[1] = (u128)t; }
  x[6] = 0x88af30ULL;
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[5] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[17] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[17] = r; }
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[7] = (u128)t; }
  x[6] = 0x88af40ULL;
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[19] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[21] = r; }
  { u128 r = (v[21] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[17] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[21] = r; }
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[6] = (u128)t; }
  x[6] = 0x88af50ULL;
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[16] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[19] = r; }
  { u128 r = (v[19] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[19] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[5] = (u128)t; }
  x[6] = 0x88af60ULL;
  v[7] = lift_vi(0, v[0], v[7], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[4] = (u128)t; }
  x[6] = 0x88af70ULL;
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[16] = r; }
  { u128 r = (v[16] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[16] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[17] = (u128)t; }
  x[6] = 0x88af80ULL;
  v[5] = lift_vi(0, v[0], v[5], 32, 4);
  x[10] = 0x88afb0ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[3] = (u128)t; }
  x[6] = 0x88af90ULL;
  v[4] = lift_vi(0, v[0], v[4], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[19] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[20] = r; }
  { u128 r = (v[20] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[16] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[20] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[2] = (u128)t; }
  v[6] = lift_vi(0, v[0], v[6], 32, 4);
  v[17] = lift_vi(0, v[0], v[17], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[16] = (u128)t; }
  x[10] = 0x88afc0ULL;
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[5] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[22] = r; }
  { u128 r = (v[22] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[22] = r; }
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[11]), 16); v[5] = (u128)t; }
  x[11] = 0x88aff0ULL;
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[7] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[23] = r; }
  { u128 r = (v[23] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[6] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[23] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[11]), 16); v[4] = (u128)t; }
  x[11] = 0x88b000ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[7] = (u128)t; }
  x[10] = 0x88afd0ULL;
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[23] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[19] = r; }
  { u128 r = (v[19] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[22] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[19] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[17] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[23] = r; }
  { u128 r = (v[23] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[23] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[11]), 16); v[3] = (u128)t; }
  x[11] = 0x88b010ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[6] = (u128)t; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[22] = r; }
  { u128 r = (v[22] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[22] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[11]), 16); v[2] = (u128)t; }
  v[16] = lift_vi(0, v[0], v[16], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[12]), 16); v[1] = (u128)t; }
  v[7] = lift_vi(0, v[0], v[7], 32, 4);
  v[5] = lift_vi(0, v[0], v[5], 32, 4);
  x[6] = x[4] + (128);
  v[4] = lift_vi(0, v[0], v[4], 32, 4);
  x[10] = x[4] + (144);
  v[6] = lift_vi(0, v[0], v[6], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[23] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[17] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[22] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[17] = r; }
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  x[11] = x[4] + (160);
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 t = (u128)(v[18]); memcpy((void *)(x[9]), &t, 16); }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[16] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[18] = r; }
  { u128 r = (v[18] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[7] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[18] = r; }
  { u128 t = (u128)(v[21]); memcpy((void *)(x[7]), &t, 16); }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[6] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[7] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[5] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[7] = r; }
  { u128 t = (u128)(v[20]); memcpy((void *)(x[6]), &t, 16); }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[6] = r; }
  { u128 r = (v[6] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[6] = r; }
  { u128 t = (u128)(v[19]); memcpy((void *)(x[10]), &t, 16); }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[18] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[5] = r; }
  { u128 r = (v[5] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[7] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[5] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[3] = r; }
  { u128 r = (v[3] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[3] = r; }
  x[7] = x[4] + (176);
  { u128 t = (u128)(v[17]); memcpy((void *)(x[11]), &t, 16); }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[6] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[1] = r; }
  { u128 r = (v[1] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[3] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[1] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[2] = (u128)t; }
  x[6] = x[4] + (192);
  x[8] = 0x88b040ULL;
  { u128 t = (u128)(v[5]); memcpy((void *)(x[7]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[6]), &t, 16); }
  x[7] = x[4] + (208);
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[1] = (u128)t; }
  x[8] = 0x88b050ULL;
  x[6] = x[4] + (224);
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[6] = (u128)t; }
  x[8] = 0x88b060ULL;
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[3] = (u128)t; }
  x[8] = 0x88b080ULL;
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[5] = (u128)t; }
  x[8] = 0x88b090ULL;
  v[6] = lift_vi(0, v[0], v[6], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[4] = (u128)t; }
  x[8] = 0x88b0a0ULL;
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[17] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[17] = r; }
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[2] = (u128)t; }
  x[8] = 0x88b0b0ULL;
  v[5] = lift_vi(0, v[0], v[5], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[1] = (u128)t; }
  x[8] = 0x88b070ULL;
  v[4] = lift_vi(0, v[0], v[4], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[6] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[16] = r; }
  { u128 r = (v[16] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[16] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[17] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[7] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[16] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[7] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[3] = (u128)t; }
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 t = (u128)(v[7]); memcpy((void *)(x[7]), &t, 16); }
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[5] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[6] = r; }
  { u128 r = (v[6] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[6] = r; }
  v[3] = lift_vi(0, v[0], v[3], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[4] = r; }
  { u128 r = (v[4] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[4] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[6] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[1] = r; }
  { u128 r = (v[1] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[4] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[1] = r; }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[6]), &t, 16); }
  if (!fz) goto L_88a76c;
  x[6] = 0x88b0c0ULL;
  x[4] = x[4] + (240);
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[2] = (u128)t; }
  x[6] = 0x88b0d0ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[1] = (u128)t; }
  x[6] = 0x88b0e0ULL;
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[4] = (u128)t; }
  v[2] = lift_vi(0, v[0], v[2], 32, 4);
  v[1] = lift_vi(0, v[0], v[1], 32, 4);
  v[0] = lift_vi(0, v[0], v[4], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[4] = r; }
  { u128 r = (v[4] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[4] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[2] = r; }
  { u128 r = (v[2] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[0] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[2] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[4] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[0] = r; }
  { u128 r = (v[0] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[2] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[4]), &t, 16); }
L_88a76c:;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[5]);
  x[0] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (1));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (2));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (3));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (4));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (5));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (6));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (7));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (8));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (9));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (10));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (11));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (12));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] + (13));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] + (14));
  if (fz) goto L_88a860;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0))), &t, 1); }
L_88a860:;
  x[0] = x[20] + (768);
  x[1] = (uint32_t)(0xffULL);
  x[2] = 0x200ULL;
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (140))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_88a880;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_88aaa0;
L_88a880:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  x[3] = (uint32_t)(0x21ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[1] = (uint64_t)t; }
L_88a8a0:;
  x[0] = (uint32_t)((uint32_t)x[0]);
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  x[0] = x[0] * x[1];
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[0] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88a8cc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x48ULL);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_88a8cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (400))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (24))), &t, 4); }
  if ((uint32_t)x[0] != 0) goto L_88aabc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] & 0xfffffffbULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88ab28;
L_88a8f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (28))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (32))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (40))), &t, 8); }
  if ((uint32_t)x[1] == 0) goto L_88aa4c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_88a91c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (128))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (132))), &t, 4); }
L_88a91c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_88ab00;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88abf0;
L_88a930:;
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (128))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (132))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (160))), &t, 8); }
L_88a944:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x88da3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_1pass_quantizer
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (656))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_88aa58;
L_88a95c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x88fb10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_2pass_quantizer
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (656))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_88aa60;
L_88a974:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x89f350UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_inverse_dct
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (320))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_88aa94;
L_88a984:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x89b920UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_arith_decoder
L_88a98c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_88a9a8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
L_88a9a8:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x89ced0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_d_coef_controller
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_88aae0;
L_88a9b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (48))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_88aa3c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_88aa3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (32))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_88aa3c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_88aaf0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
L_88aa00:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 4); x[3] = (uint64_t)t; }
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (132))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 4); x[2] = (uint64_t)t; }
  x[1] = x[3] * x[1];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (8))), &t, 8); }
  x[1] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[3]));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (24))), &t, 4); }
  x[2] = (uint32_t)((uint32_t)x[2] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[21] + (24))), &t, 4); }
L_88aa3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_88aa4c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (128))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (132))), &t, 4); }
L_88aa58:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_88a974;
L_88aa60:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_88aab0;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x89dfbcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_color_deconverter
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x88c49cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_upsampler
L_88aa78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (132))), 4); x[1] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x88bbe8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_d_post_controller
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x89f350UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_inverse_dct
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (320))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_88a984;
L_88aa94:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x8a2cc4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_huff_decoder
  goto L_88a98c;
L_88aaa0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_88a8a0;
  goto L_88a880;
L_88aab0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x88b5c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_merged_upsampler
  goto L_88aa78;
L_88aabc:;
  x[0] = (uint32_t)(0x0ULL);
  goto L_88a8f4;
L_88aac4:;
  x[2] = (uint32_t)(0x100ULL);
  x[1] = (uint32_t)(0x0ULL);
  x[4] = 0x0ULL;
  x[0] = (uint32_t)((uint32_t)x[2]);
  x[8] = (uint32_t)(0x10ULL);
  x[5] = (uint32_t)((uint32_t)x[2]);
  goto L_88a25c;
L_88aae0:;
  x[0] = x[19];
  x[1] = (uint32_t)(0x0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x8a3730UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // jinit_d_main_controller
  goto L_88a9b8;
L_88aaf0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] << 1));
  x[1] = (uint32_t)((uint32_t)x[1] + (2));
  goto L_88aa00;
L_88ab00:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  x[3] = (uint32_t)(0x30ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a930;
  goto L_88abf0;
L_88ab28:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (396))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_88a8f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (104))), 4); x[2] = (uint64_t)t; }
  x[3] = x[1] + (96);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (200))), 4); x[4] = (uint64_t)t; }
  x[2] = x[1] + (192);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (12))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (108))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (204))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (36))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (132))), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (228))), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (40))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (428))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (40))), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88a8f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (40))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_88a8f4;
L_88abf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_88acbc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (124))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (128))), &t, 4); }
  if ((uint32_t)x[0] != 0) goto L_88a944;
L_88ac08:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_88aa58;
  goto L_88a95c;
L_88ac14:;
  x[2] = (uint32_t)(0xfcULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac20:;
  x[2] = (uint32_t)(0xffULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac2c:;
  x[2] = (uint32_t)(0xf2ULL);
  x[1] = (uint32_t)(0xeULL);
  goto L_88a248;
L_88ac38:;
  x[2] = (uint32_t)(0xf3ULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac44:;
  x[2] = (uint32_t)(0xf4ULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac50:;
  x[2] = (uint32_t)(0xf5ULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac5c:;
  x[2] = (uint32_t)(0xf6ULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac68:;
  x[2] = (uint32_t)(0xf7ULL);
  x[1] = (uint32_t)(0x9ULL);
  goto L_88a248;
L_88ac74:;
  x[2] = (uint32_t)(0xfeULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac80:;
  x[2] = (uint32_t)(0xf9ULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac8c:;
  x[2] = (uint32_t)(0xfaULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88ac98:;
  x[2] = (uint32_t)(0xfbULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88aca4:;
  x[2] = (uint32_t)(0xfdULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88acb0:;
  x[2] = (uint32_t)(0xf8ULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  goto L_88a248;
L_88acbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (116))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_88acd8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (124))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (132))), &t, 4); }
  if ((uint32_t)x[0] == 0) goto L_88ac08;
  goto L_88a944;
L_88acd8:;
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (124))), &t, 4); }
  goto L_88a944;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_jinit_master_decompress(long *param_1) LIFT_C_LABEL("jinit_master_decompress");
void lift_c_jinit_master_decompress(long *param_1)
{
  asm_88a0a0((uint64_t)(uintptr_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_88a0a0(0x88a0a0UL, (void *)&asm_88a0a0);
