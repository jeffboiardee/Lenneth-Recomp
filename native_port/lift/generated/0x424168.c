#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN11CVPDataBase8SaveDataEib @ 0x324168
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

static lift_x01 asm_324168(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[1]);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  if ((((uint32_t)x[2] >> 0) & 1) != 0) goto L_3241b8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40fc48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17MergeCampSaveDataEv
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40ee4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18UpdateCampSaveDataEbbhh
L_3241b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[24] = (uint64_t)t; }
  if (x[24] == 0) goto L_3245f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[22] = (uint64_t)t; }
  if (x[22] == 0) goto L_3245f8;
  x[0] = (uint32_t)(0xdcULL);
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  x[21] = x[0];
  x[0] = (uint32_t)(0x2364ULL);
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 16), 16); v[1] = (u128)t; }
  x[2] = (uint32_t)(0x2364ULL);
  x[1] = x[22];
  x[20] = x[0];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[21]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (64))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (64))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (32))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[21] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[21] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[21] + (32))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (128))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (128))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (96))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (96))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[21] + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[21] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[21] + (96))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[24] + (204))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (176))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (176))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24] + (160))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (204))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[21] + (176))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[21] + (176))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[21] + (160))), &t, 16); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5e48UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_324250;
  x[0] = (uint32_t)(0x594ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2f4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CVPSystemData10StSaveDataC2Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[24]), &t, 8); }
L_324250:;
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[22] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (21))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_324264;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (44))), &t, 1); }
L_324264:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_324578;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_324294;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC2Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[26]), &t, 8); }
L_324294:;
  x[9] = (uint32_t)(0x2360ULL);
  x[8] = 0ULL;
  x[28] = (uint32_t)(0xffffffffffffffffULL);
  x[25] = x[20] + x[9];
  x[27] = (uint64_t)&LIFT_DATA_AT(0x8dcda4UL);
L_3242ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[28] & 0xffULL);
  x[8] = x[8] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] ^ (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2))), 4); x[9] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[9] ^ (uint64_t)(uint32_t)((uint32_t)x[28] >> 8));
  if (!fz) goto L_3242ac;
  if (x[22] != 0) goto L_3242e4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC2Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[26]), &t, 8); }
L_3242e4:;
  x[28] = (uint32_t)(~(uint32_t)x[28]);
  x[26] = (uint32_t)(0xffffffffffffffffULL);
  x[8] = (uint32_t)(0xffffffffffffdc9cULL);
  x[9] = x[20];
L_3242f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (1);
  x[11] = (uint32_t)((uint32_t)x[26] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[10] = (uint32_t)((uint32_t)x[11] ^ (uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 2))), 4); x[10] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[10] ^ (uint64_t)(uint32_t)((uint32_t)x[26] >> 8));
  if (!fc) goto L_3242f4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_32432c;
  x[0] = (uint32_t)(0x594ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2f4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CVPSystemData10StSaveDataC2Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[24]), &t, 8); }
L_32432c:;
  x[8] = x[22] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[19] << 3);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[8] + (268))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[22] = (uint64_t)t; }
  x[26] = (uint32_t)(~(uint32_t)x[26]);
  x[27] = (uint32_t)((uint32_t)x[19] << 1);
  if (x[22] != 0) goto L_324358;
  x[0] = (uint32_t)(0x594ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2f4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CVPSystemData10StSaveDataC2Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[24]), &t, 8); }
L_324358:;
  x[8] = (uint64_t)(((int64_t)(x[27] << 32)) >> 32) << 2;
  x[8] = x[8] | 0x4ULL;
  x[8] = x[22] + x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[8] + (268))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (193))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (194))), 1); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[2] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (192))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (195))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (193))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (195))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (198))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (196))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (194))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (197))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (198))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (201))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (196))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (199))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (197))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (200))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (201))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (204))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (199))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (202))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (200))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (203))), 1); x[10] = (uint64_t)t; }
  v[0] = ((u128)0x8080808080808080ULL << 64) | 0x8080808080808080ULL;
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  v[1] = (v[1] ^ v[0]);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (204))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (207))), 1); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[21]), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 16), 16); v[1] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (202))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (205))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (203))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (206))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  v[2] = (v[2] ^ v[0]);
  v[3] = (v[3] ^ v[0]);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (207))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (210))), 1); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[21] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[21] + (16))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 16), 16); v[3] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (205))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (208))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (206))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (209))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  v[1] = (v[1] ^ v[0]);
  v[2] = (v[2] ^ v[0]);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (210))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (213))), 1); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[21] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[21] + (48))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 16), 16); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (208))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (211))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (209))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (212))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  v[3] = (v[3] ^ v[0]);
  v[1] = (v[1] ^ v[0]);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (213))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (216))), 1); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[21] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[21] + (80))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (128))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (128))) + 16), 16); v[3] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (211))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (214))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (212))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (215))), 1); x[10] = (uint64_t)t; }
  v[2] = (v[2] ^ v[0]);
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)((x[21] + (112))), &t, 16); }
  v[1] = (v[1] ^ v[0]);
  v[2] = (v[3] ^ v[0]);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (216))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (219))), 1); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[21] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[21] + (128))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (160))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (160))) + 16), 16); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (214))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (217))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (215))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (218))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  v[1] = (v[1] ^ v[0]);
  v[2] = (v[2] ^ v[0]);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (219))), &t, 1); }
  x[8] = 0xffffffffffffdca0ULL;
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[21] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[21] + (160))) + 16), &t, 16); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (217))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (218))), &t, 1); }
L_324524:;
  x[9] = x[20] + x[8];
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (9056))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (9072))), 16); v[2] = (u128)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x20ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  v[1] = (v[1] ^ v[0]);
  v[2] = (v[2] ^ v[0]);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (9056))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[9] + (9072))), &t, 16); }
  if (!fz) goto L_324524;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (3))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  x[11] = (uint32_t)((uint32_t)x[11] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (3))), &t, 1); }
L_324578:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[25] = (uint64_t)t; }
  x[0] = sp;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (96))), 8); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8dcd2cUL);
  x[4] = (uint32_t)((uint32_t)x[19]);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8dcd2cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x323938UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_323938
  x[2] = sp;
  x[1] = (uint32_t)(0xdcULL);
  x[0] = x[21];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a5650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11_saveBinaryPhiPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (88))), 8); x[3] = (uint64_t)t; }
  x[0] = sp;
  x[2] = x[22];
  x[4] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x323938UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_323938
  x[2] = sp;
  x[1] = (uint32_t)(0x2364ULL);
  x[0] = x[20];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a5650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11_saveBinaryPhiPKci
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3245f4;
  x[0] = (uint32_t)(0x594ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2f4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CVPSystemData10StSaveDataC2Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[24]), &t, 8); }
L_3245f4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x324648UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CVPSystemData4SaveEv
L_3245f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32462c;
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
  x[0] = (uint32_t)(0ULL);
  sp = sp + (368);
  return lift_x01{x[0], x[1]};
L_32462c:;
  abort();
  goto L_324634;
L_324634:;
  x[19] = x[0];
  x[0] = x[22];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_324168(0x324168UL, (void *)&asm_324168);
