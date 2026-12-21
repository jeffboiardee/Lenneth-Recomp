#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17Draw_CrossAirraidP5CROSS @ 0x58e920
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

static lift_x01 asm_58e920(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-304);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  x[29] = sp + (288);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[24] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[27] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[1] = x[29] + (-120);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (102))), 1); x[0] = (uint64_t)t; }
  x[2] = x[29] + (-124);
  x[3] = x[29] + (-128);
  x[4] = x[29] + (-132);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58f18c;
  x[25] = (uint32_t)(0x86a0ULL);
  x[28] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0x10000ULL);
  x[8] = x[24] + (104);
  x[19] = x[27] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (120))), &t, 8); }
  goto L_58e9d4;
L_58e9b8:;
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
L_58e9bc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  x[27] = x[27] + (240);
  x[19] = x[19] + (240);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_58f188;
L_58e9d4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (70))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_58ea0c;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (70))), &t, 2); }
  if (!fz) goto L_58e9b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0x8ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  goto L_58e9b8;
L_58ea0c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (68))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58e9bc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (38))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (34))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (16))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (16))) + 4), 4); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (44))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (8))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (8))) + 4), 4); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (50))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (46))), 2); x[13] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[21] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (24))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (24))) + 4), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
  x[20] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[16]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (36))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (42))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (144))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (34))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (136))), &t, 8); }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (46))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[19]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20] * (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (40))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x19f1ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x5760000ULL);
  x[12] = (uint32_t)(0xb273ULL);
  x[9] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[9] = x[9] >> 39;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (68))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[19]);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x45e70000ULL);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[20]);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[22]);
  x[10] = (uint32_t)(((uint32_t)x[25]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[25]) : 0);
  x[11] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 45);
  x[9] = (uint32_t)(((uint32_t)x[25]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[25]) : 0);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (60))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (58))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (62))), &t, 2); }
  if ((uint32_t)x[8] == 0) goto L_58eb28;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (232))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (232))), &t, 2); }
  if (!fz) goto L_58eba0;
  goto L_58ec70;
L_58eb28:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (52))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (54))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 2); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (36))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (42))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(-(uint32_t)x[12]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (48))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)(-(uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (52))), &t, 2); }
  x[11] = (uint32_t)(-(uint32_t)x[13]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (232))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(-(uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(-(uint32_t)x[14]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[9] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(-(uint32_t)x[14]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (54))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (56))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[27] + (232))), &t, 2); }
L_58eba0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (64))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58ebe4;
L_58ebac:;
  x[8] = x[27] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (164))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (100))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (132))), 2); x[14] = (uint64_t)t; }
  x[10] = x[9] + (-2);
  x[9] = x[9] + (-1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (166))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (70))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (102))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (134))), &t, 2); }
  if ((!fz && fn == fv)) goto L_58ebac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (68))), 1); x[8] = (uint64_t)t; }
L_58ebe4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 8); v[0] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (52))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (54))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[12] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (72))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[11] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[10] >> 6);
  v[1] = lift_vi(0, v[0], v[1], 32, 2);
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (104))), &t, 2); }
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (168))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[27] + (8))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (136))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[27] + (16))), &t, 4); }
  if ((uint32_t)x[8] == 0) goto L_58ecc4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_58ef80;
L_58ec68:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58ef94;
L_58ec70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (69))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (69))), &t, 1); }
  if (fz) goto L_58ef24;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (69))), 1); x[8] = (uint64_t)t; }
L_58ec88:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (99))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (100))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (101))), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[11] = (uint32_t)(0xaaabULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[23] = x[9] >> 36;
  x[20] = x[10] >> 36;
  x[19] = x[8] >> 36;
  goto L_58efa0;
L_58ecc4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (72))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (74))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (104))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (106))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1024));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[9] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0xffffffffffffffecULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[8] << 2);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[9] + (4095));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb109baUL)), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb109bcUL)), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (8))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (8))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = x[21];
  x[11] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[23] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[22] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  x[11] = (uint32_t)((uint32_t)x[10] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)(0ULL);
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[4] = (uint64_t)&LIFT_DATA_AT(0xb109b4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_58ef30;
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[19] >> 6));
  x[8] = (uint32_t)(0x601ULL);
  x[19] = (uint32_t)(0x80ULL);
  x[20] = (uint32_t)(0xc0ULL);
  x[4] = (uint32_t)(0x20ULL);
  x[5] = (uint32_t)(0x4ULL);
  x[6] = (uint32_t)(0x4ULL);
  x[7] = (uint32_t)(0x1cULL);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (68))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MildCircleObjP11CHAR_ACTIONiiiissshhhh
  x[3] = (uint32_t)(0x28ULL);
  x[4] = (uint32_t)(0x20ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[3] = (uint32_t)(0x28ULL);
  x[4] = (uint32_t)(0x30ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 1); }
  x[20] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (102))), 1); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_58eefc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5a80UL)), 8); x[8] = (uint64_t)t; }
  x[25] = x[0];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (34))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[0] + (48))), &t, 1); }
  x[0] = (uint32_t)(0x1000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((x[25] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[25] + (40))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  x[2] = x[29] + (-100);
  x[3] = x[29] + (-104);
  x[4] = x[29] + (-100);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[25] + (56))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  x[8] = (uint32_t)(0x1800ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (64))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + x[19] * x[9];
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2320))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5137f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Get_AnimeControlDataPviPhS0_S0_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[25] + (24))), &t, 8); }
L_58eefc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x97ULL);
  x[3] = (uint32_t)(0x5aULL);
  x[4] = (uint32_t)(0x3ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[25] = (uint32_t)(0x86a0ULL);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0x10000ULL);
  goto L_58ef74;
L_58ef24:;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (68))), &t, 1); }
  goto L_58f170;
L_58ef30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (20))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[11] >> 6)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_58ef68;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_58ef74;
L_58ef5c:;
  x[8] = (uint32_t)(0x901ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (68))), &t, 2); }
  goto L_58ef94;
L_58ef68:;
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_58ef5c;
L_58ef74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (68))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58ec68;
L_58ef80:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (69))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (69))), &t, 1); }
  if (fz) goto L_58f178;
L_58ef94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (99))), 1); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (100))), 1); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (101))), 1); x[19] = (uint64_t)t; }
L_58efa0:;
  x[0] = (uint32_t)(0x60ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x60ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x60ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (64))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58f170;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (136))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (136))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[21] + (160));
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(((sp + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((sp + (80))) + 4), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[20] & 0xffULL);
  x[9] = x[9] + (x[10] << 3);
  x[10] = (uint32_t)((uint32_t)x[23] & 0xffULL);
  x[9] = x[9] + (168);
  x[13] = (uint32_t)((uint32_t)x[22] + (160));
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[28] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[19] & 0xffULL);
  x[15] = (uint32_t)((uint32_t)x[0] + (160));
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[11] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (108))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[10] >> 8);
  x[25] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (104))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[11] >> 8);
  x[26] = (uint32_t)(((uint32_t)x[9] >> 8) & 0xffULL);
  x[20] = (uint32_t)(((uint32_t)x[10] >> 8) & 0xffULL);
  x[21] = (uint32_t)(((uint32_t)x[11] >> 8) & 0xffULL);
  x[24] = (uint32_t)(0x1bULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (100))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (144))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((sp + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (132))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (66))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_58f07c;
L_58f044:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (-1));
  x[28] = x[28] + (2);
  x[21] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (144))), 4); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[9]);
  x[9] = x[25] + (2);
  x[25] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_58f160;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (66))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_58f044;
L_58f07c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-32))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-112);
  x[4] = x[29] + (-116);
  x[5] = x[29] + (-108);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (64))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[19] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[26] / (int32_t)(uint32_t)x[8]) : 0);
  x[23] = x[9] + (20);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[19]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (-32))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (-30))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[12] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[20] / (int32_t)(uint32_t)x[8]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[21] / (int32_t)(uint32_t)x[8]) : 0);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[13] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[1] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-108))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (-2048));
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] << 5);
  x[9] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[9]);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)(0xaaabULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-132))), 4); x[6] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 32;
  x[8] = x[8] >> 63;
  x[3] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 2));
  x[4] = (uint32_t)(0x80ULL);
  x[5] = x[23];
  x[7] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[29] + (-108))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (64))), 2); x[8] = (uint64_t)t; }
  goto L_58f044;
L_58f160:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 4); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 4), 4); x[26] = (uint64_t)t; }
  x[25] = (uint32_t)(0x86a0ULL);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0x10000ULL);
L_58f170:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[19] = (uint64_t)t; }
  goto L_58e9bc;
L_58f178:;
  x[8] = (uint32_t)(0x1802ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (68))), &t, 2); }
  x[8] = (uint32_t)(0x18ULL);
  goto L_58ec88;
L_58f188:;
  if ((uint32_t)x[26] != 0) goto L_58f1c8;
L_58f18c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (104))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_58f1c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (102))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2329))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58f1c8;
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x917508UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
L_58f1c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58f1fc;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_58f1fc:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_58e920(0x58e920UL, (void *)&asm_58e920);
