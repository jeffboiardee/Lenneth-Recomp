#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x2d936c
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

static lift_x01 asm_2d936c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-112)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-112)) + 8), &t, 8); }
  sp = sp + (-112);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (80))), &t, 8); }
  x[23] = x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 8); x[21] = (uint64_t)t; }
  x[22] = x[2];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[1]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (104))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2d93b8;
L_2d93ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_2d965c;
  goto L_2d9528;
L_2d93b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[20] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (108))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (56))), 8); x[24] = (uint64_t)t; }
  if ((uint32_t)x[20] == 0) goto L_2d9500;
  x[3] = (uint32_t)((uint32_t)x[20] + (1));
  x[0] = x[24];
  x[1] = 0x8ULL;
  x[2] = 0x0ULL;
  x[4] = 0x0ULL;
  x[5] = x[29] + (108);
  x[20] = x[3];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[25] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f52f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // ft_mem_realloc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (108))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_2d9500;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[1] = (uint64_t)t; }
  x[0] = x[26];
  x[1] = x[1] + (3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f2168UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FT_Stream_Seek
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (108))), &t, 4); }
  if ((uint32_t)x[0] != 0) goto L_2d9500;
  x[20] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[20] * (uint64_t)(uint32_t)(uint32_t)x[25]);
  x[0] = x[26];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f4dd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FT_Stream_EnterFrame
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (108))), &t, 4); }
  if ((uint32_t)x[0] != 0) goto L_2d9500;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (64))), 8); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[3] = (uint64_t)t; }
  x[1] = x[0] + x[20];
  if (fz) goto L_2d947c;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2d94a0;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2d94cc;
  x[2] = 0x0ULL;
L_2d9454:;
  x[4] = x[0] + x[2];
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_2d9470;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[2] << 0))), 1); x[4] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[3] + (x[2] << 3))), &t, 8); }
  x[2] = x[2] + (1);
  goto L_2d9454;
L_2d9470:;
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f4f30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FT_Stream_ExitFrame
  goto L_2d9500;
L_2d947c:;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2d9470;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  x[0] = x[0] + (2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[4] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[4] | (uint64_t)(uint32_t)((uint32_t)x[2] << 8));
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[2]);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[3]), &t, 8); }
  x[3] = x[3] + (8);
  goto L_2d947c;
L_2d94a0:;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2d9470;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[5] = (uint64_t)t; }
  x[0] = x[0] + (3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[4] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] << 8);
  x[2] = (uint32_t)((uint32_t)x[2] | (uint64_t)(uint32_t)((uint32_t)x[5] << 16));
  x[2] = (uint32_t)((uint32_t)x[2] | (uint32_t)x[4]);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[3]), &t, 8); }
  x[3] = x[3] + (8);
  goto L_2d94a0;
L_2d94cc:;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2d9470;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[6] = (uint64_t)t; }
  x[0] = x[0] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[5] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[4] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] | (uint64_t)(uint32_t)((uint32_t)x[6] << 24));
  x[2] = (uint32_t)((uint32_t)x[2] | (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] | (uint64_t)(uint32_t)((uint32_t)x[4] << 8));
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[3]), &t, 8); }
  x[3] = x[3] + (8);
  goto L_2d94cc;
L_2d9500:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (108))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2d9518;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[1] = (uint64_t)t; }
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f414cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // ft_mem_free
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (40))), &t, 8); }
L_2d9518:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (108))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (104))), &t, 4); }
  if ((uint32_t)x[0] == 0) goto L_2d93ac;
  goto L_2d965c;
L_2d9528:;
  x[20] = x[29] + (104);
  x[0] = x[21];
  x[1] = 0x8ULL;
  x[2] = 0x0ULL;
  x[3] = (uint32_t)((uint32_t)x[3] + (1));
  x[4] = 0x0ULL;
  x[5] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f52f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // ft_mem_realloc
  x[27] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_2d965c;
  if (x[22] == 0) goto L_2d9580;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[3] = (uint64_t)t; }
  x[0] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[1] = (uint64_t)t; }
  x[2] = x[20];
  x[1] = x[3] + x[1];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7f3d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // ft_mem_alloc
  x[24] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2d9584;
  goto L_2d965c;
L_2d9580:;
  x[24] = 0x0ULL;
L_2d9584:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[26] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = 0x0ULL;
  x[1] = 0x0ULL;
  x[0] = (!fz) ? (uint64_t)x[24] : (uint64_t)(x[26]);
  x[21] = 0x1ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[27]), &t, 8); }
L_2d95a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2d9634;
  x[0] = x[21] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (x[0] << 0))), 8); x[20] = (uint64_t)t; }
  x[20] = x[20] + (-1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2d9644;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = ((!fc || fz)) ? (uint64_t)x[20] : (uint64_t)(x[2]);
  if (x[22] != 0) goto L_2d95e8;
  x[1] = x[20];
L_2d95d8:;
  x[0] = x[26] + x[1];
  x[20] = x[1];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (x[21] << 3))), &t, 8); }
  goto L_2d9628;
L_2d95e8:;
  x[2] = x[20] + x[25];
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[24] + x[2];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[27] + (x[21] << 3))), &t, 8); }
  if (fz) goto L_2d9628;
  x[0] = x[27] + x[0];
  x[1] = x[26] + x[1];
  x[25] = x[25] + (1);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (-8))), 8); x[0] = (uint64_t)t; }
  x[2] = x[2] - x[0];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (x[21] << 3))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (x[21] << 3))), 8); x[0] = (uint64_t)t; }
  x[0] = x[0] + (1);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (x[21] << 3))), &t, 8); }
L_2d9628:;
  x[21] = x[21] + (1);
  x[1] = x[20];
  goto L_2d95a0;
L_2d9634:;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[23]), &t, 8); }
  if (x[22] == 0) goto L_2d965c;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[22]), &t, 8); }
  goto L_2d965c;
L_2d9644:;
  if (x[22] == 0) goto L_2d95d8;
  x[0] = x[25] + x[1];
  x[20] = x[1];
  x[0] = x[24] + x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (x[21] << 3))), &t, 8); }
  goto L_2d9628;
L_2d965c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2d936c(0x2d936cUL, (void *)&asm_2d936c);
