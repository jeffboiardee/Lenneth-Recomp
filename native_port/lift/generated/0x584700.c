#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field15TreasureProcessEP10ACTIONDATA @ 0x484700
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

static lift_x01 asm_484700(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  if (x[0] == 0) goto L_485ea4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 9) & 1) != 0) goto L_485ea4;
  x[14] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14] + (8)), 1); x[9] = (uint64_t)t; }
  x[14] = x[14] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2098UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac24a0UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4458UL)), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[15] = (uint64_t)t; }
  x[19] = x[0];
  x[8] = (uint32_t)((uint32_t)x[9]);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_484810;
  x[8] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (120))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (114))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (64))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4847b8;
  x[12] = 0ULL;
  x[11] = x[28] + (8);
L_484790:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xfadULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4847b0;
  x[12] = x[12] + (1);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (16);
  if (!fc) goto L_484790;
  goto L_4847b8;
L_4847b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (-8))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (88))), &t, 8); }
L_4847b8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (110))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[10] << 1);
  x[10] = x[11] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-2))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (121))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (122))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_484810;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 3));
  x[10] = x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[12] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0x7ULL);
  x[12] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)((uint32_t)x[12] << ((uint32_t)x[11] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_484810;
  x[8] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[14]), &t, 1); }
L_484810:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (119))), 1); x[25] = (uint64_t)t; }
  x[23] = x[19] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[26] = (uint64_t)t; }
  x[9] = (uint32_t)(0x118ULL);
  x[21] = x[26] + x[25] * x[9];
  x[27] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27] + (192)), 2); x[9] = (uint64_t)t; }
  x[27] = x[27] + (192);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((sp + (88))), &t, 8); }
  if ((uint32_t)x[9] == 0) goto L_484920;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[10] = x[26] + x[25] * x[10];
  x[12] = (uint32_t)(0x8080ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (267))), &t, 1); }
  x[9] = x[10] + (265);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[9]), &t, 2); }
  if ((((uint32_t)x[11] >> 7) & 1) == 0) goto L_4848e4;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xcULL);
  if ((uint32_t)x[8] != 0) goto L_4848e4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (100))), 1); x[11] = (uint64_t)t; }
  x[8] = x[10] + (267);
  x[10] = x[10] + (266);
  if ((uint32_t)x[11] == 0) goto L_4848ac;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4848ac;
  x[11] = (uint32_t)(0xffULL);
  x[12] = (uint32_t)(0x40ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[10]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[8]), &t, 1); }
L_4848ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (102))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4848e4;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3fULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (-31));
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4848e4;
  x[11] = (uint32_t)(0xffULL);
  x[12] = (uint32_t)(0x40ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[8]), &t, 1); }
L_4848e4:;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (176))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (236))), 4); x[22] = (uint64_t)t; }
  x[0] = x[21];
  x[20] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a790cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CharacterQueueEP8CHARDATA
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x49a570UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10EventCheckEP8CHARDATA
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43e8a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11AttribCheckEP8CHARDATA
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_48492c;
  goto L_4849d0;
L_484920:;
  x[20] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0ULL);
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_4849d0;
L_48492c:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffdfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[14]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_4849d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (272))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4849d0;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_4849d0;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (272))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4849d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_484998;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_484990;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4849a0;
  x[8] = (uint32_t)(0x1bULL);
  goto L_48499c;
L_484990:;
  x[8] = (uint32_t)(0x1dULL);
  goto L_48499c;
L_484998:;
  x[8] = (uint32_t)(0x1ULL);
L_48499c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (120))), &t, 1); }
L_4849a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  x[11] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  x[10] = x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x20ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 4); }
L_4849d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (99))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (72))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_484e14;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4849f4;
  if ((uint32_t)x[8] != 0) goto L_484e14;
L_4849f4:;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_484a14;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (249))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_484a34;
L_484a14:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_484e14;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (176))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_484a64;
  goto L_484e14;
L_484a34:;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (236))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ (uint32_t)x[22]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_484a64;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_484e14;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (176))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_484a14;
L_484a64:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_484c58;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3758UL)), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[10] = x[0];
  x[9] = (uint32_t)(0x118ULL);
  x[11] = x[0] + (88);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (24)), &t, 16); }
  x[10] = x[10] + (24);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (72))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (40))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(sp), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (56))), &t, 16); }
  x[8] = x[26] + x[25] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] + (152);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (48))), &t, 8); }
  x[10] = x[8] + (156);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (40))), &t, 8); }
  x[10] = x[8] + (176);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (32))), &t, 8); }
  x[10] = x[8] + (236);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  x[10] = x[8] + (276);
  x[28] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (24))), &t, 8); }
  x[10] = x[8] + (198);
  x[22] = x[8] + (197);
  x[24] = x[9] + (2240);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_484b14;
L_484afc:;
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x50ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[24] + (280);
  if (fz) goto L_484c40;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_484afc;
L_484b14:;
  x[1] = (uint32_t)(0xfacULL);
  x[0] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a3c50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetCharacterEci
  x[1] = (uint32_t)((uint32_t)x[28] + (17));
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[8] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0xaaabULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[8] = x[8] >> 36;
  x[9] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-3072));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[24] + (152))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[8] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[0] & 0xfULL) << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[24] + (156))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[8] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { double a = lift_f32(v[8]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  if (!fn) goto L_484bc4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-368));
  x[20] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[28];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 2))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[9] = (uint32_t)(0xfffffffffffffe00ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  goto L_484be8;
L_484bc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  x[20] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[28];
  v[0] = (u128)(uint64_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 2))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_484be8;
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (x[20] << 2))), &t, 4); }
L_484be8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (248))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[24] + (176))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (248))), &t, 4); }
  x[8] = (uint32_t)(0x2eULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  x[8] = (uint32_t)(0x47ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (202))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (198))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (197))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[8] + (x[20] << 3))), &t, 8); }
  if ((!fz && fn == fv)) goto L_484c40;
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  goto L_484afc;
L_484c40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac24a0UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[23] = (uint64_t)t; }
L_484c58:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_484cc8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2f30UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x19ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[8] = (uint32_t)(0x118ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[8] = x[26] + x[25] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (198))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (197))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 2); }
L_484cc8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2098UL)), 8); x[24] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_484db4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (102))), 1); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0x851fULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[8] = x[8] >> 37;
  x[9] = (uint32_t)(0x64ULL);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_484dc0;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[27]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b20UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (122))), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0x118ULL);
  x[9] = x[26] + x[25] * x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (32))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (198))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (197))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 4));
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (152))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (160))), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (156))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (164))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (26))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[11] << ((uint32_t)x[8] & 31));
  x[9] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  goto L_485ea4;
L_484db4:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[27]), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_484e14;
L_484dc0:;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (202))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x40ULL);
  x[1] = (uint32_t)(0xfadULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x3fULL) | (((uint32_t)x[10] >> 0) & 0x3fULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (248))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (202))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (122))), 1); x[2] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a72acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field9SetMotionEP8CHARDATAic
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1cULL);
  x[10] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (120))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (115))), &t, 1); }
L_484e14:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  x[23] = x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23] + (120)), 1); x[8] = (uint64_t)t; }
  x[23] = x[23] + (120);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x23ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_485bf4;
  x[10] = 0x484e54ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904700UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[20] = (uint64_t)t; }
  x[22] = x[0];
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904700UL);
  switch (x[10]) { case 0x484e54ULL: goto L_484e54; case 0x484f04ULL: goto L_484f04; case 0x484f70ULL: goto L_484f70; case 0x484f80ULL: goto L_484f80; case 0x485024ULL: goto L_485024; case 0x48503cULL: goto L_48503c; case 0x485138ULL: goto L_485138; case 0x485164ULL: goto L_485164; case 0x485194ULL: goto L_485194; case 0x4851dcULL: goto L_4851dc; case 0x485240ULL: goto L_485240; case 0x4852bcULL: goto L_4852bc; case 0x4852f0ULL: goto L_4852f0; case 0x485328ULL: goto L_485328; case 0x485340ULL: goto L_485340; case 0x48534cULL: goto L_48534c; case 0x485440ULL: goto L_485440; case 0x485474ULL: goto L_485474; case 0x4854dcULL: goto L_4854dc; case 0x485528ULL: goto L_485528; case 0x4855f0ULL: goto L_4855f0; case 0x485bf4ULL: goto L_485bf4; default: abort(); }  // jump table
L_484e54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[20] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (99))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[1] = (uint32_t)((uint32_t)x[8] + (1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  x[9] = (uint32_t)(0x118ULL);
  x[9] = x[26] + x[25] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (99))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (152))) + 4), 4); v[1] = (u128)t; }
  x[10] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  x[9] = (uint32_t)(0x55ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[0] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (100))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (98))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_485638;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (101))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_485638;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0x851fULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x51eb0000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (101))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[11] = x[8] >> 37;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x64ULL);
  x[9] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[11] * (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_485758;
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 1); }
  goto L_485648;
L_484f04:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x21ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_484f44;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_485bf4;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  if (!fz) goto L_485bf4;
  x[0] = (uint32_t)(0x7ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_484f44:;
  if (x[22] != 0) goto L_485bf4;
  x[8] = (uint32_t)(0x13ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39d8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (101))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x22ULL);
  goto L_485620;
L_484f70:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_485340;
  goto L_485bf4;
L_484f80:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[20] = (uint64_t)t; }
  if (x[0] == 0) goto L_485ea4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (100))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_485be0;
  x[10] = 0x484fc0ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904748UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[22] = x[0];
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904748UL);
  switch (x[10]) { case 0x484fc0ULL: goto L_484fc0; case 0x485ab0ULL: goto L_485ab0; case 0x485abcULL: goto L_485abc; case 0x485ac8ULL: goto L_485ac8; case 0x485adcULL: goto L_485adc; case 0x485af0ULL: goto L_485af0; case 0x485afcULL: goto L_485afc; default: abort(); }  // jump table
L_484fc0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac46b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (100))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (88))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (100))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (472))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_485b10;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (752))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_485b24;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1032))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_48501c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1312))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_485b34;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1592))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_485b4c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1872))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_485b54;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2152))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_485b5c;
L_48501c:;
  x[0] = (uint32_t)(0x3ULL);
  goto L_485b60;
L_485024:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_485bf4;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  goto L_485bf4;
L_48503c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4850fc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  if (!fz) goto L_4850fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (103))), 1); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0ec8UL)), 8); x[21] = (uint64_t)t; }
  if (x[0] == 0) goto L_48508c;
  x[8] = (uint32_t)(0x70ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (32))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 2); }
L_48508c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_4850a4;
  x[8] = (uint32_t)(0x70ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (32))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 2); }
L_4850a4:;
  x[8] = (uint32_t)(0x118ULL);
  x[20] = x[26] + x[25] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[8] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x86ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
  x[0] = (uint32_t)(0x87ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffcULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
L_4850fc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_485bf4;
  x[8] = (uint32_t)(0x24ULL);
  x[0] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)(0x30ULL);
  x[2] = (uint32_t)(0x20ULL);
  x[3] = (uint32_t)(0xe0ULL);
  x[4] = (uint32_t)(0x2aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x455b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager18setTreasureMessageEiiiii
  x[0] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  goto L_485bf4;
L_485138:;
  if (x[22] != 0) goto L_485bf4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4858d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_4858a0;
  x[8] = (uint32_t)(0x20ULL);
  goto L_4858d8;
L_485164:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  if (!fz) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  goto L_485bf4;
L_485194:;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (245))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (98))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_485bf4;
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x1eULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (112))), &t, 2); }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4859c4;
  x[9] = (uint32_t)(0x11ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (120))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (112))), &t, 2); }
  goto L_485bf4;
L_4851dc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_485bf4;
  x[21] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21] + (96)), 8); x[0] = (uint64_t)t; }
  x[21] = x[21] + (96);
  free((void *)x[0]);
  x[1] = (uint32_t)(0x8ceULL);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[21]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD16OpenReadMallocRqEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_485b18;
  x[8] = (uint32_t)(0x15ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  goto L_485bf4;
L_485240:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10IsTransferEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver9StopMusicEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 8); x[22] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8ceULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD9GetLengthEi
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x8ceULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa188UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19checkFileChangeListEi
  x[5] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13SendMusicWaveEPhjP11CPSCallbackji
  x[8] = (uint32_t)(0x16ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (120))), &t, 1); }
  goto L_485bf4;
L_4852bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (94))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4852d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (105))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4856cc;
L_4852d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x12ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_485850;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  goto L_485850;
L_4852f0:;
  if (x[22] != 0) goto L_485bf4;
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x20ULL);
  x[2] = (uint32_t)(0x20ULL);
  x[3] = (uint32_t)(0x100ULL);
  x[4] = (uint32_t)(0x46ULL);
  x[20] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x455b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager18setTreasureMessageEiiiii
  x[0] = (uint32_t)(0xdULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(x[23]), &t, 1); }
  goto L_485bf4;
L_485328:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  if ((!fz && fn == fv)) goto L_485bf4;
L_485340:;
  x[8] = (uint32_t)(0x1eULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  goto L_485bf4;
L_48534c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  if ((fn != fv)) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[21] = (uint64_t)t; }
  x[22] = x[10] + (6);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_4853a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffdfULL);
  x[0] = (uint32_t)(0x7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager10releaseCFMEj
L_4853a8:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager10releaseCFMEj
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); v[2] = (u128)t; }
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[21] + x[22] * x[8];
  x[9] = (uint32_t)(0x3b800000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  x[8] = (uint32_t)(0xffffffffc2b00000ULL);
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_485404;
  x[8] = (uint32_t)(0x42000000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
L_485404:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[21] = (uint64_t)t; }
  x[1] = (uint32_t)(0x20ULL);
  x[3] = (uint32_t)(0x100ULL);
  x[4] = (uint32_t)(0xcULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (90))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x455b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager18setTreasureMessageEiiiii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[0]), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (94))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_485798;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (105))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_4857ec;
  x[0] = (uint32_t)(0x7ULL);
  goto L_48579c;
L_485440:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (110))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  if ((uint32_t)x[9] == 0) goto L_485464;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (105))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_485720;
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_485818;
L_485464:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_485824;
  goto L_485bf4;
L_485474:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10IsTransferEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_485bf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ae0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_485ec8;
L_4854a4:;
  x[22] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22] + (96)), 8); x[8] = (uint64_t)t; }
  x[22] = x[22] + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[13] = (uint64_t)t; }
  if (x[8] == 0) goto L_485888;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[10] = x[21] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 8); x[11] = (uint64_t)t; }
  x[10] = x[10] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_485870;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  x[11] = x[11] + (8);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  goto L_485884;
L_4854dc:;
  if (x[22] != 0) goto L_485bf4;
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x40ULL);
  x[2] = (uint32_t)(0x20ULL);
  x[3] = (uint32_t)(0xc0ULL);
  x[4] = (uint32_t)(0x38ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x455b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager18setTreasureMessageEiiiii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  x[22] = x[0];
  x[9] = (uint32_t)(0x21ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[0]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  x[10] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 1); }
L_485528:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x6000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_485654;
  if ((((uint32_t)x[8] >> 14) & 1) == 0) goto L_485bf4;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffbfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[9] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfdffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 2); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager10releaseCFMEj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1f4ULL);
  x[11] = (uint32_t)(0xc9ffULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x3b9a0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + (100));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (40))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[20] = (uint64_t)t; }
  if ((uint32_t)x[21] == 0) goto L_4857b8;
  x[0] = (uint32_t)(0x6ULL);
  x[1] = (uint32_t)(0x30ULL);
  x[2] = (uint32_t)(0x20ULL);
  x[3] = (uint32_t)(0xe0ULL);
  x[4] = (uint32_t)(0x2aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x455b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager18setTreasureMessageEiiiii
  x[8] = (uint32_t)(0x22ULL);
  x[9] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (120))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (112))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1462))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-5));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)((uint32_t)x[10] >> 15));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1462))), &t, 2); }
  goto L_485bf4;
L_4855f0:;
  if (x[22] != 0) goto L_485bf4;
  x[8] = (uint32_t)(0x13ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (94))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39d8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (101))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x2ULL);
L_485620:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[10] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (100))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (101))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
  goto L_485bf4;
L_485638:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
L_485648:;
  x[8] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  goto L_485bf4;
L_485654:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (14))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_485668;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4857ac;
L_485668:;
  x[10] = (uint32_t)((uint32_t)x[8] & 0xfffeffffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (4))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (4))) + 4), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | 0x2000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[22]), &t, 4); }
  x[10] = (uint32_t)(0x2050000ULL);
  x[11] = (uint32_t)((uint32_t)x[9] + (-1));
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (12))), &t, 4); }
  if (fz) goto L_485bf4;
  x[10] = (uint32_t)((uint32_t)x[9] & 0x3fULL);
  x[10] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_485a20;
  x[10] = (uint32_t)((uint32_t)x[9]);
L_4856a8:;
  x[9] = (uint32_t)((uint32_t)x[10] & 0x3fULL);
  x[11] = x[22] + (x[9] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (635))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[9] = (uint32_t)((uint32_t)x[12] + (-2));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (635))), &t, 1); }
  if (!fz) goto L_4856a8;
  goto L_485bf4;
L_4856cc:;
  x[0] = (uint32_t)(0x8ceULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD9GetLengthEi
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (96))), &t, 8); }
  if (x[0] == 0) goto L_485844;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[1] = (uint32_t)(0x1eULL);
  x[10] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8ef8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver12FadeOutMusicEs
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  goto L_485850;
L_485720:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f78c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CRISoundManager_isPlayBGM
  if ((uint32_t)x[0] != 0) goto L_485bf4;
  x[8] = (uint32_t)(0x1fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffdfffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffdffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  goto L_485bf4;
L_485758:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (100))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_485648;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x21ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (98))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  goto L_485648;
L_485798:;
  x[0] = (uint32_t)(0x4ULL);
L_48579c:;
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  goto L_4857fc;
L_4857ac:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  goto L_485bf4;
L_4857b8:;
  x[8] = (uint32_t)(0x23ULL);
  x[9] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (120))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (112))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1462))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x64ULL);
  x[9] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9] + 1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1462))), &t, 2); }
  goto L_485bf4;
L_4857ec:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[0]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8a34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10StartMusicEi
L_4857fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x17ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  goto L_485bf4;
L_485818:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x98ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_485bf4;
L_485824:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x13ULL);
  x[10] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffdfffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (120))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (112))), &t, 2); }
  goto L_485bf4;
L_485844:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x12ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
L_485850:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_485864;
  x[9] = (uint32_t)(0x1fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (112))), &t, 2); }
L_485864:;
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_485bf4;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  goto L_485a14;
L_485870:;
  x[8] = (uint32_t)(0x18ULL);
  x[0] = x[21] + x[9] * x[8];
  x[1] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[13] = (uint64_t)t; }
L_485884:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[22]), &t, 8); }
L_485888:;
  x[8] = (uint32_t)(0x12ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_485bf4;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  goto L_485a14;
L_4858a0:;
  x[8] = (uint32_t)(0x118ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[27]), &t, 2); }
  x[8] = x[26] + x[25] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x45600000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (156))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (8))), &t, 1); }
L_4858d4:;
  if ((uint32_t)x[8] == 0) goto L_4858e4;
L_4858d8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  goto L_485bf4;
L_4858e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)t; }
  x[11] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffdfULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffff7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48675cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field19AllFreeTreasureDataEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[20] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (98))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[23]), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[11] << ((uint32_t)x[8] & 31));
  x[9] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (94))), 2); x[0] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4859a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4458UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[9] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 1);
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0x1ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-1))), 1); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe3b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z7SetItemiiib
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (94))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x248ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4859a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b70UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_485f58;
L_485994:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac59b8UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x90477cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30152cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib21Lib_GameCenterManager16SetAchievementIDEPKc
L_4859a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 1); }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_485bf4;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_485bf4;
L_4859c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (100))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)t; }
  if (fz) goto L_485a00;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffdfULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 4); }
  x[12] = x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffff7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 4); }
L_485a00:;
  x[10] = (uint32_t)(0x18ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x8000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[23]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 4); }
L_485a14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  goto L_485bf4;
L_485a20:;
  x[13] = (uint32_t)(~(uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[10] & 0x3fULL);
  x[13] = (uint32_t)((uint32_t)x[13] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_485b3c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_485b44;
  x[12] = (uint32_t)((uint32_t)x[9] << 5);
  x[12] = x[12] & 0x7e0ULL;
  x[12] = x[12] + x[22];
  x[12] = x[12] + (635);
  x[10] = x[10] << 5;
  x[12] = ~x[12];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_485b2c;
  x[12] = (uint32_t)((uint32_t)x[11] & 0xfffffffeULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[12]);
L_485a68:;
  x[14] = (uint32_t)((uint32_t)x[9] + (1));
  x[15] = (uint32_t)((uint32_t)x[9] & 0x3fULL);
  x[16] = x[22] + (608);
  x[14] = (uint32_t)((uint32_t)x[14] & 0x3fULL);
  x[15] = x[16] + (x[15] << 5);
  x[14] = x[16] + (x[14] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (27))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (27))), 1); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[13] = (uint32_t)x[13];
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  x[16] = (uint32_t)((uint32_t)x[16] + (-2));
  x[17] = (uint32_t)((uint32_t)x[17] + (-2));
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (27))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[14] + (27))), &t, 1); }
  if (!fz) goto L_485a68;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4856a8;
  goto L_485bf4;
L_485ab0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac09c0UL)), 8); x[8] = (uint64_t)t; }
  goto L_485ad0;
L_485abc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2bc8UL)), 8); x[8] = (uint64_t)t; }
  goto L_485ad0;
L_485ac8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d98UL)), 8); x[8] = (uint64_t)t; }
L_485ad0:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[22] + (24))), &t, 8); }
  goto L_485bd4;
L_485adc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac15e0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((x[22] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[22] + (24))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  goto L_485be0;
L_485af0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0508UL)), 8); x[8] = (uint64_t)t; }
  goto L_485b04;
L_485afc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2bf8UL)), 8); x[8] = (uint64_t)t; }
L_485b04:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[22] + (24))), &t, 8); }
  goto L_485be0;
L_485b10:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_485b60;
L_485b18:;
  x[8] = (uint32_t)(0x12ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  goto L_485bf4;
L_485b24:;
  x[0] = (uint32_t)(0x2ULL);
  goto L_485b60;
L_485b2c:;
  x[10] = (uint32_t)((uint32_t)x[9]);
  goto L_4856a8;
L_485b34:;
  x[0] = (uint32_t)(0x4ULL);
  goto L_485b60;
L_485b3c:;
  x[10] = (uint32_t)((uint32_t)x[9]);
  goto L_4856a8;
L_485b44:;
  x[10] = (uint32_t)((uint32_t)x[9]);
  goto L_4856a8;
L_485b4c:;
  x[0] = (uint32_t)(0x5ULL);
  goto L_485b60;
L_485b54:;
  x[0] = (uint32_t)(0x6ULL);
  goto L_485b60;
L_485b5c:;
  x[0] = (uint32_t)(0x7ULL);
L_485b60:;
  x[1] = (uint32_t)(0xfacULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a3c50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetCharacterEci
  x[1] = (uint32_t)(0xfULL);
  x[2] = (uint32_t)(0x1ULL);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[26] + x[25] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (262))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffffc5800000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[10]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (262))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (152))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (244))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (244))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); v[1] = (u128)t; }
  x[8] = x[21] + (265);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (267))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffcULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (244))), &t, 4); }
  x[9] = (uint32_t)(0x9ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | 0x4ULL);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (248))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[21] + (156))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (197))), &t, 1); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[22] + (40))), &t, 8); }
L_485bd4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffff7fffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
L_485be0:;
  x[8] = (uint32_t)(0x3cULL);
  x[9] = (uint32_t)(0x19ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (114))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (120))), &t, 1); }
L_485bf4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (94))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_485c14;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_485c14;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x488b54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14DrawItemSymbolEP10ACTIONDATA
L_485c14:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (98))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_485c58;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_485c58;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_485c58;
  x[0] = x[19] + (64);
  x[1] = (uint32_t)(0xe19ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_485e84;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (98))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfcULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (98))), &t, 1); }
L_485c58:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (98))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1710UL)), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_485c74;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_485cec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (98))), 1); x[8] = (uint64_t)t; }
L_485c74:;
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_485ea4;
L_485c78:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x2000ULL);
  x[1] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc628UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN16CSplitDecompress6DecodeEP8COMPINFOi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_485ea4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (114))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (114))), &t, 1); }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (64))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[9] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_485e24;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[11] = (uint64_t)t; }
  x[10] = 0ULL;
L_485ccc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xfb2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_485e28;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (48);
  if (!fc) goto L_485ccc;
  goto L_485e28;
L_485cec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[9] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffdfffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = x[8] + (8);
  x[0] = x[8] + x[9];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[19] + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[19] + (72))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feaa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress19AllocExtractBufferNEPK10COMPHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39a0UL)), 8); x[21] = (uint64_t)t; }
  x[1] = x[0];
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (72))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (72))) + 8), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (8);
  x[9] = x[9] + x[10];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[19] + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[19] + (72))) + 8), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_485d80;
  x[9] = 0ULL;
  x[10] = x[28] + (8);
L_485d60:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xfb2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_485d84;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (16);
  if (!fc) goto L_485d60;
  goto L_485d84;
L_485d80:;
  x[9] = (uint32_t)(0ULL);
L_485d84:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9]);
  x[11] = x[11] << 4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[28] + (x[11] << 0))), &t, 8); }
  if (!fz) goto L_485db4;
  x[9] = x[28] + (x[8] << 4);
  x[10] = (uint32_t)(0xfb2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (10))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
L_485db4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feaa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress19AllocExtractBufferNEPK10COMPHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1df0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  if (x[0] == 0) goto L_485e00;
  x[3] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[2] = (uint64_t)t; }
  x[1] = x[22];
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc584UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN16CSplitDecompress10InitDecodeEP8COMPINFOP10COMPHEADERPhi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (114))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffff9ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (114))), &t, 1); }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_485c78;
  goto L_485ea4;
L_485e00:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[8] = (uint32_t)(0x10ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (64))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (114))), &t, 1); }
  goto L_485ea4;
L_485e24:;
  x[10] = (uint32_t)(0ULL);
L_485e28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1df0UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x30ULL);
  x[13] = x[9] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[13] + (8))), &t, 8); }
  if (!fz) goto L_485e60;
  x[8] = x[9] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (40))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4465a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field23RealTexturePaletteSetupEv
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 1); }
L_485e60:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); v[8] = (u128)t; }
  sp = sp + (192);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4462bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14SetPaletteDataEv
  return lift_x01{x[0], x[1]};
L_485e84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1df0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39a0UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x10ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (98))), &t, 1); }
L_485ea4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); v[8] = (u128)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_485ec8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ae0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_4854a4;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[21]), &t, 16); }
  x[1] = (uint32_t)(0x80ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e30c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE8__appendEm
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (24))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (24))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[10] >> 3);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x80ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_485f1c;
  x[8] = (uint32_t)(0x80ULL);
  x[1] = x[8] - x[9];
  x[0] = x[21] + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e30c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE8__appendEm
  goto L_485f2c;
L_485f1c:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x400ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_485f2c;
  x[8] = x[8] + (1024);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[21] + (32))), &t, 8); }
L_485f2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b50UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ae0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_4854a4;
L_485f58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b70UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_485994;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac59b8UL)), 8); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)(0x420ULL);
  x[1] = (uint32_t)(0ULL);
  x[0] = x[21] + (8);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3408UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[21];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b70UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_485994;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_484700(0x484700UL, (void *)&asm_484700);
