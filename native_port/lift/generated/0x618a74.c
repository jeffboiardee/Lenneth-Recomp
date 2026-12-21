#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z9Draw_Juelv @ 0x518a74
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

static lift_x01 asm_518a74(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[5] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[5] + (40))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913344UL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913344UL)) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913364UL)), 16); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913374UL)), 4); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913324UL)), 16); v[3] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (208))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((sp + (208))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913334UL)), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)((sp + (160))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (240))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913378UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91337eUL)), 8); x[10] = (uint64_t)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (176))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (176))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (54))), &t, 8); }
  x[9] = (uint32_t)(0x23f2ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_519408;
  x[9] = (uint32_t)(0x23f0ULL);
  x[9] = x[8] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_518b48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (9192))), 8); x[11] = (uint64_t)t; }
  x[17] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0x1a0fULL);
  x[13] = (uint32_t)(0xfffffffffffffc40ULL);
  x[14] = (uint32_t)(0x1ULL);
  x[15] = (uint32_t)(0x40ULL);
  x[16] = (uint32_t)(0x18ULL);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[0] = (uint32_t)(0x23f0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_518b60;
  goto L_518b84;
L_518b48:;
  x[10] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_518ce8;
  goto L_518d94;
L_518b58:;
  x[8] = (uint32_t)((uint32_t)x[1] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (18))), &t, 2); }
L_518b60:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[11] = x[11] + (32);
  x[1] = x[8] + x[0];
  { int16_t t = 0; memcpy(&t, (const void *)(x[1]), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_518cd8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_518b60;
L_518b84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_518b60;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (23))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_518be4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  if (!fz) goto L_518b60;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (22))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_518b60;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (30))), 2); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (1));
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[8] + 1));
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (30))), &t, 2); }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[1] * (int64_t)(int32_t)(uint32_t)x[17]);
  x[1] = x[8] >> 63;
  x[8] = x[8] >> 33;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[1]);
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (22))), &t, 1); }
  goto L_518b60;
L_518be4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (14))), 2); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 2); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 8); v[1] = (u128)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[2]);
  x[8] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[8]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[3] << 32);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 4); }
  v[2] = lift_vshift(v[0], 0, 32, 2, 16);  // shl
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[8] = (uint32_t)((uint32_t)x[8] + (-20));
  { u128 a_ = v[2], d_ = v[1], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (uint64_t)((int64_t)(int32_t)e >> 16); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[1] = r_; }  // ssra
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (4))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (14))), &t, 2); }
  if ((!fz && fn == fv)) goto L_518c6c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (26))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[11] + (4))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (26))), &t, 1); }
  if (fz) goto L_518c60;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)((uint32_t)x[8] + (64));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (14))), &t, 2); }
  goto L_518c6c;
L_518c60:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[11] + (18))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (23))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[11] + (30))), &t, 2); }
L_518c6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (27))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (28))), 1); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (18))), 2); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[1] + (1));
  x[4] = (uint32_t)((uint32_t)x[4] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[2] + (1));
  x[4] = (uint32_t)((uint32_t)x[4] & 0xffULL);
  x[1] = (uint32_t)((fc) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[1] + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[11] + (27))), &t, 1); }
  x[3] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[8]);
  x[1] = (uint32_t)((fc) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[2] + 1));
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[11] + (28))), &t, 1); }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[11] + (18))), &t, 2); }
  if ((fn != fv)) goto L_518cc0;
  x[8] = (uint32_t)((uint32_t)x[8] + (-7));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (20))), &t, 2); }
L_518cc0:;
  if ((((uint32_t)x[1] >> 31) & 1) == 0) goto L_518b60;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_518b58;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[11] + (18))), &t, 4); }
  goto L_518b60;
L_518cd8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[2] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_518d94;
L_518ce8:;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_518d94;
  x[11] = 0ULL;
  x[15] = 0ULL;
  x[12] = (uint32_t)(0x2ULL);
  x[13] = (uint32_t)(0x23f0ULL);
  goto L_518d28;
L_518d08:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 2); x[15] = (uint64_t)(int64_t)t; }
  x[11] = x[11] + (32);
  x[12] = x[12] + (1);
  x[9] = (uint32_t)((uint32_t)x[15] & 0xffffULL);
  x[15] = x[15] + (-1);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[14];
  if ((fn == fv)) goto L_518d94;
L_518d28:;
  x[14] = x[15] + (1);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_518d08;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (9192))), 8); x[0] = (uint64_t)t; }
  x[16] = x[12];
  x[17] = x[11];
  x[9] = x[0] + (x[15] << 5);
  x[15] = x[9] + (8);
L_518d48:;
  x[0] = x[0] + x[17];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_518d78;
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 16), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (16))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (16))) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (32))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
L_518d78:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 2); x[0] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_518d08;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (9192))), 8); x[0] = (uint64_t)t; }
  x[17] = x[17] + (32);
  x[16] = x[16] + (1);
  goto L_518d48;
L_518d94:;
  x[11] = (uint32_t)(0x1a0fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)(sp), &t, 8); }
  if ((uint32_t)x[11] != 0) goto L_518e20;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_518e20;
  x[10] = (uint32_t)(0x23f2ULL);
  x[10] = x[8] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_518e20;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (22))), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  if ((fn != fv)) goto L_518e20;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 2); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (24))), &t, 2); }
  if ((((uint32_t)x[13] >> 31) & 1) == 0) goto L_518e20;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (9192))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2ULL);
  x[10] = (uint32_t)(0x10ULL);
  x[8] = x[8] + (x[11] << 5);
  x[11] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (23))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (25))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (30))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x23f0ULL);
  x[11] = (uint32_t)(0x6ULL);
  x[10] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (26))), &t, 2); }
L_518e20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (9192))), 8); x[23] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_518f90;
  x[19] = (uint32_t)(0ULL);
  x[20] = x[23] + (30);
  x[21] = (uint32_t)(0x1a0fULL);
  x[23] = (uint32_t)(0x6ULL);
  x[24] = (uint32_t)(0x10ULL);
  x[25] = (uint32_t)(0x4ULL);
  x[26] = (uint32_t)(0x3ULL);
  x[27] = (uint32_t)(0x23f0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_518e74;
L_518e58:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  x[20] = x[20] + (32);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_518f88;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_518e58;
L_518e74:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_518e58;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-7))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_518f18;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_518e58;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-6))), 1); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-2))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-5))), 1); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[9] = (uint32_t)((uint32_t)x[9] + (5));
  x[10] = (uint32_t)((uint32_t)x[10] + (2));
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (-3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (-2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (-6))), &t, 1); }
  if (!fz) goto L_518e58;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-8))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[20] + (-7))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (-5))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_518e58;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-30))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-22))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] + (63));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51943cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_RecoverCtii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  goto L_518e58;
L_518f18:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-6))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-3))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-2))), 1); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (5));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[10] >> 1));
  x[11] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[12] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (-2))), &t, 1); }
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  x[10] = (uint32_t)((fc) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[10] + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (-3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (-6))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (-5))), &t, 1); }
  if (!fc) goto L_518f70;
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[20] + (-6))), &t, 1); }
L_518f70:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_518e58;
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[20] + (-7))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (-1))), &t, 1); }
  goto L_518e58;
L_518f88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (9192))), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
L_518f90:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[14] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b18ULL);
  x[11] = x[8] + x[10];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[13]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[13] + (18))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[14]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)(0xa0ULL);
  x[13] = (uint32_t)(0xa1ULL);
  x[16] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[14]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[15] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[16]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[17]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((sp + (12))), &t, 4); }
  if ((fn != fv)) goto L_519150;
  x[16] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  x[17] = x[8] + (1760);
  x[0] = sp + (132);
  x[1] = sp + (104);
  goto L_519030;
L_519024:;
  x[16] = x[16] + (1);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_519054;
L_519030:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (x[16] << 3))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (2016))), 4); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_519024;
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (258))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[3] = (uint64_t)(((int64_t)((uint64_t)x[12] << 32)) >> 32) << 2;
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (x[3] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (x[3] << 0))), &t, 4); }
  goto L_519024;
L_519054:;
  x[16] = (uint32_t)((uint32_t)x[12] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_519104;
  x[0] = sp + (132);
  x[1] = sp + (104);
  x[4] = 0ULL;
  x[15] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[12];
  x[16] = (uint32_t)((uint32_t)x[16]);
  x[17] = (uint32_t)((uint32_t)x[12]);
  x[2] = x[0] + (4);
  x[3] = x[1] + (4);
  x[5] = (uint32_t)(0x1ULL);
  goto L_5190a0;
L_519088:;
  x[5] = x[5] + (1);
  x[2] = x[2] + (4);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = x[3] + (4);
  x[4] = x[6];
  if (fz) goto L_519104;
L_5190a0:;
  x[6] = x[4] + (1);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_519088;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (x[4] << 2))), 4); x[19] = (uint64_t)t; }
  x[7] = x[17];
  x[20] = x[3];
  x[21] = x[2];
  goto L_5190d4;
L_5190c0:;
  x[7] = x[7] + (-1);
  x[21] = x[21] + (4);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[20] + (4);
  if (fz) goto L_519088;
L_5190d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5190c0;
  x[25] = x[4] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (x[25] << 0))), 4); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[27] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(x[21]), &t, 4); }
  x[19] = (uint32_t)((uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (x[25] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(x[20]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[1] + (x[25] << 0))), &t, 4); }
  goto L_5190c0;
L_519104:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_51915c;
  x[15] = (uint32_t)((uint32_t)x[12]);
  x[16] = sp + (76);
  x[17] = sp + (132);
  x[0] = sp + (104);
L_519124:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[1] = (uint64_t)(int64_t)t; }
  x[0] = x[0] + (4);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  x[1] = x[8] + (x[1] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (1760))), 8); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (258))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(x[17]), &t, 4); }
  x[17] = x[17] + (4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (798))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[16]), &t, 4); }
  x[16] = x[16] + (4);
  if (!fz) goto L_519124;
  goto L_519160;
L_519150:;
  x[27] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  goto L_519160;
L_51915c:;
  x[27] = (uint32_t)(0ULL);
L_519160:;
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5193d8;
  x[9] = (uint32_t)((uint32_t)x[14] << 7);
  x[19] = (uint32_t)((uint32_t)x[9] & 0xff00ULL);
  x[11] = (uint32_t)((uint32_t)x[13] >> 1);
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffULL) | (((uint32_t)x[10] >> 1) & 0xffULL));
  x[21] = (uint32_t)(0ULL);
  x[28] = (uint32_t)(0ULL);
  x[25] = (uint32_t)((uint32_t)x[12]);
  x[26] = (uint32_t)(0x23f0ULL);
  x[24] = sp + (132);
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xff0000ULL) | (((uint32_t)x[11] << 16) & 0xff0000ULL));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (29))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_5191c4;
L_51919c:;
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
L_5191a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[23] = x[23] + (32);
  x[10] = x[8] + x[26];
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5193d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (29))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_51919c;
L_5191c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_5191a0;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 4); x[9] = (uint64_t)t; }
  x[3] = sp + (72);
  x[4] = sp + (68);
  x[10] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] + (63));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[5] = sp + (64);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (18))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (27))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (14))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (28))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a0fULL);
  x[8] = x[10] + x[8];
  x[20] = x[9] + (344);
  if ((uint32_t)x[27] == 0) goto L_519298;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 4); x[11] = (uint64_t)t; }
  x[10] = 0ULL;
  x[12] = (uint32_t)((uint32_t)x[11] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 6));
L_51926c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[10] << 2))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_519288;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51926c;
  goto L_519298;
L_519288:;
  x[11] = sp + (76);
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 2))), 4); x[10] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (x[10] << 3);
  x[20] = x[9] + (128);
L_519298:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (22))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfffffffffffffffbULL);
  x[11] = (uint32_t)(0xfffffffffffffff5ULL);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (23))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5192e0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (30))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_5192ec;
  goto L_5192f0;
L_5192e0:;
  x[10] = (uint32_t)(0x80ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_5192f0;
L_5192ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (283))), 1); x[10] = (uint64_t)t; }
L_5192f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (64))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0x101ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x10000ULL);
  x[7] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[11] = (uint32_t)(0xffffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (72))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[2] = (uint32_t)((uint32_t)x[10] - (uint64_t)((int32_t)(uint32_t)x[8] >> 16));
  x[8] = (uint32_t)(0xeULL);
  x[10] = sp + (160);
  x[5] = x[10] + x[9] * x[8];
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x600ULL);
  x[6] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (22))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (72))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[9] - (uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  if (!fc) goto L_519380;
  x[8] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
L_519380:;
  x[5] = sp + (48);
  x[6] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[20];
  x[4] = (uint32_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (22))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5193bc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5191a0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5191a0;
  x[8] = (uint32_t)(0x2ULL);
  goto L_5193c8;
L_5193bc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5191a0;
  x[8] = (uint32_t)(0x1ULL);
L_5193c8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (22))), &t, 1); }
  goto L_5191a0;
L_5193d0:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  goto L_5193e0;
L_5193d8:;
  x[28] = (uint32_t)(0ULL);
  x[10] = x[11] + (2264);
L_5193e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_519408;
  x[9] = (uint32_t)(0x23f2ULL);
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_519408;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
L_519408:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[5] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_519438;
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
L_519438:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_518a74(0x518a74UL, (void *)&asm_518a74);
