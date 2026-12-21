#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16Draw_RotPolyGT4DP11CHAR_ACTIONPmiiiiPN8xpLibgte7SVECTORES4_P9STAND_TEXhhh @ 0x57a844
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

static lift_x01 asm_57a844(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-368);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  x[29] = sp + (352);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (16))), 8); x[24] = (uint64_t)t; }
  x[19] = x[7];
  x[21] = x[6];
  x[28] = (uint32_t)((uint32_t)x[5]);
  x[20] = (uint32_t)((uint32_t)x[4]);
  x[26] = (uint32_t)((uint32_t)x[3]);
  x[27] = (uint32_t)((uint32_t)x[2]);
  x[22] = x[1];
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (104);
  x[1] = x[29] + (-160);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (104))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (106))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (72))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (108))), &t, 2); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (7952))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x5556ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x55550000ULL);
  x[8] = x[8] * x[9];
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (80))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e35a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos210RRotMatrixEPKN8xpLibgte7SVECTOREPNS0_6MATRIXE
  x[0] = x[29] + (-160);
  x[1] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11TransMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = x[29] + (-160);
  x[1] = sp + (56);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11ScaleMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  x[0] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0238UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetTransMatrixEPKNS_6MATRIXE
  x[0] = (uint32_t)((uint32_t)x[27]);
  x[1] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomOffsetEii
  x[0] = sp + (96);
  x[1] = sp + (88);
  x[2] = sp + (52);
  x[3] = sp + (48);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (96))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (100))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (28))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[20] = x[0];
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (421))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2195))), 1); x[0] = (uint64_t)t; }
  x[1] = sp + (44);
  x[9] = x[8] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6512))), 2); x[9] = (uint64_t)t; }
  x[2] = sp + (40);
  x[3] = sp + (36);
  x[4] = sp + (32);
  x[8] = x[8] + (x[9] << 5);
  x[8] = x[8] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (5424))), 2); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[0] = (uint64_t)t; }
  x[2] = sp + (124);
  x[3] = sp + (120);
  x[4] = sp + (116);
  x[1] = x[24];
  x[19] = (uint32_t)((uint32_t)x[19] << 16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (116))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (124))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (7))), 1); x[12] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6464))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200000ULL);
  x[12] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-256));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  x[1] = x[24] + (14);
  x[2] = sp + (124);
  x[3] = sp + (120);
  x[4] = sp + (116);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (128))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (176))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (144))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (160))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (116))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (20))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (124))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (21))), 1); x[12] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6464))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200000ULL);
  x[12] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-256));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  x[1] = x[24] + (28);
  x[2] = sp + (124);
  x[3] = sp + (120);
  x[4] = sp + (116);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (132))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (180))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (148))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (164))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (116))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (34))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (124))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (35))), 1); x[12] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6464))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200000ULL);
  x[12] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-256));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  x[1] = x[24] + (42);
  x[2] = sp + (124);
  x[3] = sp + (120);
  x[4] = sp + (116);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (136))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (184))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (152))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (168))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (116))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (124))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (49))), 1); x[12] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6464))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200000ULL);
  x[12] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  x[10] = (uint32_t)((uint32_t)x[10] + (-256));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (188))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (156))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (172))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (140))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[1] = x[29] + (-128);
  x[2] = sp + (52);
  x[3] = sp + (48);
  x[0] = x[21];
  x[23] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[0] = x[21] + (8);
  x[1] = x[23] + (8);
  x[2] = sp + (52);
  x[3] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-126))), 2); x[9] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[28] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-120))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-118))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
  if ((fn != fv)) goto L_57ade0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (32))), 1); x[27] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (24))), 1); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (40))), 1); x[28] = (uint64_t)t; }
  x[8] = x[22] + (64);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  x[8] = x[22] + (-64);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[26]);
  x[11] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[28]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff00ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)((uint32_t)x[10] << 9);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff0000ULL);
  x[22] = x[23] + (16);
  x[23] = x[23] + (24);
  x[21] = x[21] + (24);
  x[19] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
L_57ac70:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (-10))), 2); x[9] = (uint64_t)t; }
  x[10] = sp + (176);
  x[0] = x[21] + (-8);
  x[2] = sp + (52);
  x[9] = x[9] & 0x3ULL;
  x[9] = x[9] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[3] = sp + (48);
  x[1] = x[22];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (16))), &t, 4); }
  x[10] = sp + (160);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (28))), &t, 4); }
  x[10] = sp + (144);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (40))), &t, 4); }
  x[10] = sp + (128);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3e000000ULL);
  x[10] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (52))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (20))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[26]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[27]);
  x[11] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[28]);
  x[12] = (uint32_t)((uint32_t)x[10] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] + (127));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] << 1);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff00ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 9);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff0000ULL);
  x[19] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (44))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[2] = sp + (52);
  x[3] = sp + (48);
  x[0] = x[21];
  x[1] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-110))), 2); x[9] = (uint64_t)t; }
  x[21] = x[21] + (16);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-102))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[24]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 1)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[10] = (uint64_t)t; }
  x[9] = ((!fz && fn == fv)) ? (uint64_t)x[9] : (uint64_t)(x[11]);
  x[11] = x[10] + (56);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[25] = (uint64_t)r; }
  x[25] = (uint32_t)x[25];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (48))), &t, 8); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (24))), &t, 4); }
  if (!fz) goto L_57ac70;
L_57ade0:;
  x[0] = (uint32_t)(0xc5ULL);
  x[1] = (uint32_t)(0x70ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomOffsetEii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_57ae24;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (368);
  return lift_x01{x[0], x[1]};
L_57ae24:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_57a844(0x57a844UL, (void *)&asm_57a844);
