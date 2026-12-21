#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// png_handle_cHRM @ 0x86952c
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

static lift_x01 asm_86952c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-128)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-128)) + 8), &t, 8); }
  sp = sp + (-128);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (356))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (32))), &t, 8); }
  x[20] = x[0];
  x[21] = x[1];
  x[1] = (uint32_t)((uint32_t)x[2]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac13f8UL)), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[4] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[29] + (120))), &t, 8); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xac1000UL);
  if ((((uint32_t)x[3] >> 0) & 1) == 0) goto L_8697d0;
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x6ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_8695a8;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8695c0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x868d28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_crc_finish
  x[0] = x[20];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x967090UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858880UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_chunk_benign_error
L_869584:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1016))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8697dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_8695a8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x868d28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_crc_finish
  x[0] = x[20];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x967080UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858880UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_chunk_benign_error
  goto L_869584;
L_8695c0:;
  x[1] = x[29] + (88);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x868a64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_crc_read
  x[0] = x[20];
  x[1] = (uint32_t)(0x0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x868d28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_crc_finish
  if ((uint32_t)x[0] != 0) goto L_869584;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (88))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (89))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (92))), 1); x[7] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (91))), 1); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[1] << 24));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (93))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (90))), 1); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[0]);
  x[1] = (uint32_t)((uint32_t)x[1] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (95))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (94))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[7] << 24));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (96))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[3] << 8)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[4] = (uint64_t)r; }
  x[4] = (uint32_t)x[4];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (97))), 1); x[7] = (uint64_t)t; }
  x[0] = (uint32_t)((fn) ? 1ULL : 0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (99))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (98))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (100))), 1); x[11] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (101))), 1); x[5] = (uint64_t)t; }
  x[4] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)(~0ULL));
  x[7] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[10] << 24));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[2] << 8)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  x[1] = (uint32_t)x[1];
  x[10] = (uint32_t)((!fn) ? (uint64_t)(uint32_t)x[1] : (uint64_t)(~0ULL));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (103))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 1); x[12] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (102))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (105))), 1); x[6] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] << 16);
  x[0] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
  x[5] = (uint32_t)((uint32_t)x[5] + ((uint32_t)x[11] << 24));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[3] << 8)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  x[1] = (uint32_t)x[1];
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (107))), 1); x[7] = (uint64_t)t; }
  x[11] = (uint32_t)((!fn) ? (uint64_t)(uint32_t)x[1] : (uint64_t)(~0ULL));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (106))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (109))), 1); x[9] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[6] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (108))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
  x[6] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[12] << 24));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[2] << 8)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[2] = (uint32_t)x[2];
  x[12] = (uint32_t)((!fn) ? (uint64_t)(uint32_t)x[2] : (uint64_t)(~0ULL));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (111))), 1); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[7]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (110))), 1); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  x[0] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
  x[1] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[1] << 24));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[3] << 8)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[3] = (uint32_t)x[3];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (113))), 1); x[7] = (uint64_t)t; }
  x[8] = (uint32_t)((!fn) ? (uint64_t)(uint32_t)x[3] : (uint64_t)(~0ULL));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 1); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[5]);
  x[0] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[2] << 8)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  x[1] = (uint32_t)x[1];
  x[2] = (uint32_t)((!fn) ? (uint64_t)(uint32_t)x[1] : (uint64_t)(~0ULL));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (115))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[29] + (80))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[29] + (68))), &t, 4); }
  x[4] = (uint32_t)((uint32_t)x[7] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (84))), &t, 4); }
  x[4] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[6] << 24));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (56))), &t, 4); }
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[3]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[29] + (60))), &t, 4); }
  x[0] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (114))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (116))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (117))), 1); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[1] << 8)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  x[1] = (uint32_t)x[1];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (119))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (118))), 1); x[4] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[5] << 24));
  x[5] = (uint32_t)((!fn) ? (uint64_t)(uint32_t)x[1] : (uint64_t)(~0ULL));
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL + 1));
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[29] + (72))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[4] << 8)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[2] = (uint32_t)x[2];
  if (fn) goto L_869788;
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[29] + (76))), &t, 4); }
  if ((uint32_t)x[0] != 0) goto L_869790;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (1370))), 2); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 15) & 1) != 0) goto L_869584;
  if ((((uint32_t)x[0] >> 4) & 1) == 0) goto L_8697a4;
  x[2] = (uint32_t)((uint32_t)x[0] | 0xffff8000ULL);
  x[1] = x[21];
  x[0] = x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (1370))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x851ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_colorspace_sync
  x[0] = x[20];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x965dc8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858880UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_chunk_benign_error
  goto L_869584;
L_869788:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (76))), &t, 4); }
L_869790:;
  x[0] = x[20];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x967110UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858880UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_chunk_benign_error
  goto L_869584;
L_8697a4:;
  x[1] = (uint32_t)((uint32_t)x[0] | 0x10ULL);
  x[2] = x[29] + (56);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (1370))), &t, 2); }
  x[0] = x[20];
  x[1] = x[20] + (1296);
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x8546a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_colorspace_set_chromaticities
  x[0] = x[20];
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x851ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_colorspace_sync
  goto L_869584;
L_8697d0:;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x967098UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x85883cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_chunk_error
L_8697dc:;
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_png_handle_cHRM(long param_1,undefined8 param_2,int param_3) LIFT_C_LABEL("png_handle_cHRM");
void lift_c_png_handle_cHRM(long param_1,undefined8 param_2,int param_3)
{
  asm_86952c((uint64_t)param_1, (uint64_t)param_2, (uint64_t)param_3, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_86952c(0x86952cUL, (void *)&asm_86952c);
