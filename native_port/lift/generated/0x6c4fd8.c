#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5c4fd8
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

static lift_x01 asm_5c4fd8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  sp = sp + (-736);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[23] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[8] = x[0] + (516);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[8] = x[0] + (576);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  x[8] = x[0] + (608);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (256))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (25))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[10] = (uint32_t)(0xcULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[11] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[11] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 35;
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9] * (uint32_t)x[10]);
  x[21] = x[0] + (612);
  x[26] = x[0];
  x[10] = x[0] + (620);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (25))), &t, 1); }
  if (!fz) goto L_5c5120;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (98))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5c5120;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (76))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (72))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (80))), 4); x[2] = (uint64_t)t; }
  x[19] = (uint32_t)(0xcb2ULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (-12));
  x[22] = (uint32_t)(0x38ULL);
  x[3] = (uint32_t)(0x58ULL);
  x[4] = (uint32_t)(0x74ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x12ULL);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (76))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (72))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (80))), 4); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)(0x58ULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (-12));
  x[4] = (uint32_t)(0x74ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x12ULL);
  x[7] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)(sp), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
L_5c5120:;
  x[8] = x[20] + (512);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  x[8] = x[20] + (514);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  x[8] = x[26] + (528);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (156))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (208))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc535a4UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (528))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (539))), &t, 1); }
  x[11] = x[29] + (-112);
  x[8] = x[10] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (528))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (48))), 8); x[1] = (uint64_t)t; }
  x[8] = x[11] + (8);
  x[9] = (uint32_t)(0x9fULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (200))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[2] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (192))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (21))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (23))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (25))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (27))), 1); x[15] = (uint64_t)t; }
  x[16] = x[8] + (x[11] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6448))), 2); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (x[11] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (26))), 1); x[11] = (uint64_t)t; }
  x[8] = x[8] + (x[14] << 1);
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[13]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (5424))), 2); x[8] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[15] << 8);
  x[9] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[9]);
  x[14] = (uint32_t)((uint32_t)x[14] + (-256));
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  x[15] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff00ULL) | (((uint32_t)x[13] << 8) & 0xff00ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[13] << 8) & 0xff00ULL));
  x[12] = sp + (432);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[11]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[9] | 0x200000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[26] + (560))), &t, 4); }
  x[15] = x[12] + (8);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[26] + (568))), &t, 4); }
  x[14] = x[12] + (16);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (544))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (552))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (300))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0ULL);
  x[28] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (272))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (296))), 4); x[8] = (uint64_t)t; }
  x[22] = x[26] + (628);
  x[12] = x[12] + (24);
  x[20] = x[21];
  x[21] = x[26];
  x[17] = x[26];
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (168))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (276))), &t, 4); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (240))), &t, 8); }
  goto L_5c5264;
L_5c5250:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (16))), &t, 2); }
L_5c5254:;
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[25] + (88);
  if (fz) goto L_5c59b4;
L_5c5264:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn == fv)) goto L_5c5250;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (81))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5c5280;
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  goto L_5c5254;
L_5c5280:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (70))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (70))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc535a4UL)), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (1444))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (72))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c52d0;
  if ((uint32_t)x[10] == 0) goto L_5c5368;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5c5368;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5c52f0;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (148))), &t, 4); }
  goto L_5c53f8;
L_5c52d0:;
  x[8] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  if (fz) goto L_5c531c;
  if ((uint32_t)x[10] != 0) goto L_5c55a0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (18))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (70))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (72))), &t, 2); }
L_5c52f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (62))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (148))), &t, 4); }
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (164))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (63))), 1); x[9] = (uint64_t)t; }
  x[28] = (uint32_t)(0x1000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (160))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (64))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (156))), &t, 4); }
  goto L_5c5400;
L_5c531c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (97))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5c59a8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (54))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (62))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (70))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (97))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (52))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (65))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (64))), 1); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (56))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (67))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (59))), &t, 2); }
  x[10] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (50))), &t, 2); }
  x[10] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[25] + (58))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (61))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (72))), &t, 2); }
L_5c5368:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (50))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (52))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (56))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (59))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (57))), 1); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[12] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[9]) : 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (60))), 1); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (58))), 1); x[10] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (61))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[12] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[9]) : 0);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (164))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[15]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[12] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[9]) : 0);
  x[11] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[9]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (156))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (156))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (148))), &t, 4); }
  if (!fz) goto L_5c53f8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (36))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (38))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[10] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  goto L_5c5400;
L_5c53f8:;
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
L_5c5400:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (84))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (82))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (4))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (4))) + 4), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[5] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (82))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[9] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[8]);
  x[14] = (uint32_t)(((uint32_t)x[9] >> 21) & 0x3ffULL);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 1));
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[23] + (72))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[23] + (72))) + 4), 4); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[14]);
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[19] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (80))), 4); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 10);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint16_t)(uint32_t)x[9] << 0));
  x[9] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  x[0] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  x[3] = x[19];
  x[4] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomOffsetEii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5556ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x55550000ULL);
  x[26] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (7952))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[8] * x[9];
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (636))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (620))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (22))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (622))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (624))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 8), 8); x[19] = (uint64_t)t; }
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e35a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos210RRotMatrixEPKN8xpLibgte7SVECTOREPNS0_6MATRIXE
  x[0] = x[19];
  x[1] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11TransMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[1] = sp + (280);
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (280))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (288))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (144))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (284))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11ScaleMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0238UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetTransMatrixEPKNS_6MATRIXE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (152))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  if (x[24] == 0) goto L_5c5574;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[2] = (uint64_t)t; }
  if (x[10] == 0) goto L_5c5588;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  if ((fz || fn != fv)) goto L_5c55bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (99))), 1); x[11] = (uint64_t)t; }
  x[8] = x[8] + (128);
  x[9] = x[8] + (x[9] << 3);
  x[8] = x[8] + (x[10] << 3);
  x[10] = x[11] << 3;
  x[23] = x[9] + x[10];
  x[28] = x[8] - x[10];
  goto L_5c55d8;
L_5c5574:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (99))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[2] = (uint64_t)t; }
  x[8] = x[8] + (128);
  x[9] = x[9] << 3;
  goto L_5c5598;
L_5c5588:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (99))), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + (128);
  x[9] = x[10] << 3;
L_5c5598:;
  x[23] = x[8] + x[9];
  goto L_5c55d4;
L_5c55a0:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (81))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (98))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (98))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (2210))), &t, 1); }
  goto L_5c5254;
L_5c55bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (99))), 1); x[11] = (uint64_t)t; }
  x[8] = x[8] + (128);
  x[10] = x[8] + (x[10] << 3);
  x[8] = x[8] + (x[9] << 3);
  x[9] = x[11] << 3;
  x[23] = x[10] + x[9];
L_5c55d4:;
  x[28] = x[8] - x[9];
L_5c55d8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (68))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (78))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (46))), 2); x[19] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[27]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[27]) : 0);
  x[24] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[24] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[29] + (-112);
  x[1] = sp + (432);
  x[3] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (264))), &t, 4); }
  x[26] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[24]));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[29] + (-108))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (616))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[10] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  x[9] = (uint32_t)(0x2e000000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (536))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (76))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (80))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c5940;
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[26] >> 7));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (232))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (232))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (264))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] + (255));
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (216))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (216))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (248))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[24]));
  x[8] = (uint32_t)((uint32_t)x[9] - (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[24] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
L_5c569c:;
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (268))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[26] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] + (1024));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[28] = (uint32_t)((uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[25] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[24] & 0xfffULL);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[10] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-112))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (30))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (79))), 1); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (236))), 4); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[22] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[28]);
  x[13] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[13] = (uint32_t)((uint32_t)x[12] + (4095));
  x[8] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[12] = (uint32_t)((uint32_t)x[12] >> 12);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-110))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[29] + (-108))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-104))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (33))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 12);
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] >> 7));
  x[0] = x[29] + (-112);
  x[1] = sp + (432);
  x[2] = x[22];
  x[3] = x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-102))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-100))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (184))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (184))) + 8), 8); x[27] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (276))), &t, 4); }
  x[2] = x[22];
  x[3] = x[20];
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (232))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (272))), &t, 4); }
  x[0] = x[29] + (-112);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[24]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[2] = x[22];
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[28]);
  x[11] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[10] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-112))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (30))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (79))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[28]);
  x[9] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[13] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[12] = (uint32_t)((uint32_t)x[12] >> 12);
  x[9] = (uint32_t)((uint32_t)x[9] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-110))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[29] + (-108))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-104))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (33))), 1); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] >> 7));
  x[3] = x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-102))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-100))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[1] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (268))), 4); x[27] = (uint64_t)t; }
  x[2] = x[22];
  x[3] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (432))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (434))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (272))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (276))), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (540))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (448))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (450))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (548))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (440))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (442))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (556))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (456))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (458))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (564))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[1] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (616))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 1)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (216))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (216))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = ((!fz && fn == fv)) ? (uint64_t)x[10] : (uint64_t)(x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[27] = (uint64_t)r; }
  x[27] = (uint32_t)x[27];
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (264))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[28]);
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[8]);
  if (!fz) goto L_5c569c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[22] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (308))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (304))), &t, 4); }
L_5c5940:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (46))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (28))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (30))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (22))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 2); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  x[0] = (uint32_t)(0xc5ULL);
  x[1] = (uint32_t)(0x70ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (46))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (24))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomOffsetEii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 4), 4); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (144))), 4); x[28] = (uint64_t)t; }
  goto L_5c5254;
L_5c59a8:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (81))), &t, 1); }
  goto L_5c5254;
L_5c59b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (272))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (300))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (276))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (296))), &t, 4); }
  if ((fz || fn != fv)) goto L_5c59e0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (2210))), 1); x[8] = (uint64_t)t; }
  x[0] = x[23];
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (2210))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5c59e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c5a14;
  sp = sp + (736);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_5c5a14:;
  abort();
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5358cUL)), &t, 1); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5c4fd8(0x5c4fd8UL, (void *)&asm_5c4fd8);
