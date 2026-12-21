#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17Set_CureConditioniPs @ 0x52fd18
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

static lift_x01 asm_52fd18(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffULL);
  x[22] = x[1];
  x[24] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[1]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_52fd78;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53026c;
  x[1] = x[8] + (1760);
  goto L_52fd88;
L_52fd78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53026c;
  x[1] = x[8] + (1728);
L_52fd88:;
  x[20] = (uint32_t)((uint32_t)x[21]);
  x[2] = x[20] << 3;
  x[0] = sp + (104);
  x[19] = sp + (104);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52fdac;
  x[8] = 0ULL;
  goto L_52fde8;
L_52fdac:;
  x[8] = x[20] & 0xfffffffeULL;
  x[10] = sp + (72);
  x[9] = x[19] + (8);
  x[10] = x[10] + (4);
  x[11] = x[8];
L_52fdc0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[9] + (-8))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[9] + (-8))) + 8), 8); x[13] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (2058))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (2058))), 2); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[10] + (-4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[10] + (-4))) + 4), &t, 4); }
  x[10] = x[10] + (8);
  if (!fz) goto L_52fdc0;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_52fe0c;
L_52fde8:;
  x[10] = sp + (72);
  x[9] = x[19] + (x[8] << 3);
  x[10] = x[10] + (x[8] << 2);
  x[8] = x[20] - x[8];
L_52fdf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (2058))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 4); }
  x[10] = x[10] + (4);
  if (!fz) goto L_52fdf8;
L_52fe0c:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53026c;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dde20UL)), 16); v[0] = (u128)t; }
  x[27] = x[29] + (-104);
  x[28] = 0ULL;
  x[26] = x[20] & 0xfffffff8ULL;
  x[19] = sp + (104);
  x[21] = sp + (88);
  x[25] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[27] + (16);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (28))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
  goto L_52fe68;
L_52fe50:;
  x[21] = sp + (88);
  x[25] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (x[28] << 2))), &t, 4); }
L_52fe5c:;
  x[28] = x[28] + (1);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53016c;
L_52fe68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (x[28] << 3))), 8); x[22] = (uint64_t)t; }
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52f598UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Get_SkillLevelP11CHAR_ACTIONi
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[8] = x[28] << 2;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = sp + (56);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (x[8] << 0))), &t, 4); }
  if (fc) goto L_52fe9c;
  x[8] = 0ULL;
  goto L_52fed4;
L_52fe9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (32))), 16); v[0] = (u128)t; }
  x[8] = x[26];
  v[2] = ((u128)0x400000004ULL << 64) | 0x400000004ULL;
  v[3] = ((u128)0x800000008ULL << 64) | 0x800000008ULL;
L_52feb0:;
  v[1] = lift_vi(0, v[0], v[2], 32, 4);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (-16))) + 16), &t, 16); }
  v[0] = lift_vi(0, v[0], v[3], 32, 4);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[9] = x[9] + (32);
  if (!fz) goto L_52feb0;
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[26];
  if (fz) goto L_52fee4;
L_52fed4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (x[8] << 2))), &t, 4); }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52fed4;
L_52fee4:;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (x[9] << 0))), &t, 4); }
  if ((fz || fn != fv)) goto L_52fe5c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2058))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_52fe5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (2016))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52fe5c;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[23];
  x[25] = x[8] + (-1);
  x[8] = x[29] + (-104);
  x[9] = x[20];
  goto L_530088;
L_53007c:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[8] = x[8] + (4);
  if (fz) goto L_52fe50;
L_530088:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[22] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53007c;
  x[23] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[22];
  x[11] = sp + (72);
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9143c0UL) + (x[25] << 2))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[23] << 2))), 4); x[24] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[24]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[21] = (uint64_t)r; }
  if (fz) goto L_53007c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (x[23] << 3))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53007c;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9143e0UL) + (x[25] << 2))), 4); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53014c;
  if ((((uint32_t)x[21] >> 3) & 1) != 0) goto L_530100;
  if ((((uint32_t)x[21] >> 4) & 1) != 0) goto L_53010c;
  if ((((uint32_t)x[21] >> 2) & 1) != 0) goto L_530118;
  if ((((uint32_t)x[21] >> 6) & 1) != 0) goto L_530124;
  if ((((uint32_t)x[21] >> 1) & 1) != 0) goto L_530130;
  x[8] = (uint32_t)(0xffffULL);
  goto L_530140;
L_530100:;
  x[8] = (uint32_t)(0xfff7ULL);
  x[9] = (uint32_t)(0x8ULL);
  goto L_530138;
L_53010c:;
  x[8] = (uint32_t)(0xffefULL);
  x[9] = (uint32_t)(0x10ULL);
  goto L_530138;
L_530118:;
  x[8] = (uint32_t)(0xfffbULL);
  x[9] = (uint32_t)(0x4ULL);
  goto L_530138;
L_530124:;
  x[8] = (uint32_t)(0xffbfULL);
  x[9] = (uint32_t)(0x40ULL);
  goto L_530138;
L_530130:;
  x[8] = (uint32_t)(0xfffdULL);
  x[9] = (uint32_t)(0x2ULL);
L_530138:;
  x[10] = sp + (56);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (x[28] << 2))), &t, 4); }
L_530140:;
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[24]);
  x[9] = sp + (72);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[23] << 2))), &t, 4); }
L_53014c:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[21] = sp + (88);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[21] + (x[28] << 2))), &t, 4); }
  if (fz) goto L_52fe5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  goto L_52fe5c;
L_53016c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53026c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_53026c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0998UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  if ((fn != fv)) goto L_530240;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5301b8;
  x[8] = 0ULL;
  goto L_530208;
L_5301b8:;
  x[8] = x[20] & 0xfffffffeULL;
  x[9] = x[0] + (36);
  x[10] = sp + (88);
  x[11] = sp + (56);
  x[12] = x[8];
L_5301cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); v[0] = (u128)t; }
  x[10] = x[10] + (8);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[13] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[14] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[9] + (-8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[9] + (-6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[0] = (u128)t; }
  x[11] = x[11] + (8);
  x[13] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[14] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[9] + (2))), &t, 2); }
  x[9] = x[9] + (4);
  if (!fz) goto L_5301cc;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_530240;
L_530208:;
  x[10] = x[8] << 2;
  x[11] = sp + (56);
  x[12] = sp + (88);
  x[13] = x[0] + (x[8] << 1);
  x[9] = x[20] - x[8];
  x[8] = x[11] + x[10];
  x[10] = x[12] + x[10];
  x[11] = x[13] + (36);
L_530228:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[12] = (uint64_t)t; }
  x[10] = x[10] + (4);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (-8))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[12] = (uint64_t)t; }
  x[8] = x[8] + (4);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 2); }
  x[11] = x[11] + (2);
  if (!fz) goto L_530228;
L_530240:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1e3cULL);
  x[11] = (uint32_t)(0xffffULL);
  x[12] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (56))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (44))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (48))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[19]), &t, 2); }
L_53026c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53029c;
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
L_53029c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_52fd18(0x52fd18UL, (void *)&asm_52fd18);
