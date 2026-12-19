#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x43638c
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

static lift_x01 asm_43638c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[21] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_436490;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[19] = x[0];
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (256))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (256))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (192))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x118ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  if ((((uint32_t)x[21] >> 20) & 1) != 0) goto L_4364b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (192))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (232))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (456))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & 0xffffULL) << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (152))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff00ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (156))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (456))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (180))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (81))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (80))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (456))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (262))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (456);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  goto L_436570;
L_436490:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[21] >> 20) & 1) != 0) goto L_43668c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (456))), &t, 8); }
  goto L_436698;
L_4364b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (232))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (80))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (192))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (152))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (156))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (81))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (180))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (262))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (480);
L_436570:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (202))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[1] = x[20];
  x[9] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (152))), 4); v[0] = (u128)t; }
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a8de4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13adjust_personEiP8CHARDATA
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (202))), 1); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (152))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4365b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0da0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
L_4365b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 1); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)(0x118ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[1] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4365dc;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 1); x[1] = (uint64_t)t; }
L_4365dc:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a3eb8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetCharacterEP8CHARDATAi
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4365f4;
  x[21] = x[0];
  if (x[0] != 0) goto L_436608;
L_4365f4:;
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  free((void *)x[0]);
  return lift_x01{x[0], x[1]};
L_436608:;
  x[0] = x[20];
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[21] + (144))), &t, 8); }
  free((void *)x[0]);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a90fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FadeCharactorEP8CHARDATA
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_436640;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_436640;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c98UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
L_436640:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (202))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xfULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_436698;
  x[11] = 0x43666cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902ad0UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x902ad0UL);
  switch (x[11]) { case 0x43666cULL: goto L_43666c; case 0x436698ULL: goto L_436698; case 0x4366a8ULL: goto L_4366a8; case 0x4366bcULL: goto L_4366bc; case 0x4366e8ULL: goto L_4366e8; case 0x43670cULL: goto L_43670c; default: abort(); }  // jump table
L_43666c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (248))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  x[10] = (uint32_t)(0x42ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (202))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (248))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (276))), &t, 1); }
  goto L_436698;
L_43668c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (480))), &t, 8); }
L_436698:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_4366a8:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  x[9] = (uint32_t)(0x2fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (202))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (276))), &t, 1); }
  goto L_436698;
L_4366bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4985f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetLightEnemyEs
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (202))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_436718;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (244))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x40ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (202))), &t, 1); }
  x[9] = (uint32_t)(0x2eULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (244))), &t, 4); }
  goto L_436728;
L_4366e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (244))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (202))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7ffffffeULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (244))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (81))), &t, 1); }
  goto L_436698;
L_43670c:;
  x[8] = (uint32_t)(0x2eULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (276))), &t, 1); }
  goto L_436698;
L_436718:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (244))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (202))), &t, 1); }
  x[9] = (uint32_t)(0x2fULL);
L_436728:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (276))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (248))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (244))), &t, 4); }
  x[8] = (uint32_t)(0x4bULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (277))), &t, 1); }
  x[8] = (uint32_t)(0x804ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x40000ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (248))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (83))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (92))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (152))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  x[9] = (uint32_t)(0xffffffffc2800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (88))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (156))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x800080ULL);
  x[9] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (92))), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (90))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (200))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (82))), &t, 1); }
  goto L_436698;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_43638c(0x43638cUL, (void *)&asm_43638c);
