#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x555ea4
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

static lift_x01 asm_555ea4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[23] = (uint64_t)t; }
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_55605c;
  x[10] = 0x555ef0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914e88UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914e88UL);
  switch (x[10]) { case 0x555ef0ULL: goto L_555ef0; case 0x5560b8ULL: goto L_5560b8; case 0x5560ecULL: goto L_5560ec; case 0x556264ULL: goto L_556264; case 0x5562acULL: goto L_5562ac; default: abort(); }  // jump table
L_555ef0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[25] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x1a20ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[9] = (uint64_t)t; }
  x[10] = x[8] + x[10];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (12))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (-24));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (14))), &t, 2); }
  x[9] = (uint32_t)(0x424ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  x[21] = x[0];
  if (x[0] == 0) goto L_55603c;
  x[8] = (uint32_t)(0xa0ULL);
  x[10] = (uint32_t)(0x70ULL);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1180ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x5562d0ULL); memcpy((void *)(x[21]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (10))), &t, 2); }
  x[9] = 0x5562d0ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[21] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[21] + (16))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (1997))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x12ULL);
  x[8] = (uint32_t)(0x1d0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[27] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[28] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (38))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] >> 1);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (8))), &t, 8); }
  x[23] = (uint32_t)((uint32_t)x[8] >> 8);
  x[22] = x[0];
  x[26] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(-(uint32_t)x[23]);
  x[20] = 0x1000000000000ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (32))), &t, 4); }
L_555fac:;
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[0] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] << 8);
  x[0] = (uint32_t)(0xfffffffffffffffaULL);
  x[1] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[0] = (uint32_t)(0x90ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[22] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[22] + (8))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (32));
  x[0] = (uint32_t)(0x500ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[22] + (20))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1024));
  x[0] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (36))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[26]);
  x[26] = (uint32_t)((uint32_t)x[26] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[22] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (30))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (40);
  if (!fz) goto L_555fac;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[23] = (uint64_t)t; }
L_55603c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (40))), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_556224;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef5f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu5VSyncEi
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (64))), &t, 4); }
  goto L_55622c;
L_55605c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2512ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  if (!fz) goto L_55608c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffefULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
L_55608c:;
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3d5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_DeadPramP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (53))), 1); x[1] = (uint64_t)t; }
  x[0] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_556244;
L_5560b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (52))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_556230;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_556230;
  x[8] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef5f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu5VSyncEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (64))), &t, 4); }
  goto L_556230;
L_5560ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (53))), 1); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef5f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu5VSyncEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (64))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (58))), &t, 2); }
  if ((fn == fv)) goto L_556230;
  x[21] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[22] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (58))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55620c;
  x[8] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(0x5566b4ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (34))), &t, 2); }
  x[9] = (uint32_t)(0xc8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (38))), &t, 2); }
  x[9] = (uint32_t)(0x28ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (56))), &t, 2); }
  x[9] = (uint32_t)(0xe3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (60))), &t, 4); }
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (41))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (45))), &t, 1); }
  x[9] = (uint32_t)(0x4000400ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (40))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (2168))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (64))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + x[20] * x[9];
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2320))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[11] = (uint64_t)t; }
  x[9] = x[8] + (8);
  if ((uint32_t)x[11] == 0) goto L_5561ec;
  x[10] = (uint32_t)(0ULL);
  x[12] = x[8] + (15);
L_5561d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_5561f0;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + (8);
  if (!fz) goto L_5561d4;
L_5561ec:;
  x[10] = (uint32_t)(0ULL);
L_5561f0:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (46))), &t, 1); }
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (47))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (48))), &t, 8); }
L_55620c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_556224;
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x914e96UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
L_556224:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_55622c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
L_556230:;
  x[8] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (2154))), &t, 2); }
L_556238:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (56))), &t, 2); }
L_556244:;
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
L_556264:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (421))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc528d0UL) + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_556238;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc528d4UL) + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc528d4UL);
  if ((uint32_t)x[8] == 0) goto L_556238;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
  goto L_556238;
L_5562ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (49))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (49))), &t, 1); }
  if (!fc) goto L_556238;
  x[8] = (uint32_t)(0x5ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 2); }
  goto L_556238;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_555ea4(0x555ea4UL, (void *)&asm_555ea4);
