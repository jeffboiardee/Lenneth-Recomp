#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x56ca68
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

static lift_x01 asm_56ca68(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (60))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_56caa4;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 2); }
  goto L_56d304;
L_56caa4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_56cc00;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[20] = (uint64_t)t; }
  x[10] = 0x56cad4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91590cUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91590cUL);
  switch (x[10]) { case 0x56cad4ULL: goto L_56cad4; case 0x56cb1cULL: goto L_56cb1c; case 0x56cb34ULL: goto L_56cb34; case 0x56cc28ULL: goto L_56cc28; case 0x56cc44ULL: goto L_56cc44; case 0x56cce0ULL: goto L_56cce0; default: abort(); }  // jump table
L_56cad4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1f39ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x547cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Flash_RealTimeTexv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9158d0UL)), 8); v[0] = (u128)t; }
  x[0] = sp;
  x[1] = x[20];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x915000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam10storeImageEPK8PS1_RECTPj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9158d8UL)), 8); v[0] = (u128)t; }
  x[1] = x[20] + (32768);
  x[0] = sp;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x915000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam10storeImageEPK8PS1_RECTPj
  goto L_56cd20;
L_56cb1c:;
  x[8] = (uint32_t)(0x5ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (63))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (63))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56cd34;
  goto L_56cdc4;
L_56cb34:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (64))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] + (32));
  x[11] = (uint32_t)((uint32_t)x[11] + (16));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (46))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[10] = (uint32_t)(0x400ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x401ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 2); }
  if ((fn != fv)) goto L_56cb78;
  x[9] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (46))), &t, 2); }
L_56cb78:;
  x[10] = (uint32_t)(((uint32_t)x[9] >> 24) & 0x7fULL);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[11] = (uint32_t)(((uint32_t)x[11] >> 24) & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 7));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (48));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (36))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (54))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 2); }
  if ((fn == fv)) goto L_56cd2c;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (56))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (63))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56cd34;
  goto L_56cdc4;
L_56cc00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[20] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52ae8UL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52ae8UL) + (x[8] << 0))), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52ae8UL);
  goto L_56d304;
L_56cc28:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (63))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_56d32c;
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (46))), &t, 2); }
  goto L_56cd28;
L_56cc44:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  x[13] = (uint32_t)((uint32_t)x[9] + (-8));
  x[11] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (46))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[12] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (54))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (42))), &t, 2); }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_56d350;
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_56d360;
L_56cc88:;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_56d370;
L_56cc90:;
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_56d37c;
L_56cc94:;
  x[11] = (uint32_t)(((uint32_t)x[9] >> 24) & 0x7fULL);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 24) & 0x7fULL);
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] >> 7);
  x[13] = (uint32_t)(0x100ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[12] >> 7));
  x[11] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (36))), &t, 2); }
  if ((!fz && fn == fv)) goto L_56cd2c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_56cd2c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_56cd2c;
  x[8] = (uint32_t)(0x4ULL);
  goto L_56cd28;
L_56cce0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9158d0UL)), 8); v[0] = (u128)t; }
  x[0] = sp;
  x[1] = x[20];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x915000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9158d8UL)), 8); v[0] = (u128)t; }
  x[1] = x[20] + (32768);
  x[0] = sp;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x915000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1f39ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x547cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Flash_RealTimeTexv
L_56cd20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_56cd28:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
L_56cd2c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (63))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56cdc4;
L_56cd34:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[23] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbac0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10SetDrawStpEP6DR_STPi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1064))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1064))), 8); x[8] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[23] + (1064))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[24] = (uint64_t)t; }
  x[20] = x[24] + (16);
  x[0] = x[20];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbac0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10SetDrawStpEP6DR_STPi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1064))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[24] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1064))), 8); x[8] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[23] + (1064))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (63))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56cdc4;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (63))), &t, 1); }
L_56cdc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56d304;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[24] = (uint64_t)t; }
  x[0] = x[20];
  x[23] = x[24] + (1056);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbac0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10SetDrawStpEP6DR_STPi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (1056))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (1056))), 8); x[8] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[24] + (1056))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[6] = x[8] + (1384);
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[9] >> 21) & 0x3ffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[13] = (uint32_t)(((uint32_t)x[10] >> 21) & 0x3ffULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 58));
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 58));
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[10] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] + (255));
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_56d21c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(0x70ULL);
  x[5] = (uint32_t)(0xe0ULL);
  x[2] = (uint32_t)((uint32_t)x[3] + (uint64_t)((int32_t)(uint32_t)x[2] >> 8));
  x[3] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[5]);
  x[4] = (uint32_t)((uint32_t)x[4] - (uint64_t)((int32_t)(uint32_t)x[3] >> 8));
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[5] >> 8));
  x[10] = (uint32_t)(0x8080ULL);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[1]));
  x[1] = (uint32_t)((uint32_t)x[1] + (224));
  x[3] = (uint32_t)(0x8a00ULL);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[4]));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[5]));
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x12800000ULL);
  x[11] = (uint32_t)(0xff00ULL);
  x[12] = (uint32_t)(0x2ULL);
  v[0] = (u128)0x0ULL;
  x[13] = (uint32_t)(0x43000000ULL);
  x[14] = (uint32_t)(0x100ULL);
  x[15] = (uint32_t)(0x1ULL);
  x[16] = (uint32_t)(0x10000ULL);
  x[17] = (uint32_t)(0x102ULL);
  x[0] = (uint32_t)(0x18000ULL);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[1]));
  x[1] = (uint32_t)(0x104ULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x10000ULL);
  x[4] = (uint32_t)(0x41400000ULL);
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[3])));
  x[5] = (uint32_t)(0x106ULL);
L_56cf04:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[6]), 8); x[6] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[6]), 8); x[7] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[6] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[6] + (12))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[6] + (92))), &t, 8); }
  x[7] = x[7] & 0xfffffffffffffffcULL;
  x[7] = x[7] | 0x1ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[6] + (84))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[6] + (100))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[6] + (112))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[6] + (104))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[6] + (116))), &t, 8); }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)(x[6]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[7] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] << 8);
  x[7] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[7] / (int32_t)(uint32_t)x[9]) : 0);
  x[7] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[7]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[6] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[6] + (20))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[7] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[6] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[6] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[6] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[6] + (28))), &t, 4); }
  x[7] = (uint32_t)((uint32_t)x[7] << 8);
  x[7] = (uint32_t)((uint32_t)x[7] + (-32768));
  x[7] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[7] / (int32_t)(uint32_t)x[9]) : 0);
  x[7] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[7]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[7]));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[6] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[6] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[6] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[6] + (80))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[6] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[6] + (104))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[6] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[6] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[6] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[6] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[6] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[6] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[6] + (68))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[7] = (uint64_t)t; }
  x[7] = x[7] & 0xfffffffffffffffcULL;
  x[7] = x[7] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)(x[6]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[7] = (uint64_t)t; }
  x[6] = (x[6] & ~0x3ULL) | ((x[7] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (1384))), 8); x[7] = (uint64_t)t; }
  x[20] = x[7] + (128);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[6] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (128))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[7] + (136))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[7] + (140))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (220))), &t, 8); }
  x[24] = x[24] & 0xfffffffffffffffcULL;
  x[24] = x[24] | 0x1ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (212))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (228))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[7] + (240))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[7] + (232))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (244))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[7] + (128))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] << 8);
  x[24] = (uint32_t)((uint32_t)x[24] + (-32768));
  x[24] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[24] / (int32_t)(uint32_t)x[9]) : 0);
  x[24] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[24]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (148))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[7] + (148))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[7] + (176))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (176))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[7] + (184))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (156))), &t, 4); }
  x[24] = (uint32_t)((uint32_t)x[16] - ((uint32_t)x[24] << 8));
  x[24] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[24] / (int32_t)(uint32_t)x[9]) : 0);
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[2]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[7] + (172))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (188))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[7] + (204))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[7] + (208))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[7] + (144))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[7] + (232))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[7] + (240))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[7] + (160))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (164))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[7] + (164))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[7] + (192))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (196))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[7] + (196))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[24] = (uint64_t)t; }
  x[24] = x[24] & 0xfffffffffffffffcULL;
  x[24] = x[24] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[7] + (128))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[7] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[7] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (1384))), 8); x[7] = (uint64_t)t; }
  x[20] = x[7] + (128);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[6] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (128))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[7] + (136))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[7] + (140))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (220))), &t, 8); }
  x[24] = x[24] & 0xfffffffffffffffcULL;
  x[24] = x[24] | 0x1ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (212))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (228))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[7] + (240))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[7] + (232))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (244))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[7] + (128))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[16] - ((uint32_t)x[24] << 8));
  x[24] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[24] / (int32_t)(uint32_t)x[9]) : 0);
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[2]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (148))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[7] + (148))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[7] + (176))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (176))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[7] + (184))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (156))), &t, 4); }
  x[24] = (uint32_t)((uint32_t)x[0] - ((uint32_t)x[24] << 8));
  x[24] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[24] / (int32_t)(uint32_t)x[9]) : 0);
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[2]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[7] + (172))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (188))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[7] + (204))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[7] + (208))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[7] + (144))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[7] + (232))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[7] + (240))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[7] + (160))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (164))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[7] + (164))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[7] + (192))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (196))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[7] + (196))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[24] = (uint64_t)t; }
  x[24] = x[24] & 0xfffffffffffffffcULL;
  x[24] = x[24] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[7] + (128))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[7] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[7] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (1384))), 8); x[7] = (uint64_t)t; }
  x[20] = x[7] + (128);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[6] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (128))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[7] + (136))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[7] + (140))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (220))), &t, 8); }
  x[24] = x[24] & 0xfffffffffffffffcULL;
  x[24] = x[24] | 0x1ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (212))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (228))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[7] + (240))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[7] + (232))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[7] + (244))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[7] + (128))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0] - ((uint32_t)x[24] << 8));
  x[24] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[24] / (int32_t)(uint32_t)x[9]) : 0);
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[2]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (148))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[7] + (148))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[7] + (176))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (176))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[7] + (184))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (156))), &t, 4); }
  x[24] = (uint32_t)((uint32_t)x[3] - ((uint32_t)x[24] << 8));
  x[24] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[24] / (int32_t)(uint32_t)x[9]) : 0);
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[2]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[7] + (172))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (188))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[7] + (204))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[7] + (208))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[7] + (144))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[7] + (232))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[7] + (160))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (164))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[7] + (164))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[7] + (192))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[7] + (196))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[7] + (196))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[7] + (240))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[24] = (uint64_t)t; }
  x[24] = x[24] & 0xfffffffffffffffcULL;
  x[24] = x[24] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[7] + (128))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[7] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[7] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (1384))), 8); x[7] = (uint64_t)t; }
  x[7] = x[7] + (128);
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[6] + (1384))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[7] + (1384);
  if ((fn != fv)) goto L_56cf04;
L_56d21c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[6]), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbac0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10SetDrawStpEP6DR_STPi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[12] = (uint32_t)(0xf4ULL);
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[19] = (x[19] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac43a8UL)), 8); x[10] = (uint64_t)t; }
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[10];
  x[10] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (27))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (32))), &t, 16); }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4800UL)), 8); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (43))), &t, 1); }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[13];
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (48))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (1408))), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1408))), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (1408))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
L_56d304:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56d384;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_56d32c:;
  x[8] = (uint32_t)(0x60ULL);
  x[9] = (uint32_t)(0x4000400ULL);
  x[10] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (54))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (46))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (32))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (63))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56cd34;
  goto L_56cdc4;
L_56d350:;
  x[8] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (48))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_56cc88;
L_56d360:;
  x[9] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (46))), &t, 2); }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  if ((((uint32_t)x[10] >> 31) & 1) == 0) goto L_56cc90;
L_56d370:;
  x[10] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (42))), &t, 2); }
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_56cc94;
L_56d37c:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (54))), &t, 2); }
  goto L_56cc94;
L_56d384:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_56ca68(0x56ca68UL, (void *)&asm_56ca68);
