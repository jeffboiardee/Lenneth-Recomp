#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18Draw_ShadowServantP14SHADOW_SERVANT @ 0x59f9bc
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

static lift_x01 asm_59f9bc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-256);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  x[29] = sp + (240);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913c40UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  x[9] = 0x3070ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0xffff0000ULL) | 0x600000ULL;
  x[9] = (x[9] & ~0xffff00000000ULL) | 0x800000000ULL;
  x[9] = (x[9] & ~0xffff000000000000ULL) | 0x14000000000000ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (120))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9184f0UL)), 16); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x7f14ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  x[8] = (uint32_t)(0x14ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (128))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (130))), &t, 16); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (146))), &t, 2); }
  x[19] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 1); x[0] = (uint64_t)t; }
  x[1] = sp + (100);
  x[2] = sp + (96);
  x[3] = sp + (92);
  x[4] = sp + (88);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_59fef4;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[20] = (uint64_t)t; }
  x[21] = (uint32_t)(0ULL);
  x[28] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0ULL);
  x[22] = x[20] + (14);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (60))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (72))), &t, 4); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (64))), &t, 8); }
  goto L_59fab8;
L_59fa8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[28] = (uint64_t)t; }
L_59fa98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[19] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[23]);
L_59faa0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[20] = x[20] + (32);
  x[22] = x[22] + (32);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_59feec;
L_59fab8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (-14))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[23] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (798))), 2); x[24] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (6))), &t, 2); }
  if (!fz) goto L_59fbd8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9184e0UL) + (x[10] << 1))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (6))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (12))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (8))), &t, 2); }
  if (x[10] == 0) goto L_59fb54;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59fbd8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x2cULL);
  x[7] = (uint32_t)(0x24ULL);
  x[9] = (uint32_t)(0xaULL);
  x[3] = x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x91851cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505890UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_TornadoPartsiiiP11CHAR_ACTIONPK16tagToruPartsInfoiiii
  x[0] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0x3cULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  goto L_59fbd8;
L_59fb54:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[0] = sp + (104);
  x[3] = (uint32_t)(0xffffffffffffffc8ULL);
  x[5] = (uint32_t)(0xaULL);
  x[6] = (uint32_t)(0x1eULL);
  x[1] = x[8];
  x[7] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52d164UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_BackAuraPK16BackAuraSetParamP11CHAR_ACTIONiiiiii
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (-14))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x14ULL);
  x[5] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x18ULL);
  x[7] = (uint32_t)(0x1aULL);
  x[8] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x918508UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505890UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_TornadoPartsiiiP11CHAR_ACTIONPK16tagToruPartsInfoiiii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8fULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffeULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x91ULL);
  x[3] = (uint32_t)(0x70ULL);
  x[4] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
L_59fbd8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_59faa0;
  x[24] = x[23] + (x[24] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  if (fz) goto L_59fd40;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_59fcd8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59fed8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 2); x[26] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[25] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-4))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] << 7);
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  x[10] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (11))), &t, 1); }
  x[9] = (uint32_t)(0x10ULL);
  x[3] = sp + (84);
  x[4] = sp + (80);
  x[5] = sp + (76);
  x[0] = (uint32_t)((uint32_t)x[26]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[23] = x[24] + (128);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (60))), &t, 4); }
  x[27] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (72))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x64ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] << 5);
  x[3] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  x[9] = (uint32_t)(0xffffffffffffffa0ULL);
  x[6] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[0] = x[23] + (-40);
  x[5] = (uint32_t)(0x10ULL);
  x[7] = (uint32_t)((uint32_t)x[6]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (32))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)(sp), &t, 1); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x918500UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5012c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z15Draw_RotxCirclePmiiiPKN8xpLibgte7SVECTOREihhhhhhh
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_59fee0;
L_59fcc0:;
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[23] = (uint32_t)((uint32_t)x[26]);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (56))), &t, 4); }
  x[26] = (uint32_t)(0x400ULL);
  x[19] = (uint32_t)((uint32_t)x[27]);
  goto L_59fdb0;
L_59fcd8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 1); x[10] = (uint64_t)t; }
  x[15] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[13]) : 0);
  x[13] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[13]) : 0);
  x[8] = (uint32_t)((uint32_t)x[14] + (8));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[9] = x[20] + (12);
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = x[20] + (25);
  x[26] = (uint32_t)(0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (72))), &t, 4); }
  x[11] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (60))), &t, 4); }
  goto L_59fda0;
L_59fd40:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)(0x1eULL);
  x[14] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[14]);
  x[8] = x[22];
  x[14] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[10]) : 0);
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (11)), 1); x[12] = (uint64_t)t; }
  x[8] = x[8] + (11);
  x[11] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (72))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 1); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[9] << 8);
  x[9] = (uint32_t)((uint32_t)x[9] << 7);
  x[13] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[10]) : 0);
  x[10] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[12] = (uint32_t)((uint32_t)x[12] + (8));
  x[26] = (uint32_t)((uint32_t)x[13] + (1024));
  x[13] = (uint32_t)(0xffffffffffffff80ULL);
  x[10] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[22] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (60))), &t, 4); }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
L_59fda0:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[2] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (56))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 1); }
L_59fdb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[1] = (uint64_t)t; }
  x[27] = x[24] + (168);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 8); x[24] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[3] = sp + (84);
  x[4] = sp + (80);
  x[5] = sp + (76);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[25] = (uint32_t)((uint32_t)x[2]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[4] = (uint32_t)(0x80ULL);
  x[0] = x[27];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (27))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (33))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 1); x[8] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[28]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24] + (20)), &t, 1); }
  x[24] = x[24] + (20);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[6] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[5] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59fa8c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[28] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59fa98;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)(0x280000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11416UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (-14))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)(0ULL);
  x[26] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xb11410UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_59faa0;
  x[0] = (uint32_t)(0x99ULL);
  x[3] = (uint32_t)(0x78ULL);
  x[4] = (uint32_t)(0xfffaULL);
  x[1] = (uint32_t)((uint32_t)x[26]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[1] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xf0ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (13))), &t, 1); }
  goto L_59faa0;
L_59fed8:;
  x[27] = (uint32_t)(0ULL);
  if ((uint32_t)x[8] != 0) goto L_59fcc0;
L_59fee0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  goto L_59faa0;
L_59feec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[20] = (uint64_t)t; }
  if ((uint32_t)x[28] != 0) goto L_59ff28;
L_59fef4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2329))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59ff18;
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x918530UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
L_59ff18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_59ff28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59ff58;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (256);
  return lift_x01{x[0], x[1]};
L_59ff58:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_59f9bc(0x59f9bcUL, (void *)&asm_59f9bc);
