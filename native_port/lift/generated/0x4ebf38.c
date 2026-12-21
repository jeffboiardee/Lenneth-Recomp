#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x3ebf38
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

static lift_x01 asm_3ebf38(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0128UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b20UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (16))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[24]), &t, 16); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (16))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (12))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfef0UL)), 8); x[22] = (uint64_t)t; }
  x[19] = x[0];
  if ((uint32_t)x[9] == 0) goto L_3ec478;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[23] + (24))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[23] + (24))) + 4), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] != 0) goto L_3ec478;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (28))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  x[9] = (uint32_t)(({ uint32_t v_ = (uint32_t)(uint32_t)x[8]; unsigned r_ = (6); r_ ? (uint32_t)((v_ >> r_) | (v_ << (32 - r_))) : v_; }));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x9ULL);
  if ((fc && !fz)) goto L_3ec050;
  x[11] = 0x3ebfd0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e9c00UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x8e9c00UL);
  switch (x[11]) { case 0x3ebfd0ULL: goto L_3ebfd0; case 0x3ebff0ULL: goto L_3ebff0; case 0x3ec010ULL: goto L_3ec010; case 0x3ec030ULL: goto L_3ec030; case 0x3ec050ULL: goto L_3ec050; default: abort(); }  // jump table
L_3ebfd0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ULL);
  x[10] = (uint32_t)(0x4ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9]));
  goto L_3ec050;
L_3ebff0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ULL);
  x[10] = (uint32_t)(0x5ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  goto L_3ec050;
L_3ec010:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ULL);
  x[10] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x2ULL);
  goto L_3ec04c;
L_3ec030:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ULL);
  x[10] = (uint32_t)(0x7ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x3ULL);
L_3ec04c:;
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_3ec050:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[28] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9]) + 0), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9]) + 4), 4); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7e90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glViewport
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xc11ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glScissor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac48b8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef8UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3190UL)), 8); x[20] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3ec208;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 4); x[1] = (uint64_t)t; }
  x[8] = x[25] + (24);
  x[26] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x8d40ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[27]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(x[20]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc630UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindFramebuffer
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[28] = x[20];
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7e90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glViewport
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xc11ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glScissor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  v[2] = (u128)(uint64_t)(0ULL);
  v[3] = (u128)(uint64_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cf2d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glClearColor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x4000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7ca0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glClear
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8d40ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[27]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(x[28]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc630UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindFramebuffer
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7e90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glViewport
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xc11ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[3] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[20] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glScissor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (49))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (50))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (51))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (50))), 1); v[3] = (u128)t; }
  x[8] = (uint32_t)(0x437f0000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[4])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cf2d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glClearColor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x4000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7ca0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glClear
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
L_3ec208:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (128))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb26108UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (30))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb26110UL)), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb26118UL)), &t, 4); }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)(0x140ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (128))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x280ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x1e0ULL);
  if (fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[9] = (uint32_t)(0xf0ULL);
  x[27] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_3ec45c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (12))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_3ec274;
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_3ec270;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ecb4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu21OffScreenToDrawBufferEv
L_3ec270:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (12))), &t, 4); }
L_3ec274:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3ec450;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[25] + (24);
  x[0] = (uint32_t)(0x8d40ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc630UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindFramebuffer
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  x[28] = x[20];
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7e90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glViewport
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xc11ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glScissor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  v[2] = (u128)(uint64_t)(0ULL);
  v[3] = (u128)(uint64_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cf2d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glClearColor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x4000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7ca0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glClear
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef8UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8d40ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[25] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc630UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindFramebuffer
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7e90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glViewport
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xc11ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glScissor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (49))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (50))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (51))), 1); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x437f0000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (50))), 1); v[3] = (u128)t; }
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[4])));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[4])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cf2d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glClearColor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x4000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7ca0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glClear
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3ec450;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[28]), &t, 4); }
  x[0] = (uint32_t)(0x8d40ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc630UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindFramebuffer
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7e90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glViewport
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xc11ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glScissor
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
L_3ec450:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 4); }
L_3ec45c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93c8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffdfULL);
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[23] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[23] + (22))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[23] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8c9000UL);
L_3ec478:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x200ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3ec4b4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3ec50c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 4); }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_3ec4f8;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8e9be0UL)), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[22] + (16))), &t, 16); }
  goto L_3ec50c;
L_3ec4b4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3ec50c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_3ec504;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3ec50c;
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[9] = x[9] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e9cd8UL) + (x[9] << 0))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e9cf8UL) + (x[9] << 0))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[22] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[22] + (16))) + 8), &t, 8); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x8e9cf8UL);
  goto L_3ec508;
L_3ec4f8:;
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 4); }
  goto L_3ec50c;
L_3ec504:;
  x[8] = (uint32_t)(0x4ULL);
L_3ec508:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 4); }
L_3ec50c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void FUN_004ebf38(undefined8 *param_1) LIFT_C_LABEL("FUN_004ebf38");
void FUN_004ebf38(undefined8 *param_1)
{
  asm_3ebf38((uint64_t)(uintptr_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3ebf38(0x3ebf38UL, (void *)&asm_3ebf38);
