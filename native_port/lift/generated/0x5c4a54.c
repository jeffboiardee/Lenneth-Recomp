#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7MiniMap14ControlMinimapEv @ 0x4c4a54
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

static lift_x01 asm_4c4a54(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(sp + (-80)), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_4c4b4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfcf0UL)), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xfffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c4acc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5988UL)), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1000ULL);
  x[14] = (uint32_t)(0x18ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[12] + (-4));
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((0x1ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[14]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 2); }
L_4c4acc:;
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x1ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c4b4c;
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_4c4af8;
  x[0] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
L_4c4af8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4498UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac47b8UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((0x1ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 2); }
  if ((fn != fv)) goto L_4c4b34;
  x[12] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffff7ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
L_4c4b34:;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0x18ULL);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
L_4c4b4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfdb0UL)), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (64))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ca8UL)), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_4c4bc4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint32_t)x[14] << 2)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[21]), &t, 4); }
  if ((fz || fn != fv)) goto L_4c4b98;
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (32))), &t, 4); }
L_4c4b98:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c4c38;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c4bbc;
L_4c4bac:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfeULL);
  x[10] = (uint32_t)((uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (64))), &t, 1); }
L_4c4bbc:;
  x[10] = (uint32_t)((uint32_t)x[10] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (4))), &t, 2); }
L_4c4bc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3890UL)), 8); x[24] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_4c4bdc;
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_4c4c64;
L_4c4bd4:;
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_4c4ce0;
  goto L_4c4d58;
L_4c4bdc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (44))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (60))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint32_t)x[14] << 2)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (12))), &t, 4); }
  if ((fz || fn != fv)) goto L_4c4c14;
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (44))), &t, 4); }
  goto L_4c4c1c;
L_4c4c14:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (64))), &t, 1); }
L_4c4c1c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c4c44;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4c4c4c;
L_4c4c30:;
  x[11] = (uint32_t)((uint32_t)x[10]);
  goto L_4c4c58;
L_4c4c38:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4c4bac;
  goto L_4c4bbc;
L_4c4c44:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c4c30;
L_4c4c4c:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffdULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (12))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (64))), &t, 1); }
L_4c4c58:;
  x[10] = (uint32_t)((uint32_t)x[11] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (4))), &t, 2); }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_4c4bd4;
L_4c4c64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (36))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (52))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint32_t)x[14] << 2)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (4))), &t, 4); }
  if ((fz || fn != fv)) goto L_4c4c9c;
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (36))), &t, 4); }
  goto L_4c4ca4;
L_4c4c9c:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (64))), &t, 1); }
L_4c4ca4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c4cc0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4c4cc8;
L_4c4cb8:;
  x[11] = (uint32_t)((uint32_t)x[10]);
  goto L_4c4cd4;
L_4c4cc0:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c4cb8;
L_4c4cc8:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffbULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (4))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (64))), &t, 1); }
L_4c4cd4:;
  x[10] = (uint32_t)((uint32_t)x[11] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[24]), &t, 2); }
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_4c4d58;
L_4c4ce0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (56))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint32_t)x[14] << 2)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (8))), &t, 4); }
  if ((fz || fn != fv)) goto L_4c4d18;
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (40))), &t, 4); }
  goto L_4c4d20;
L_4c4d18:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffff7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (64))), &t, 1); }
L_4c4d20:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c4d3c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4c4d44;
L_4c4d34:;
  x[11] = (uint32_t)((uint32_t)x[10]);
  goto L_4c4d50;
L_4c4d3c:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c4d34;
L_4c4d44:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffff7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (8))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (64))), &t, 1); }
L_4c4d50:;
  x[10] = (uint32_t)((uint32_t)x[11] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (2))), &t, 2); }
L_4c4d58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac58e8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac17a0UL)), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c4f68;
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_4c4dfc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_4c4d94;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[22]), &t, 8); }
L_4c4d94:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322608UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15getMiniMapScaleEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (64))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (28))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (64))), &t, 1); }
  x[8] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 4); }
  x[9] = (uint32_t)(0x4dd3ULL);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10620000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 36);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (60))), &t, 4); }
L_4c4dfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_4c4e18;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[22]), &t, 8); }
L_4c4e18:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3225e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase22getMiniMapCameraSwitchEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4c4e58;
  if ((((uint32_t)x[11] >> 12) & 1) != 0) goto L_4c4fd8;
  if ((((uint32_t)x[11] >> 14) & 1) == 0) goto L_4c5004;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ffULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c5030;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c5004;
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  goto L_4c4ff4;
L_4c4e58:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[8] = (uint32_t)(0xffffffffffffff88ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x2000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((uint32_t)x[8] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 15));
  x[10] = (uint32_t)(0x78ULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  if ((((uint32_t)x[11] >> 14) & 1) != 0) goto L_4c4e88;
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x1000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[11] = (uint64_t)r; }
  x[10] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[11]);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4c4f68;
L_4c4e88:;
  x[13] = (uint32_t)(0x6667ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (64))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 48) << 8);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x66660000ULL);
  x[15] = (uint32_t)(0x81b5ULL);
  x[14] = (uint32_t)((uint32_t)x[10] << 8);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x1b4e0000ULL);
  x[16] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[14] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[15] = x[16] >> 63;
  x[16] = (uint64_t)((int64_t)x[16] >> 35);
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[16] = x[13] >> 63;
  x[13] = (uint64_t)((int64_t)x[13] >> 35);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[16]);
  x[16] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 37);
  x[11] = (uint32_t)((uint32_t)x[11] | 0xcULL);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[16]);
  x[16] = x[14] >> 63;
  x[14] = (uint64_t)((int64_t)x[14] >> 37);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (64))), &t, 1); }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[16]);
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5700UL)), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[9]);
  x[16] = (uint32_t)((uint32_t)x[16] << 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[17]);
  x[17] = (uint32_t)((uint32_t)x[17] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[21] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[21] + (4))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[21] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[21] + (36))) + 4), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[10] >> 31));
  x[13] = (uint32_t)((uint32_t)x[16] << 1);
  x[15] = (uint32_t)(-(uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(-(uint32_t)x[13]));
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[13] = (uint32_t)(-(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(-(uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[21] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[21] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[21] + (52))) + 4), &t, 4); }
  goto L_4c4f6c;
L_4c4f68:;
  x[8] = (uint32_t)(0ULL);
L_4c4f6c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c4fb4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
L_4c4f88:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4c5078;
L_4c4f94:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c4fcc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[8] + (-2));
L_4c4fac:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 2); }
  goto L_4c5078;
L_4c4fb4:;
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_4c5070;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xfffffffffffffffeULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  goto L_4c4f88;
L_4c4fcc:;
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_4c519c;
  x[9] = (uint32_t)(0ULL);
  goto L_4c5078;
L_4c4fd8:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x101ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c5030;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c5004;
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
L_4c4ff4:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  if ((((uint32_t)x[11] >> 13) & 1) != 0) goto L_4c503c;
  goto L_4c500c;
L_4c5004:;
  x[8] = (uint32_t)(0ULL);
  if ((((uint32_t)x[11] >> 13) & 1) != 0) goto L_4c503c;
L_4c500c:;
  if ((((uint32_t)x[11] >> 15) & 1) == 0) goto L_4c506c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ffULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c5068;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c506c;
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  goto L_4c5058;
L_4c5030:;
  x[8] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[23]), &t, 2); }
  if ((((uint32_t)x[11] >> 13) & 1) == 0) goto L_4c500c;
L_4c503c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c5068;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c506c;
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
L_4c5058:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4c4f6c;
  goto L_4c5070;
L_4c5068:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[25]), &t, 2); }
L_4c506c:;
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4c4f6c;
L_4c5070:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_4c4f94;
L_4c5078:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x300ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  if ((fz || fn != fv)) goto L_4c5098;
  x[8] = (uint32_t)(0x300ULL);
  goto L_4c50a4;
L_4c5098:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x301ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c50ac;
  x[8] = (uint32_t)(0xfd00ULL);
L_4c50a4:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[25]), &t, 2); }
L_4c50ac:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x100ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 2); }
  if ((fz || fn != fv)) goto L_4c50d0;
  x[8] = (uint32_t)(0xff00ULL);
  goto L_4c50dc;
L_4c50d0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x401ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c50e4;
  x[8] = (uint32_t)(0xfc00ULL);
L_4c50dc:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[23]), &t, 2); }
L_4c50e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_4c5100;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[22]), &t, 8); }
L_4c5100:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3225d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase20getMiniMapShowSwitchEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4c5184;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_4c5128;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[22]), &t, 8); }
L_4c5128:;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3225c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase20setMiniMapShowSwitchEb
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xcfULL);
  x[11] = (uint32_t)(0x30ULL);
  x[0] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1516))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  x[10] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & ~(uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1516))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  return lift_x01{x[0], x[1]};
L_4c5184:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_4c519c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0xfffffffffffffffeULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[8] + (2));
  goto L_4c4fac;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4c4a54(0x4c4a54UL, (void *)&asm_4c4a54);
