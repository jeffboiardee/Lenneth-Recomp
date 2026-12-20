#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field12AttackEffectEP10ACTIONDATA @ 0x493168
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

static lift_x01 asm_493168(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[25] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_493300;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (28))), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa747ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  x[10] = (uint32_t)(0x10ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xff0000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x80000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (8))), &t, 1); }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[25] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[25] + (40))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (48))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (50))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] + (16));
  x[20] = (uint32_t)(0x21ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (52))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (54))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (56))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (58))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (60))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (62))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (64))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (66))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (68))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (70))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (72))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (74))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (76))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (78))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (80))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (82))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (84))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (86))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (88))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (90))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (92))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (94))), &t, 2); }
L_493300:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  x[22] = (uint32_t)(0x48ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[10] = (uint32_t)(0x2aULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 4); x[8] = (uint64_t)t; }
  x[11] = x[19] + x[21] * x[22];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (20))) + 4), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (456))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (460))), 4); v[3] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (42))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[28] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  x[20] = x[0];
  x[23] = x[25] + (40);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[27] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  if ((fn != fv)) goto L_493504;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 4); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)(0x100ULL);
  x[19] = (uint32_t)(0xa00ULL);
  x[10] = (uint32_t)((uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x3f000000ULL) | (((uint32_t)x[8] << 24) & 0x3f000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 2); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[20] + (18))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[26]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (24))), &t, 2); }
L_4933e0:;
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (22))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (16))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((0x1ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[19];
  x[11] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1640))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1640))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[24]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1640))), &t, 8); }
  if (fz) goto L_493500;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 2); x[10] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (256));
  goto L_4933e0;
L_493500:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[8] = (uint64_t)t; }
L_493504:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x7f7fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x7f0000ULL);
  x[22] = 0ULL;
  x[9] = (uint32_t)((uint32_t)x[10] & (uint64_t)(uint32_t)((uint32_t)x[9] >> 1));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[8] << 24) & 0xff000000ULL));
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (8))), &t, 4); }
L_493524:;
  x[19] = x[25];
  x[25] = x[25] + x[22];
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[23] = x[24];
  x[24] = x[28];
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (50))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (50))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (50))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[10] + (-24));
  x[28] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[8] + (-24));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[9] = (uint32_t)((uint32_t)x[28] * (uint32_t)x[21]);
  x[10] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] >> 12));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (16))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[9] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (24));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[25] = x[19];
  x[0] = (uint32_t)((uint32_t)x[8] + (24));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[28]);
  x[11] = (uint32_t)((uint32_t)x[9] + (4095));
  x[22] = x[22] + (6);
  x[12] = x[8];
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[10] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] >> 12));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[9] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  x[28] = x[24];
  x[11] = (uint32_t)(0xa00ULL);
  x[24] = x[23];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x30ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[12] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1640))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = x[12] + x[9] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1640))), 8); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (1640))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  if (!fz) goto L_493524;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (32)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)(0x200ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 4); x[10] = (uint64_t)t; }
  x[9] = x[9] + (1640);
  x[10] = (uint32_t)((uint32_t)x[10] >> 19);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x60ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[8] + (16);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[24]), &t, 8); }
  x[11] = (uint32_t)(0xfffffffffffffffbULL);
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (10))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  x[10] = (uint32_t)((uint32_t)x[10] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[13]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (16))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (18))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (8));
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (22))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (24))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (18))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (28))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (2));
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (22))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (2));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (30))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (34))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (36))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (8));
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (30))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (40))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (34))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (42))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (46))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (2));
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (40))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (2));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (48))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (42))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (52))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (46))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (54))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[12] = (uint32_t)((uint32_t)x[12] + (8));
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[10] = (uint32_t)((uint32_t)x[10] + (8));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (52))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (54))), &t, 2); }
  if ((fn != fv)) goto L_493824;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[25]), &t, 8); }
L_493824:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_493168(0x493168UL, (void *)&asm_493168);
