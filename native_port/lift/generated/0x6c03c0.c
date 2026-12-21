#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5c03c0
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

static lift_x01 asm_5c03c0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9199acUL)), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9199bcUL)), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (80))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc53508UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc53518UL);
  if ((uint32_t)x[8] == 0) goto L_5c048c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5c048c;
  x[1] = sp + (76);
  x[2] = sp + (72);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = x[25] << 2;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (x[11] << 0))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (x[11] << 0))), &t, 4); }
L_5c048c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc53548UL);
  if ((fc && !fz)) goto L_5c075c;
  x[10] = 0x5c04c0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9198fdUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9198fdUL);
  switch (x[10]) { case 0x5c04c0ULL: goto L_5c04c0; case 0x5c0500ULL: goto L_5c0500; case 0x5c0528ULL: goto L_5c0528; case 0x5c0658ULL: goto L_5c0658; case 0x5c0728ULL: goto L_5c0728; default: abort(); }  // jump table
L_5c04c0:;
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x564ULL);
  x[3] = (uint32_t)(0x50ULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (x[25] << 2))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x5c18b4ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  x[9] = 0x5c18b4ULL;
  goto L_5c0790;
L_5c0500:;
  x[8] = x[25] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (x[8] << 0))), &t, 4); }
  if (!fn) goto L_5c0798;
  x[1] = (uint32_t)(0x15ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  goto L_5c0754;
L_5c0528:;
  x[8] = x[25] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  x[28] = x[25] << 2;
  x[9] = (uint32_t)((uint32_t)x[9] + (18));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (x[8] << 0))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xcccdULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[8] = x[8] >> 35;
  x[9] = (uint32_t)(0xaULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c05bc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[28] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[28] << 0))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)((uint32_t)x[8] >> 8);
  x[1] = (uint32_t)((uint32_t)x[9] >> 8);
  x[8] = (uint32_t)(0x24ULL);
  x[4] = (uint32_t)(0x2cULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0xaULL);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
L_5c05bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5c0798;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[28] << 0))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x8cULL);
  x[3] = (uint32_t)(0x70ULL);
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[4] = (uint32_t)(0xfffaULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0x62ULL);
  x[3] = (uint32_t)(0x70ULL);
  x[4] = (uint32_t)(0xfff9ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[2] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9199ecUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x1300ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53528UL) + (x[28] << 0))), &t, 4); }
  x[9] = (uint32_t)(0xfffffffffffff8e0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53538UL) + (x[28] << 0))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (86))), &t, 2); }
  goto L_5c0788;
L_5c0658:;
  x[21] = x[25] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53528UL) + (x[21] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[21] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53538UL) + (x[21] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[21] << 0))), 4); x[11] = (uint64_t)t; }
  x[4] = sp + (80);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (x[21] << 0))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (x[21] << 0))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = x[20];
  x[5] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[21] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[21] << 0))), 4); x[9] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5c077c;
  x[1] = (uint32_t)(0x8ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xe0ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[21] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[21] << 0))), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0xb8ULL);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[8] = (uint32_t)(0x37ULL);
  x[9] = (uint32_t)(0xeULL);
  x[4] = (uint32_t)(0x24ULL);
  x[5] = (uint32_t)(0xbULL);
  x[6] = (uint32_t)(0x90ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[8] = (uint32_t)(0x300ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (x[21] << 0))), &t, 4); }
  goto L_5c0788;
L_5c0728:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5c0798;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[25] << 2))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9199c4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
L_5c0754:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  goto L_5c0790;
L_5c075c:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_5c0798;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_5c0798;
L_5c077c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[25] << 2))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_5c0798;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (x[25] << 2))), &t, 4); }
L_5c0788:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
L_5c0790:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5c0798:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[25] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5c0974;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] << 2;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[20] << 0))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[20] << 0))), 4); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[10] >> 8);
  x[8] = x[8] + (x[9] << 3);
  x[1] = (uint32_t)((uint32_t)x[11] >> 8);
  x[3] = sp + (76);
  x[4] = sp + (72);
  x[5] = sp + (68);
  x[19] = x[8] + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[20] << 0))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0xaULL);
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  x[21] = (uint32_t)((uint32_t)x[20] + (64));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[27] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[0]);
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[23]);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)(0x80ULL);
  x[24] = (uint32_t)(0xdcULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[27] : (uint64_t)((uint32_t)x[23]));
  x[25] = (uint32_t)(0xd0ULL);
  x[3] = (uint32_t)((uint32_t)x[8] >> 10);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[24]);
  x[26] = (uint32_t)(0xf0ULL);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  x[14] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[26]);
  x[12] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[8]));
  x[14] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  x[12] = (uint32_t)((uint32_t)x[12] << 4);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (72))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(((uint32_t)x[13] >> 3) & 0x1ffffffULL);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[13] = (uint32_t)((uint32_t)x[12] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[8] = (uint32_t)((uint32_t)x[8] >> 7);
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  x[27] = (uint32_t)(0x3ULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  x[0] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[28] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[0]);
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[28]);
  x[9] = (uint32_t)(0xaaabULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[23]));
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[24]);
  x[11] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[25]);
  x[3] = x[8] >> 41;
  x[8] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[26]);
  x[13] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 2));
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[12] + (127));
  x[13] = (uint32_t)((uint32_t)x[13] << 4);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (72))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[13] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[4] = (uint32_t)(((uint32_t)x[14] >> 3) & 0x1ffffffULL);
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[8] = (uint32_t)((uint32_t)x[8] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
L_5c0974:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c09a4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_5c09a4:;
  abort();
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (226))), 1); x[21] = (uint64_t)t; }
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5c0a3c;
  x[10] = 0x5c09f8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x919902UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x919902UL);
  switch (x[10]) { case 0x5c09f8ULL: goto L_5c09f8; case 0x5c0a64ULL: goto L_5c0a64; case 0x5c0b60ULL: goto L_5c0b60; case 0x5c0c64ULL: goto L_5c0c64; case 0x5c0cd0ULL: goto L_5c0cd0; default: abort(); }  // jump table
L_5c09f8:;
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x565ULL);
  x[3] = (uint32_t)(0x50ULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x5c18b4ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  x[9] = 0x5c18b4ULL;
  goto L_5c0d00;
L_5c0a3c:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5c0d08;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_5c0d08;
L_5c0a64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5c0d08;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x86ULL);
  x[3] = (uint32_t)(0x48ULL);
  x[4] = (uint32_t)(0xffeeULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0xb2ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0x6ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_5c0ae4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c0ac8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
L_5c0ac8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5c0ae4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5c0b58;
  x[9] = (uint32_t)(0x80ULL);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(0x5c1478ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x60ULL);
  x[21] = (uint32_t)(0x1ULL);
  x[8] = 0x5c1478ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x1003ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  x[8] = (uint32_t)(0x91bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 2); }
  x[8] = (uint32_t)(0x2080ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x1f300000ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (35))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (56))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (64))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (88))), &t, 4); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (72))), &t, 8); }
L_5c0b58:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  goto L_5c0d00;
L_5c0b60:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c0d08;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_5c0bb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c0b98;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (16))), &t, 8); }
L_5c0b98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5c0bb4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5c0c30;
  x[9] = (uint32_t)(0x80ULL);
  x[21] = x[0];
  { uint64_t t = (uint64_t)(0x5c1478ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x80ULL);
  x[22] = (uint32_t)(0x1ULL);
  x[8] = 0x5c1478ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x1004ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (10))), &t, 2); }
  x[8] = (uint32_t)(0xc30ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 2); }
  x[8] = (uint32_t)(0x2080ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x1f300000ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (35))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (56))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (64))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (88))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (96))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (120))), &t, 4); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[20] + (72))), &t, 8); }
L_5c0c30:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5c0c44;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5c0c44:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x919a18UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  goto L_5c0cf8;
L_5c0c64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c0d08;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5c0c90;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5c0c90:;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5c0cf8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)(((fn != fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9]));
  x[0] = x[19];
  x[1] = x[20];
  x[4] = (uint64_t)&LIFT_DATA_AT(0x919a00UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  goto L_5c0cf8;
L_5c0cd0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c0d08;
  x[1] = (uint32_t)(0x20ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
L_5c0cf8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
L_5c0d00:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5c0d08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5c03c0(0x5c03c0UL, (void *)&asm_5c03c0);
