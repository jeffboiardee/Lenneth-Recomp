#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7CJoyPad6ActionEv @ 0x2ed680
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

static lift_x01 asm_2ed680(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-24))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (44))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ed938;
L_2ed6c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) == 0) goto L_2ed6dc;
L_2ed6d0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(sp), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
L_2ed6dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2eda48;
L_2ed6e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 6) & 1) == 0) goto L_2ed6f8;
L_2ed6ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
L_2ed6f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2edb58;
L_2ed700:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) == 0) goto L_2ed714;
L_2ed708:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
L_2ed714:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2edc68;
L_2ed71c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) == 0) goto L_2ed730;
L_2ed724:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
L_2ed730:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2edd78;
L_2ed738:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) == 0) goto L_2ed74c;
L_2ed740:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 4); }
L_2ed74c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ede88;
L_2ed754:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 6) & 1) == 0) goto L_2ed768;
L_2ed75c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
L_2ed768:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2edf98;
L_2ed770:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) == 0) goto L_2ed784;
L_2ed778:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (28))), &t, 4); }
L_2ed784:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ee0a8;
L_2ed78c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) == 0) goto L_2ed7a0;
L_2ed794:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
L_2ed7a0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ee1b8;
L_2ed7a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_2ed7bc;
L_2ed7b0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 4); }
L_2ed7bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ee2c8;
L_2ed7c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_2ed7d8;
L_2ed7cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
L_2ed7d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ee3d8;
L_2ed7e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ed7f4;
L_2ed7e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
L_2ed7f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ee4e8;
L_2ed7fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_2ed810;
L_2ed804:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
L_2ed810:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ee5f8;
L_2ed818:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_2ed82c;
L_2ed820:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (48))), &t, 4); }
L_2ed82c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ee708;
L_2ed834:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2ed848;
L_2ed83c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
L_2ed848:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2ee804;
L_2ed858:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (260))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2ed874;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
L_2ed874:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = 0ULL;
  x[10] = sp;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (124))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe18UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffffffffffffffffULL);
  x[13] = (uint32_t)(0xcULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 4); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] != 0) goto L_2ed8bc;
  goto L_2ed8e8;
L_2ed8a4:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (x[8] << 0))), &t, 4); }
L_2ed8a8:;
  x[8] = x[8] + (4);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x3cULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2ed918;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 4); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_2ed8e8;
L_2ed8bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[8] << 0))), 4); x[15] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (x[8] << 0))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[8] << 0))), 4); x[15] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2ed8fc;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x12ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2ed8a8;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (x[8] << 0))), &t, 4); }
  goto L_2ed8a8;
L_2ed8e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (x[8] << 0))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2ed8a4;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (x[8] << 0))), &t, 4); }
  goto L_2ed8a8;
L_2ed8fc:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x12ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2ed90c;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2ed8a8;
L_2ed90c:;
  x[15] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (x[8] << 0))), &t, 4); }
  goto L_2ed8a8;
L_2ed918:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2ee84c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_2ed938:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed6c8;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) != 0) goto L_2ed6d0;
  goto L_2ed6dc;
L_2eda48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed6e4;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 6) & 1) != 0) goto L_2ed6ec;
  goto L_2ed6f8;
L_2edb58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed700;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) != 0) goto L_2ed708;
  goto L_2ed714;
L_2edc68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed71c;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_2ed724;
  goto L_2ed730;
L_2edd78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed738;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) != 0) goto L_2ed740;
  goto L_2ed74c;
L_2ede88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed754;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 6) & 1) != 0) goto L_2ed75c;
  goto L_2ed768;
L_2edf98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed770;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) != 0) goto L_2ed778;
  goto L_2ed784;
L_2ee0a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed78c;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_2ed794;
  goto L_2ed7a0;
L_2ee1b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed7a8;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_2ed7b0;
  goto L_2ed7bc;
L_2ee2c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed7c4;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_2ed7cc;
  goto L_2ed7d8;
L_2ee3d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed7e0;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_2ed7e8;
  goto L_2ed7f4;
L_2ee4e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed7fc;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_2ed804;
  goto L_2ed810;
L_2ee5f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed818;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_2ed820;
  goto L_2ed82c;
L_2ee708:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed834;
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  x[9] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (21))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2ed83c;
  goto L_2ed848;
L_2ee804:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2ed858;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2ed858;
L_2ee84c:;
  abort();
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  (void)0;  // __cxa_guard_abort
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CJoyPad_Action(CJoyPad *self)
{
  asm_2ed680((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_2ed680(0x2ed680UL, (void *)&asm_2ed680);
