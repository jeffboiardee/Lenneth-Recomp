#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap13ScanVoiceFuncEv @ 0x4e0f54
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

static lift_x01 asm_4e0f54(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp + (-48)), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (948))), 1); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4e133c;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (951))), 1); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1528UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (-1);
  x[19] = x[9] + (x[8] << 4);
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_4e110c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (950))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + (x[10] << 2);
  if (fz) goto L_4e0ff4;
  if ((uint32_t)x[11] != 0) goto L_4e110c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (624))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e1020;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (640))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e103c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (656))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e1044;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (672))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e1060;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (688))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e107c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (704))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e1084;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (720))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e10a0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (736))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_4e110c;
  x[11] = x[21] + (728);
  goto L_4e10a4;
L_4e0ff4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (624))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e100c;
  x[11] = x[21] + (616);
  goto L_4e10e0;
L_4e100c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (640))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e1028;
  x[11] = x[21] + (632);
  goto L_4e10e0;
L_4e1020:;
  x[11] = x[21] + (616);
  goto L_4e10a4;
L_4e1028:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (656))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e104c;
  x[11] = x[21] + (648);
  goto L_4e10e0;
L_4e103c:;
  x[11] = x[21] + (632);
  goto L_4e10a4;
L_4e1044:;
  x[11] = x[21] + (648);
  goto L_4e10a4;
L_4e104c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (672))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e1068;
  x[11] = x[21] + (664);
  goto L_4e10e0;
L_4e1060:;
  x[11] = x[21] + (664);
  goto L_4e10a4;
L_4e1068:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (688))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e108c;
  x[11] = x[21] + (680);
  goto L_4e10e0;
L_4e107c:;
  x[11] = x[21] + (680);
  goto L_4e10a4;
L_4e1084:;
  x[11] = x[21] + (696);
  goto L_4e10a4;
L_4e108c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (704))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e10bc;
  x[11] = x[21] + (696);
  goto L_4e10e0;
L_4e10a0:;
  x[11] = x[21] + (712);
L_4e10a4:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[11] + (12))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (14))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (951))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  goto L_4e1108;
L_4e10bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (720))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e10d0;
  x[11] = x[21] + (712);
  goto L_4e10e0;
L_4e10d0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (736))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e10f4;
  x[11] = x[21] + (728);
L_4e10e0:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[11] + (13))), 1); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4e110c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (14))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e110c;
L_4e10f4:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (950))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fz || fn != fv)) ? ~0ULL : 0ULL);
L_4e1108:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (951))), &t, 1); }
L_4e110c:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (953))), 1); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_4e1338;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (949))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e133c;
  x[8] = x[9] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (952))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[8] + (x[9] << 2);
  if (fz) goto L_4e1180;
  if ((uint32_t)x[10] != 0) goto L_4e133c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (954))), 2); x[10] = (uint64_t)t; }
  x[11] = x[8] + (x[9] << 2);
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (954))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4e133c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (624))), 2); x[11] = (uint64_t)t; }
  x[10] = x[21] + (616);
  x[12] = x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e1248;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (640))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e11d4;
  x[12] = x[21] + (632);
  goto L_4e1248;
L_4e1180:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (956))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c896cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver12CheckExistSEEj
  if ((uint32_t)x[0] == 0) goto L_4e11a8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (953))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4e133c;
  goto L_4e1338;
L_4e11a8:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0d90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11EndFileReadEii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (952))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (954))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (952))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fz || fn != fv)) ? ~0ULL : 0ULL);
  goto L_4e132c;
L_4e11d4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (656))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e11e8;
  x[12] = x[21] + (648);
  goto L_4e1248;
L_4e11e8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (672))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e11fc;
  x[12] = x[21] + (664);
  goto L_4e1248;
L_4e11fc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (688))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e1210;
  x[12] = x[21] + (680);
  goto L_4e1248;
L_4e1210:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (704))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e1224;
  x[12] = x[21] + (696);
  goto L_4e1248;
L_4e1224:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (720))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e1238;
  x[12] = x[21] + (712);
  goto L_4e1248;
L_4e1238:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (736))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e1268;
  x[12] = x[21] + (728);
L_4e1248:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[12] + (13))), 1); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4e133c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (14))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_4e133c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e12ec;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (640))), 2); x[12] = (uint64_t)t; }
L_4e1268:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e1278;
  x[10] = x[21] + (632);
  goto L_4e12ec;
L_4e1278:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (656))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e128c;
  x[10] = x[21] + (648);
  goto L_4e12ec;
L_4e128c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (672))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e12a0;
  x[10] = x[21] + (664);
  goto L_4e12ec;
L_4e12a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (688))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e12b4;
  x[10] = x[21] + (680);
  goto L_4e12ec;
L_4e12b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (704))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e12c8;
  x[10] = x[21] + (696);
  goto L_4e12ec;
L_4e12c8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (720))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e12dc;
  x[10] = x[21] + (712);
  goto L_4e12ec;
L_4e12dc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (736))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e134c;
  x[10] = x[21] + (728);
L_4e12ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[19] = (uint64_t)t; }
L_4e12f0:;
  x[8] = x[8] + (x[9] << 2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[8] | 0x7f00ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD9GetLengthEi
  x[4] = (uint32_t)((uint32_t)x[0]);
  x[2] = (uint32_t)(0x2ULL);
  x[5] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[3] = 0ULL;
  x[6] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlayVoicePhtiPiiii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (953))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (956))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4e132c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (953))), &t, 1); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4e133c;
L_4e1338:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (948))), &t, 1); }
L_4e133c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_4e134c:;
  x[19] = 0ULL;
  goto L_4e12f0;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4e0f54(0x4e0f54UL, (void *)&asm_4e0f54);
