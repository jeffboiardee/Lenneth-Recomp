#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z19Draw_AnimeSplineTexPv @ 0x516adc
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

static lift_x01 asm_516adc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-416);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  x[29] = sp + (400);
  x[9] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[8] = (uint64_t)t; }
  x[24] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (168))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (86))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_516b24;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (86))), &t, 2); }
  goto L_517324;
L_516b24:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (84))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (82))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (80))), 2); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (72))), 8); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (114))), 1); x[19] = (uint64_t)t; }
  x[3] = sp + (188);
  x[4] = sp + (184);
  x[5] = sp + (180);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (188))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (184))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomOffsetEii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (144))), &t, 8); }
  x[9] = (uint32_t)(0x5556ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x55550000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (160);
  x[1] = x[29] + (-192);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (7952))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[8] * x[9];
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (152))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (88))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (160))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (90))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (162))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (92))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (164))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e35a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos210RRotMatrixEPKN8xpLibgte7SVECTOREPNS0_6MATRIXE
  x[0] = x[29] + (-192);
  x[1] = sp + (144);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11TransMatrixEPNS_6MATRIXEPKNS_6VECTORE
  v[0] = ((u128)0x0ULL << 64) | 0x100000001000ULL;
  x[8] = (uint32_t)(0x1000ULL);
  x[0] = x[29] + (-192);
  x[1] = sp + (128);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (128))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (136))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11ScaleMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = x[29] + (-192);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  x[0] = x[29] + (-192);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0238UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetTransMatrixEPKNS_6MATRIXE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  if (x[9] == 0) goto L_516c30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  if (x[10] == 0) goto L_516c34;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  if ((fz || fn != fv)) goto L_516c50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[21] = (uint64_t)t; }
  x[8] = x[8] + (128);
  x[9] = x[8] + (x[9] << 3);
  x[8] = x[8] + (x[10] << 3);
  x[9] = x[9] + (x[21] << 3);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  goto L_516c68;
L_516c30:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
L_516c34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[21] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + (128);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = x[8] + (x[21] << 3);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  goto L_516c68;
L_516c50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[21] = (uint64_t)t; }
  x[8] = x[8] + (128);
  x[10] = x[8] + (x[10] << 3);
  x[8] = x[8] + (x[9] << 3);
  x[10] = x[10] + (x[21] << 3);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
L_516c68:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (104))), 4); x[8] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  x[1] = x[29] + (-160);
  x[2] = sp + (124);
  x[3] = sp + (120);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-128))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[29] + (-124))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (88))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (113))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5172a0;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[12] = (uint64_t)t; }
  x[9] = x[24] + (40);
  x[8] = -x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (16))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[19] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (60))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[12] & 0x7ULL);
  x[10] = (uint32_t)(0x8ULL);
  x[28] = (uint32_t)((uint32_t)x[19] + (2));
  x[11] = (uint32_t)((uint32_t)x[9] + (12));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x7ULL) | (((uint32_t)x[12] >> 0) & 0x7ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] << 3;
  x[20] = (uint32_t)(0ULL);
  x[26] = sp + (192);
  x[19] = (uint32_t)((uint32_t)x[28] << 1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (80))), &t, 8); }
  goto L_516d14;
L_516cf8:;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (18))), &t, 2); }
L_516d00:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (113))), 1); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  x[21] = x[21] + (40);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5172a0;
L_516d14:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_516cf8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (26))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_516cf8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (14))), &t, 2); }
  if ((fn != fv)) goto L_516d9c;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (26))), &t, 1); }
  if (fz) goto L_516d00;
  x[8] = x[8] & 0xffULL;
  x[9] = x[8] << 1;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (14))), &t, 2); }
  x[11] = x[25] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (20))), 2); x[12] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[8] = x[25] + x[8];
  x[10] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (22))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (25))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (23))), &t, 2); }
L_516d9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (23))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (21))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (25))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (30))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[8]);
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[9]);
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[10]);
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[16]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)(((uint32_t)x[15]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[15]) : 0);
  x[12] = (uint32_t)(((uint32_t)x[15]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[15]) : 0);
  x[10] = (uint32_t)(((uint32_t)x[15]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[15]) : 0);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[21] + (30))), &t, 1); }
  if (fz) goto L_516df8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[15] = (uint64_t)t; }
  goto L_516e3c;
L_516df8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (29))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (31))), 1); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[14] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (29))), &t, 1); }
  if ((!fc || fz)) goto L_516e20;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[15] = (uint64_t)t; }
  x[15] = x[14] + x[15];
  goto L_516e30;
L_516e20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 1); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[14] << 3))), 8); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (29))), &t, 1); }
L_516e30:;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[21]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (30))), &t, 1); }
L_516e3c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (96))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (92))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (100))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (26))), 1); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 4); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (27))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (108))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 8); x[8] = (uint64_t)t; }
  x[22] = 0ULL;
  x[23] = x[29] + (-160);
  x[24] = x[29] + (-128);
  x[27] = x[8] + x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (104))), &t, 4); }
  x[25] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[8]) : 0);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_516fc4;
L_516e94:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[9] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
L_516eac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (27))), 1); x[10] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[22]) & (uint64_t)(0x1ULL); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)(((uint32_t)x[25]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[25]) : 0);
  x[11] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[28]));
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[25]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[19] * (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2718UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)(((uint32_t)x[25]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[25]) : 0);
  x[2] = sp + (124);
  x[8] = x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3);
  x[10] = (uint32_t)(0x6ULL);
  x[9] = x[27] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (18))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[11] * (uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12] * (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[8] * (uint32_t)x[16]);
  x[14] = (uint32_t)((uint32_t)x[13] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[13] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[24]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15] * (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[16] * (uint32_t)x[8]);
  x[14] = (uint32_t)((uint32_t)x[13] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)(-((uint32_t)x[13] >> 8));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[24] + (2))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (22))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[14] * (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[15] * (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[3] = sp + (120);
  x[0] = x[24];
  x[1] = x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (4))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[26] + (x[22] << 2))), &t, 4); }
  x[22] = x[22] + (1);
  x[23] = x[23] + (8);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[24] + (8);
  if (fz) goto L_516fcc;
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_516e94;
L_516fc4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  goto L_516eac;
L_516fcc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[27] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (10))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  x[23] = x[27] + (20);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11] + (1));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8] + 1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (92))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (92))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11] + 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff00ULL) | (((uint32_t)x[12] << 8) & 0xff00ULL));
  x[8] = x[8] | 0x3ULL;
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff0000ULL) | (((uint32_t)x[13] << 16) & 0xff0000ULL));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  x[8] = (uint32_t)(0x2cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (8))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (21))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_517064;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (176))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (25))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (172))), &t, 2); }
  goto L_51707c;
L_517064:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[0] = (uint64_t)t; }
  x[2] = sp + (176);
  x[3] = sp + (172);
  x[4] = sp + (168);
  x[1] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
L_51707c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (10))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5170f4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  if (fz) goto L_5170c8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_517118;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x3ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (168))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6512))), 2); x[9] = (uint64_t)t; }
  goto L_5170e4;
L_5170c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x3ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (168))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6528))), 2); x[9] = (uint64_t)t; }
L_5170e4:;
  x[10] = x[8] + (x[10] << 1);
  x[11] = (uint32_t)(0x1940ULL);
  x[10] = x[10] + x[11];
  goto L_517154;
L_5170f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (168))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x1940ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + (x[9] << 1);
  x[10] = x[9] + x[10];
  x[9] = (uint32_t)(0x1ULL);
  goto L_517154;
L_517118:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (21))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if ((fc && !fz)) goto L_517140;
  x[10] = x[8] + (x[9] << 1);
  x[11] = (uint32_t)(0x1930ULL);
  x[10] = x[10] + x[11];
  goto L_517154;
L_517140:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (168))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x1940ULL);
  x[9] = x[8] + (x[9] << 1);
  x[10] = x[9] + x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[9] = (uint64_t)t; }
L_517154:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (23))), 1); x[11] = (uint64_t)t; }
  x[9] = x[8] + (x[9] << 5);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[11] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (20))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5424))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_517194;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[11] = (uint64_t)t; }
  x[11] = (x[11] >> 1) & 0x3ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9133a4UL) + (x[11] << 2))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x9133a4UL);
L_517194:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (172))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (176))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[15] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] << 8);
  x[9] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[9] << 16));
  x[14] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[10] << 16));
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (16))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (32))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-158))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-257));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-150))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (20))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-142))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (28))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-136))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-134))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[22] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[22] + (36))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[22] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[22] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[22]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 4), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 1)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_51727c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  goto L_516d00;
L_51727c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[12] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[12] << 0))), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (x[12] << 0))), &t, 8); }
  goto L_516d00;
L_5172a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (96))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (88))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (98))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (90))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (100))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (92))), 2); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (108))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (88))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (110))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (90))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[11] + (1));
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (92))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (108))), &t, 2); }
  if (!fz) goto L_517310;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[24] + (16))), &t, 8); }
L_517310:;
  x[0] = (uint32_t)(0xc5ULL);
  x[1] = (uint32_t)(0x70ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomOffsetEii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
L_517324:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_517354;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (416);
  return lift_x01{x[0], x[1]};
L_517354:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_516adc(0x516adcUL, (void *)&asm_516adc);
