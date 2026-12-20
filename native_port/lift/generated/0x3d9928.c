#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x2d9928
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

static lift_x01 asm_2d9928(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-848);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[22] = x[29] + (112);
  x[21] = x[29] + (96);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[19] = x[0];
  x[20] = (uint32_t)((uint32_t)x[2]);
  x[25] = x[1];
  x[2] = 0x340ULL;
  x[1] = (uint32_t)(0x0ULL);
  x[0] = x[22];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (80))), &t, 8); }
  x[26] = x[5];
  x[24] = x[4];
  x[23] = x[3];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[21]), &t, 8); }
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[3] = x[22] + (32);
  x[1] = (uint32_t)(0x0ULL);
  x[2] = 0x138ULL;
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[29] + (920))), &t, 8); }
  x[0] = x[19];
  x[3] = (uint32_t)(0x1000ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[29] + (936))), &t, 8); }
  x[27] = x[29] + (104);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[29] + (928))), &t, 4); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[22]), &t, 8); }
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[0] = 0xffffffffff9cffffULL;
  x[1] = 0x10000ULL;
  x[0] = (x[0] & ~0xffffULL) | 0x0ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (40))), &t, 8); }
  x[0] = 0x320000ULL;
  x[2] = 0x2210ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (48))), &t, 8); }
  x[0] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (60))), &t, 4); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (64))), &t, 8); }
  x[0] = x[25];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (88))), &t, 8); }
  x[3] = x[27];
  x[1] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (272))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(x[19]), &t, 4); }
  x[2] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (4))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (224))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (228))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (232))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (304))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x815878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_815878
  x[20] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[0] != 0) goto L_2d9a38;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[2] = (uint64_t)t; }
  x[0] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  x[2] = x[1] + x[2];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d967cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2d967c
  x[20] = (uint32_t)((uint32_t)x[0]);
L_2d9a38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  if (x[1] != 0) goto L_2d9a4c;
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f4d9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FT_Stream_ReleaseFrame
L_2d9a4c:;
  if ((uint32_t)x[20] != 0) goto L_2d9b88;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (228))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2d9b88;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[25] = (uint64_t)t; }
  x[21] = x[19] + (312);
  if (x[25] == 0) goto L_2d9b24;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2d9b24;
  x[1] = (uint32_t)(0x0ULL);
  x[2] = 0x2c8ULL;
  x[0] = x[21];
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[0] = 0x7ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (400))), &t, 8); }
  x[0] = 0x1ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (408))), &t, 8); }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  x[3] = 0xa000ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (664))), &t, 4); }
  x[0] = 0xf5cULL;
  x[3] = (x[3] & ~0xffff0000ULL) | 0x270000ULL;
  x[1] = (uint32_t)(0x0ULL);
  x[2] = 0x340ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (672))), &t, 8); }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[21] + (392))), &t, 8); }
  x[0] = x[22];
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[29] + (936))), &t, 8); }
  x[2] = x[22] + (32);
  x[0] = x[23];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[29] + (920))), &t, 8); }
  x[1] = x[24] + x[25];
  x[2] = (uint32_t)(0x2000ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[22]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[29] + (928))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f2168UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FT_Stream_Seek
  if ((uint32_t)x[0] != 0) goto L_2d9b7c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[1] = (uint64_t)t; }
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f4dd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FT_Stream_EnterFrame
  if ((uint32_t)x[0] != 0) goto L_2d9b7c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (64))), 8); x[1] = (uint64_t)t; }
  x[0] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (72))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d967cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2d967c
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f4f30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FT_Stream_ExitFrame
  if ((uint32_t)x[22] != 0) goto L_2d9b84;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 1); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfffffffeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (312))), &t, 1); }
L_2d9b24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (688))), 8); x[2] = (uint64_t)t; }
  if (x[2] == 0) goto L_2d9b88;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[1] = (uint64_t)t; }
  x[0] = x[23];
  x[1] = x[2] + x[1];
  x[1] = x[1] + x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f2168UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FT_Stream_Seek
  x[20] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[0] != 0) goto L_2d9b88;
  x[21] = x[19] + (1024);
  x[1] = x[23];
  x[0] = x[21];
  x[2] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x80f688UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_80f688
  x[20] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[0] != 0) goto L_2d9b88;
  x[0] = x[21];
  x[1] = x[19] + (1080);
  x[2] = 0x0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d936cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2d936c
  x[20] = (uint32_t)((uint32_t)x[0]);
  goto L_2d9b88;
L_2d9b7c:;
  x[20] = (uint32_t)((uint32_t)x[0]);
  goto L_2d9b88;
L_2d9b84:;
  x[20] = (uint32_t)((uint32_t)x[22]);
L_2d9b88:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[27] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (96);
  sp = sp + (848);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2d9928(0x2d9928UL, (void *)&asm_2d9928);
