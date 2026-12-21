#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z20BlowUpObject_ControlPv @ 0x553b24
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

static lift_x01 asm_553b24(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-224);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  x[29] = sp + (208);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[27] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x38ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[9] = (uint32_t)(0x1ab6ULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55464c;
  x[21] = x[0];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (18))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-100);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (20))), 2); x[30] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 1); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x27ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[30]); memcpy((void *)((sp + (104))), &t, 4); }
  if ((fz || fn != fv)) goto L_553c40;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (14))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x50ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
  if (!fz) goto L_553ca4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x3cULL);
  x[7] = (uint32_t)(0x3cULL);
  x[3] = x[19];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x914da4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505890UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_TornadoPartsiiiP11CHAR_ACTIONPK16tagToruPartsInfoiiii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0xaULL);
  x[5] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0x3cULL);
  x[3] = x[19];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x914db8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505890UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_TornadoPartsiiiP11CHAR_ACTIONPK16tagToruPartsInfoiiii
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[30] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (10))), 1); x[20] = (uint64_t)t; }
  if ((uint32_t)x[20] != 0) goto L_553cac;
  goto L_554594;
L_553c40:;
  x[8] = (uint32_t)((uint32_t)x[30] + (10));
  x[9] = (uint32_t)(0x851fULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[11] = (uint32_t)(0x28ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x29ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[30]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (14))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[30]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[11] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 36);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  x[23] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[8] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (20));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 35);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
L_553ca4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (10))), 1); x[20] = (uint64_t)t; }
  if ((uint32_t)x[20] == 0) goto L_554594;
L_553cac:;
  x[9] = x[27];
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (28))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1000ULL);
  x[27] = (uint32_t)(0ULL);
  x[22] = x[9] + (48);
  x[19] = (uint32_t)(((uint32_t)x[20]) ? ((uint32_t)x[8] / (uint32_t)x[20]) : 0);
  x[25] = x[10] & 0xfffULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (92))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (40))), &t, 8); }
  goto L_553cf8;
L_553cec:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[20] = (uint64_t)r; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  x[22] = x[22] + (1);
  if (fz) goto L_553fe8;
L_553cf8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-16))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[19]);
  x[27] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[25] << 1))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[10] + (1024));
  x[13] = (uint32_t)((uint32_t)x[10] + (1152));
  x[11] = x[11] & 0xfffULL;
  x[13] = (uint32_t)((uint32_t)x[13] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[11] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (128));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[11] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[10]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[13] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[10] = (uint32_t)((0 - (uint32_t)x[10] * (uint32_t)x[14]));
  x[15] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[15] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[15]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[10] = (uint32_t)((0 - (uint32_t)x[10] * (uint32_t)x[14]));
  x[14] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_553db8;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_553fcc;
L_553db8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[15] = (uint64_t)t; }
  x[16] = x[28] + (40);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[10] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[10] = x[15] + (x[10] << 3);
  x[15] = 0xfffffffffffffffcULL;
  x[17] = (fc) ? (uint64_t)(-x[15]) : (uint64_t)x[15];
  if (!fc) goto L_553e1c;
  x[15] = (uint32_t)((uint32_t)x[27] + (-3072));
  x[16] = (uint32_t)(0xc00ULL);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[15] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[16] = (uint32_t)(0x10ULL);
  x[15] = (uint32_t)((uint32_t)x[16] - (uint64_t)((int32_t)(uint32_t)x[15] >> 7));
  goto L_553e44;
L_553e1c:;
  x[15] = (uint32_t)((uint32_t)x[27] + (-1024));
  x[16] = (uint32_t)(0x400ULL);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[15] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 8));
  x[15] = (uint32_t)((uint32_t)x[15] + (4));
L_553e44:;
  x[23] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[11] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[0] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[13] >> 12));
  x[14] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[14] >> 12));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (15))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (17))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[11] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[13] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[13] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[12] = (uint32_t)((uint32_t)x[12] + (32));
  x[11] = (uint32_t)(((uint32_t)x[11] >> 4) & 0xffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 4) & 0xffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 4) & 0xffULL);
  x[25] = x[10] + (128);
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((sp + (72))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (64))), &t, 4); }
  if ((!fz && fn == fv)) goto L_553f18;
  x[10] = (uint32_t)(((uint32_t)x[10] >> 6) & 0xffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 6) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[30]);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 6) & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[30]);
  x[11] = (uint32_t)((uint32_t)x[10] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[30]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 4));
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  goto L_553f24;
L_553f18:;
  x[26] = (uint32_t)((uint32_t)x[10] >> 6);
  x[24] = (uint32_t)((uint32_t)x[9] >> 6);
  x[19] = (uint32_t)((uint32_t)x[8] >> 6);
L_553f24:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 4), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  x[9] = (uint32_t)((uint32_t)x[26] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (33));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[24] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[15] << 16));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[19] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[8] >> 6);
  x[12] = (uint32_t)(0x3a000000ULL);
  x[12] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[21] + (16))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[14] << 16));
  x[9] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[21] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[21] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[21] + (32))) + 4), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[28]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[28] + (32))), &t, 8); }
  x[9] = x[9] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[30] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[23] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[28]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  x[28] = (x[28] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[25] + (x[9] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[25] = (uint64_t)t; }
L_553fcc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fc && !fz)) goto L_553cec;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[30] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  goto L_553cec;
L_553fe8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[27] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_554594;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1000ULL);
  x[20] = (uint32_t)(0xc0ULL);
  x[17] = (uint32_t)(((uint32_t)x[9]) ? ((uint32_t)x[8] / (uint32_t)x[9]) : 0);
  x[25] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  x[27] = (uint32_t)((uint32_t)x[9]);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((sp + (48))), &t, 4); }
  goto L_5540c4;
L_554018:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 4), 4); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  x[9] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (33));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[19] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[26] << 16));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[25] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[8] >> 6);
  x[12] = (uint32_t)(0x3a000000ULL);
  x[12] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[21] + (16))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[22] << 16));
  x[9] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[21] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[21] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[21] + (32))) + 4), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[28]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[28] + (32))), &t, 8); }
  x[9] = x[9] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[30] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[28]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  x[28] = (x[28] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[23] + (x[9] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[17] = (uint64_t)t; }
L_5540bc:;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[27] = (uint64_t)r; }
  x[27] = (uint32_t)x[27];
  if (fz) goto L_5542d8;
L_5540c4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[25] << 1))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[20]);
  x[12] = (uint32_t)((uint32_t)x[10] + (1024));
  x[20] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (64));
  x[10] = (uint32_t)((uint32_t)x[10] + (1088));
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[20] << 1))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[15]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[15] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[15]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[12] = (uint32_t)((0 - (uint32_t)x[12] * (uint32_t)x[13]));
  x[16] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[16]);
  x[15] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[12]));
  x[15] = (uint32_t)((uint32_t)x[16] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1384))), 8); x[28] = (uint64_t)t; }
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 12));
  x[13] = (uint32_t)((0 - (uint32_t)x[15] * (uint32_t)x[13]));
  x[15] = (uint32_t)((uint32_t)x[13] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[15] = x[28] + (40);
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (1384))), &t, 8); }
  if ((fn != fv)) goto L_554190;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5540bc;
L_554190:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (5416))), 8); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (798))), 2); x[15] = (uint64_t)(int64_t)t; }
  x[14] = x[14] + (x[15] << 3);
  x[15] = 0xfffffffffffffffcULL;
  x[15] = (fc) ? (uint64_t)(-x[15]) : (uint64_t)x[15];
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (80))), &t, 8); }
  if (!fc) goto L_5541e0;
  x[15] = (uint32_t)((uint32_t)x[20] + (-3072));
  x[16] = (uint32_t)(0xc00ULL);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[15] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[16] = (uint32_t)(0x10ULL);
  x[15] = (uint32_t)((uint32_t)x[16] - (uint64_t)((int32_t)(uint32_t)x[15] >> 7));
  goto L_554208;
L_5541e0:;
  x[15] = (uint32_t)((uint32_t)x[20] + (-1024));
  x[16] = (uint32_t)(0x400ULL);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[15] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 8));
  x[15] = (uint32_t)((uint32_t)x[15] + (4));
L_554208:;
  x[10] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (72))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[10] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[26] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[13] >> 12));
  x[23] = x[14] + (128);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (15))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[9] + (15));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[8] + (15));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[10] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 4) & 0xffULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[12] = (uint32_t)((uint32_t)x[9] >> 4);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 4) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 1));
  x[11] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 4) & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(uint8_t)(uint32_t)x[12] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[9] >> 2);
  x[24] = (uint32_t)((uint32_t)x[8] >> 2);
  x[25] = (uint32_t)((uint32_t)x[10] >> 2);
  if ((!fz && fn == fv)) goto L_554018;
  x[8] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[30]);
  x[9] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[30]);
  x[11] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[30]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[10] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  goto L_554018;
L_5542d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[27] = (uint64_t)t; }
  if ((uint32_t)x[2] == 0) goto L_554594;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (128))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[25] << 1))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)(0x1000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2176))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[17]);
  x[10] = (uint32_t)((uint32_t)x[2] + (-1));
  x[16] = (uint32_t)(((uint32_t)x[2]) ? ((uint32_t)x[16] / (uint32_t)x[2]) : 0);
  x[2] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[17]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 12));
  x[17] = (uint32_t)((0 - (uint32_t)x[17] * (uint32_t)x[0]));
  x[5] = (uint32_t)((uint32_t)x[0] & 0xffffULL);
  x[1] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[1]);
  x[0] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[17]));
  x[0] = (uint32_t)((uint32_t)x[1] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[17] >> 12));
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[1]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x40ULL);
  x[12] = 0xfffffffffffffffcULL;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[17] >> 12));
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[0] + 1) : (uint64_t)(uint32_t)x[0]);
  x[13] = (uint32_t)(0xc00ULL);
  x[14] = (uint32_t)(0x10ULL);
  x[15] = (uint32_t)(0x3a000000ULL);
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 1));
  x[0] = (uint32_t)(0x400ULL);
L_55436c:;
  x[1] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[1] & 0xfffULL);
  x[1] = (uint32_t)((uint32_t)x[1] + (1024));
  x[1] = (uint32_t)((uint32_t)x[1] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[1] << 1))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[2]);
  x[6] = (uint32_t)((uint32_t)x[1] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[1]));
  x[6] = (uint32_t)((uint32_t)x[2] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[2]));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 12));
  x[2] = (uint32_t)((0 - (uint32_t)x[2] * (uint32_t)x[5]));
  x[5] = (uint32_t)((uint32_t)x[2] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[2]));
  x[1] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[1] >> 12));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[2] >> 12));
  if ((fn != fv)) goto L_5543d4;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_55457c;
L_5543d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (1384))), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (5416))), 8); x[7] = (uint64_t)t; }
  x[19] = x[5] + (40);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[6] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[6] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[6] + (798))), 2); x[6] = (uint64_t)(int64_t)t; }
  x[7] = x[7] + (x[6] << 3);
  x[6] = (fc) ? (uint64_t)(-x[12]) : (uint64_t)x[12];
  if (!fc) goto L_55442c;
  x[19] = (uint32_t)((uint32_t)x[11] + (-3072));
  x[20] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[19] : (uint64_t)((uint32_t)x[20]));
  x[20] = (uint32_t)((uint32_t)x[19] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[19]));
  x[19] = (uint32_t)((uint32_t)x[14] - (uint64_t)((int32_t)(uint32_t)x[19] >> 7));
  goto L_554450;
L_55442c:;
  x[19] = (uint32_t)((uint32_t)x[11] + (-1024));
  x[20] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[19] : (uint64_t)((uint32_t)x[20]));
  x[20] = (uint32_t)((uint32_t)x[19] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[19]));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[19] >> 8));
  x[19] = (uint32_t)((uint32_t)x[19] + (4));
L_554450:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (15))), 1); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (17))), 1); x[23] = (uint64_t)t; }
  x[7] = x[7] + (128);
  x[20] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[20]);
  x[22] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[22]);
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[23]);
  x[23] = (uint32_t)((uint32_t)x[19] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[22] + (15));
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[19]));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint32_t)x[20] + (15));
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[22]));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[19] >> 4);
  x[19] = (uint32_t)(((uint32_t)x[19] >> 4) & 0xffULL);
  x[20] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[20]));
  x[24] = (uint32_t)((uint32_t)x[22] >> 4);
  x[22] = (uint32_t)(((uint32_t)x[22] >> 4) & 0xffULL);
  x[19] = (uint32_t)((uint32_t)x[19] + ((uint64_t)(uint8_t)(uint32_t)x[23] << 1));
  x[23] = (uint32_t)((uint32_t)x[20] >> 4);
  x[20] = (uint32_t)(((uint32_t)x[20] >> 4) & 0xffULL);
  x[22] = (uint32_t)((uint32_t)x[22] + ((uint64_t)(uint8_t)(uint32_t)x[24] << 1));
  x[23] = (uint32_t)((uint32_t)x[20] + ((uint64_t)(uint8_t)(uint32_t)x[23] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint32_t)x[22] >> 2);
  x[22] = (uint32_t)((uint32_t)x[23] >> 2);
  x[19] = (uint32_t)((uint32_t)x[19] >> 2);
  if ((!fz && fn == fv)) goto L_554504;
  x[22] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[30]);
  x[20] = (uint32_t)((uint32_t)x[20] * (uint32_t)x[30]);
  x[23] = (uint32_t)((uint32_t)x[22] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[30]);
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[22]));
  x[23] = (uint32_t)((uint32_t)x[20] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[20]));
  x[23] = (uint32_t)((uint32_t)x[19] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[19]));
  x[22] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[22] >> 4));
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[20] >> 4));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[19] >> 4));
L_554504:;
  x[22] = (uint32_t)((uint32_t)x[22] & 0xffULL);
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff00ULL) | (((uint32_t)x[20] << 8) & 0xff00ULL));
  x[20] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[3] << 16));
  x[3] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[17]);
  x[3] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[3] << 16));
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff0000ULL) | (((uint32_t)x[19] << 16) & 0xff0000ULL));
  x[19] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[17]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[25] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[2] << 16));
  x[19] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[19] << 16));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[21] + (24))) + 4), &t, 4); }
  x[3] = (uint32_t)((uint32_t)x[22] | (uint32_t)x[15]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[21] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[21] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[21] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[21] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[21] + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[4] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  x[3] = x[6] << 3;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[5] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[5]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[5]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (x[3] << 0))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[6] = (uint64_t)t; }
  x[4] = (x[4] & ~0x3ULL) | ((x[6] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[5]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (x[3] << 0))), 8); x[4] = (uint64_t)t; }
  x[5] = (x[5] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[7] + (x[3] << 0))), &t, 8); }
L_55457c:;
  if ((uint32_t)x[10] == 0) goto L_554594;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[25] << 1))), 2); x[5] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[3] = (uint32_t)((uint32_t)x[2]);
  x[4] = (uint32_t)((uint32_t)x[1]);
  goto L_55436c;
L_554594:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  x[19] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[21] = (uint64_t)t; }
  x[9] = x[21] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[9] = (uint64_t)t; }
  x[21] = (x[21] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[8] + (96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[21] = (uint64_t)t; }
  x[9] = x[21] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (160))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (160))), 8); x[9] = (uint64_t)t; }
  x[21] = (x[21] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[8] + (160))), &t, 8); }
L_55464c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (20))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (20))), &t, 2); }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_55467c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_55467c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5546ac;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (224);
  return lift_x01{x[0], x[1]};
L_5546ac:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_553b24(0x553b24UL, (void *)&asm_553b24);
