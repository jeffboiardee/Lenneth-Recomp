#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN11XpMsgWindow8drawRectEPmRPhiffffi @ 0x3f7684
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

static lift_x01 asm_3f7684(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[22] = (uint32_t)((uint32_t)x[4]);
  v[9] = v[3];
  v[14] = v[2];
  v[10] = v[1];
  v[11] = v[0];
  x[23] = (uint32_t)((uint32_t)x[3]);
  x[20] = x[2];
  x[21] = x[1];
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f7cfc;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3f76f0;
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f74ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11XpMsgWindow4initEi
L_3f76f0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f777c;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 4), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)(0x40e00000ULL);
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  v[0] = v[11];
  v[3] = v[2];
  v[1] = v[10];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (56))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (56))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f777c:;
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[14])));
  v[8] = (u128)(uint64_t)(0xc0e00000ULL);
  v[15] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f7814;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 4), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)(0x40e00000ULL);
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  v[0] = v[15];
  v[3] = v[2];
  v[1] = v[10];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (76))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (76))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f7814:;
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[9])));
  v[13] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f78a8;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (88))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (88))) + 4), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)(0x40e00000ULL);
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  v[0] = v[11];
  v[3] = v[2];
  v[1] = v[13];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (84))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (96))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (96))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f78a8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f7934;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (108))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (108))) + 4), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)(0x40e00000ULL);
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  v[0] = v[15];
  v[3] = v[2];
  v[1] = v[13];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (116))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (116))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f7934:;
  v[12] = (u128)(uint64_t)(0x40e00000ULL);
  v[8] = (u128)(uint64_t)(0xc1600000ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[15] & 0xffffffffULL)); memcpy((void *)(((x[29] + (-40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[14] & 0xffffffffULL)); memcpy((void *)(((x[29] + (-40))) + 4), &t, 4); }
  v[15] = lift_fbits((lift_f32(v[11]) + lift_f32(v[12])));
  v[14] = lift_fbits((lift_f32(v[14]) + lift_f32(v[8])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f79d4;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (128))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (128))) + 4), 4); v[1] = (u128)t; }
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[3] = (u128)(uint64_t)(0x40e00000ULL);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  v[0] = v[15];
  v[1] = v[10];
  v[2] = v[14];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (124))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (136))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (136))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f79d4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f7a60;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (148))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (148))) + 4), 4); v[1] = (u128)t; }
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[3] = (u128)(uint64_t)(0x40e00000ULL);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  v[0] = v[15];
  v[1] = v[13];
  v[2] = v[14];
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (156))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (156))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f7a60:;
  v[13] = lift_fbits((lift_f32(v[10]) + lift_f32(v[12])));
  v[12] = v[9];
  v[14] = lift_fbits((lift_f32(v[9]) + lift_f32(v[8])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f7af8;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (168))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (168))) + 4), 4); v[1] = (u128)t; }
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-40))), 4); v[0] = (u128)t; }
  x[7] = (uint32_t)(0x8080ULL);
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = (u128)(uint64_t)(0x40e00000ULL);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  v[1] = v[13];
  v[3] = v[14];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (164))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f7af8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f7b84;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (188))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (188))) + 4), 4); v[1] = (u128)t; }
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = (u128)(uint64_t)(0x40e00000ULL);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  v[1] = v[13];
  v[3] = v[14];
  v[0] = v[11];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (196))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (196))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f7b84:;
  v[0] = (u128)(uint64_t)(0x40000000ULL);
  v[11] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[10] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-36))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0xc0800000ULL);
  v[8] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[9] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f7c50;
  x[8] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[22] << 1));
  x[9] = (uint32_t)(0x8081ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x80800000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (28))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (28))) + 4), 4); v[1] = (u128)t; }
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  v[0] = v[11];
  v[1] = v[10];
  v[2] = v[9];
  v[3] = v[8];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (98))), &t, 2); }
L_3f7c50:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3f7cfc;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x999aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x421d0000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[3] = lift_fbits((lift_f32(v[9]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[8]) / lift_f32(v[2])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  x[4] = (uint32_t)(0x8080ULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(0x8080ULL);
  v[6] = lift_fbits((lift_f32(v[3]) * lift_f32(v[0])));
  v[7] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  v[0] = v[11];
  v[1] = v[10];
  v[2] = v[9];
  v[3] = v[8];
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb1a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z21xpSetPrimPolyBoxGT4FPPmRPhjjjjjjffffffffii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 4), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x90ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (104))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[12]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (98))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
L_3f7cfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[14] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3f7684(0x3f7684UL, (void *)&asm_3f7684);
