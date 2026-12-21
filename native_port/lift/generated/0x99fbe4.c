#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x89fbe4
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

static lift_x01 asm_89fbe4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-1344);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[29] + (124))), &t, 4); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac13f8UL)), 8); x[1] = (uint64_t)t; }
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[22] = x[3];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[29] + (1432))), &t, 8); }
  if ((!fc || fz)) goto L_89fc4c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x34ULL);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[29] + (112))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[2] = (uint64_t)t; }
L_89fc4c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (124))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89fdd0;
  x[0] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (232))), 8); x[20] = (uint64_t)t; }
L_89fc5c:;
  if (x[20] != 0) goto L_89fc80;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (44))), &t, 4); }
  x[2] = (uint32_t)(0x34ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_89fc80:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_89fca8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[3] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)(0x1ULL);
  x[2] = 0x620ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[22]), &t, 8); }
L_89fca8:;
  x[23] = x[20] + (1);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (280))), &t, 8); }
  x[26] = x[23];
  x[25] = (uint32_t)(0x1ULL);
  x[28] = (uint32_t)(0x0ULL);
  x[27] = x[29] + (1168);
  x[24] = (uint32_t)(0x9ULL);
L_89fcc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[22] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89fdb4;
L_89fcd4:;
  if ((uint32_t)x[22] == 0) goto L_89fcf8;
  x[22] = (uint32_t)((uint32_t)x[22] + (-1));
  x[0] = x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 0);
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  x[1] = (uint32_t)((uint32_t)x[25]);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[22];
  x[28] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[28]);
  x[2] = x[2] + (1);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
L_89fcf8:;
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  x[26] = x[26] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89fcc4;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 0))), &t, 1); }
  x[22] = (uint32_t)(0x0ULL);
  x[2] = (uint32_t)(0x0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[1] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[1]);
  if ((uint32_t)x[1] == 0) goto L_89fe14;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(0x9ULL);
  x[5] = x[29] + (136);
  x[26] = 0x1ULL;
  x[4] = (uint32_t)((uint32_t)x[1]);
  if (!fz) goto L_89fd94;
L_89fd38:;
  x[24] = (uint32_t)((uint32_t)x[2]);
  x[0] = 0x0ULL;
  x[3] = (uint32_t)((uint32_t)x[24] + (1));
  x[2] = x[5] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2);
  x[3] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[3];
L_89fd4c:;
  x[1] = x[27] + x[3];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[2] + (x[0] << 2))), &t, 4); }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[0] << 0))), 1); x[1] = (uint64_t)t; }
  x[0] = x[0] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89fd4c;
  x[0] = x[26] << (x[25] & 63);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[22] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89fddc;
  x[22] = (uint32_t)((uint32_t)x[22] << 1);
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  if ((uint32_t)x[1] == 0) goto L_89fe14;
L_89fd84:;
  x[2] = (uint32_t)((uint32_t)x[24]);
L_89fd88:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[1]);
  if (fz) goto L_89fd38;
L_89fd94:;
  x[0] = x[26] << (x[25] & 63);
  x[24] = (uint32_t)((uint32_t)x[2]);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[22] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89fddc;
  x[22] = (uint32_t)((uint32_t)x[22] << 1);
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  x[2] = (uint32_t)((uint32_t)x[24]);
  goto L_89fd88;
L_89fdb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[2] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_89fcd4;
L_89fdd0:;
  x[0] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (264))), 8); x[20] = (uint64_t)t; }
  goto L_89fc5c;
L_89fddc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[2] = (uint64_t)t; }
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[29] + (96))), &t, 8); }
  x[22] = (uint32_t)((uint32_t)x[22] << 1);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[29] + (104))), &t, 8); }
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[3] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[29] + (112))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (96))), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[6] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_89fd84;
L_89fe14:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a06d8;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (8))), &t, 8); }
L_89fe24:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a06ac;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (16))), &t, 8); }
L_89fe34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (3))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a0680;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (24))), &t, 8); }
L_89fe44:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a0654;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (32))), &t, 8); }
L_89fe54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (5))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a0628;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (40))), &t, 8); }
L_89fe64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a05fc;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (48))), &t, 8); }
L_89fe74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (7))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a05d0;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (56))), &t, 8); }
L_89fe84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a05a4;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (64))), &t, 8); }
L_89fe94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a0780;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (72))), &t, 8); }
L_89fea4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a0754;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (80))), &t, 8); }
L_89feb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a0728;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (88))), &t, 8); }
L_89fec4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a06fc;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (96))), &t, 8); }
L_89fed4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a07d8;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (104))), &t, 8); }
L_89fee4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a07ac;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (112))), &t, 8); }
L_89fef4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (15))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a0804;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (120))), &t, 8); }
L_89ff04:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_8a0598;
  x[2] = x[29] + (136);
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[1] = x[1] - x[3];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (272))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (128))), &t, 8); }
L_89ff34:;
  x[1] = 0xfffffULL;
  x[0] = x[19] + (288);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (136))), &t, 8); }
  x[2] = 0x400ULL;
  x[1] = (uint32_t)(0x0ULL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[0] = x[29] + (136);
  x[3] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0x0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (104))), &t, 8); }
L_89ff5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8a04e4;
  x[0] = (uint32_t)(0x8ULL);
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[14];
  x[25] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[3]);
  x[0] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[0] << ((uint32_t)x[25] & 31));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 8); x[0] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = x[1] + (17);
  x[16] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  x[11] = x[1] + (18);
  x[13] = x[0] + (x[1] << 2);
  x[0] = (uint32_t)((uint32_t)x[27]);
  x[0] = x[0] + (1313);
  x[9] = x[20] + x[9];
  x[11] = x[20] + x[11];
  x[12] = (uint32_t)(0x1ULL);
  x[26] = x[16] + (1312);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (112))), &t, 8); }
  x[24] = x[16] + (72);
  { uint64_t e = (uint32_t)((uint32_t)x[3]); v[0] = lift_vsplat(e, 4); }
  goto L_8a0404;
L_89ffb8:;
  x[4] = x[8] + (72);
  x[0] = x[9] - x[1];
  x[7] = x[19] + x[8];
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[5] + (1));
  x[8] = (uint32_t)((uint32_t)x[27]);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[4] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[7] + (1312))), &t, 1); }
  if (fz) goto L_8a0590;
  x[6] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[6];
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[6] + (72);
  x[6] = x[19] + x[6];
  x[4] = (uint32_t)((uint32_t)x[5] + (2));
  x[8] = (uint32_t)((uint32_t)x[10] + (-2));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[6] + (1312))), &t, 1); }
  if (!fz) goto L_8a0588;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[4];
  x[5] = (uint32_t)((uint32_t)x[5] + (3));
  x[6] = x[4] + (72);
  x[4] = x[19] + x[4];
  x[8] = (uint32_t)((uint32_t)x[10] + (-3));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[4] + (1312))), &t, 1); }
L_8a0028:;
  x[2] = x[2] + ((uint64_t)(uint32_t)(uint32_t)x[22] << 2);
  x[2] = x[19] + x[2];
  x[6] = x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[4] = (uint64_t)t; }
  x[17] = x[2] + (32);
  x[18] = x[2] + (48);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[6]), &t, 16); }
  x[6] = x[6] + (16);
  x[15] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[22]);
  { uint64_t q = (uint64_t)((uint32_t)x[4] & 0xffULL) * 0x101010101010101ULL; v[1] = ((u128)q << 64) | q; }
  x[4] = x[16] + ((uint64_t)(uint32_t)(uint32_t)x[22] << 0);
  x[4] = x[19] + x[4];
  x[7] = (uint32_t)((uint32_t)x[15] + (-16));
  x[7] = (uint32_t)((uint32_t)x[7] >> 4);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[6]), &t, 16); }
  x[7] = (uint32_t)((uint32_t)x[7] + (1));
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[18]), &t, 16); }
  x[6] = (uint32_t)((uint32_t)x[7] << 4);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[4]), &t, 16); }
  if (fz) goto L_8a01c4;
  x[16] = x[2] + (64);
  x[18] = x[2] + (80);
  x[17] = x[2] + (96);
  x[22] = x[2] + (112);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  x[16] = x[4] + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[18]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  if (fz) goto L_8a01c4;
  x[16] = x[2] + (128);
  x[22] = x[2] + (144);
  x[18] = x[2] + (160);
  x[17] = x[2] + (176);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  x[16] = x[4] + (32);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[18]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  if (fz) goto L_8a01c4;
  x[16] = x[2] + (192);
  x[22] = x[2] + (208);
  x[18] = x[2] + (224);
  x[17] = x[2] + (240);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  x[16] = x[4] + (48);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[18]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  if (fz) goto L_8a01c4;
  x[16] = x[2] + (256);
  x[22] = x[2] + (272);
  x[18] = x[2] + (288);
  x[17] = x[2] + (304);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  x[16] = x[4] + (64);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[18]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  if (fz) goto L_8a01c4;
  x[16] = x[2] + (320);
  x[22] = x[2] + (336);
  x[18] = x[2] + (352);
  x[17] = x[2] + (368);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  x[16] = x[4] + (80);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[18]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  if (fz) goto L_8a01c4;
  x[16] = x[2] + (384);
  x[22] = x[2] + (400);
  x[18] = x[2] + (416);
  x[17] = x[2] + (432);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  x[16] = x[4] + (96);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[18]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  if (!fz) goto L_8a01c4;
  x[17] = x[2] + (448);
  x[16] = x[2] + (464);
  x[7] = x[2] + (480);
  x[2] = x[2] + (496);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  x[4] = x[4] + (112);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[7]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[2]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[4]), &t, 16); }
L_8a01c4:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[6]);
  x[6] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[6]);
  if (fz) goto L_8a03e4;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[5];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[4] + (72);
  x[4] = x[19] + x[4];
  x[2] = (uint32_t)((uint32_t)x[5] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[2] + (72);
  x[2] = x[19] + x[2];
  x[4] = (uint32_t)((uint32_t)x[5] + (2));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[2] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[4];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[4] + (72);
  x[4] = x[19] + x[4];
  x[2] = (uint32_t)((uint32_t)x[5] + (3));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[2] + (72);
  x[2] = x[19] + x[2];
  x[4] = (uint32_t)((uint32_t)x[5] + (4));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[2] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[4];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[4] + (72);
  x[4] = x[19] + x[4];
  x[2] = (uint32_t)((uint32_t)x[5] + (5));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[2] + (72);
  x[2] = x[19] + x[2];
  x[4] = (uint32_t)((uint32_t)x[5] + (6));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[2] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[4];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[4] + (72);
  x[4] = x[19] + x[4];
  x[2] = (uint32_t)((uint32_t)x[5] + (7));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[2] + (72);
  x[2] = x[19] + x[2];
  x[4] = (uint32_t)((uint32_t)x[5] + (8));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[2] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[4];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[4] + (72);
  x[4] = x[19] + x[4];
  x[2] = (uint32_t)((uint32_t)x[5] + (9));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[2] + (72);
  x[2] = x[19] + x[2];
  x[4] = (uint32_t)((uint32_t)x[5] + (10));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[2] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[4];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[4] + (72);
  x[4] = x[19] + x[4];
  x[2] = (uint32_t)((uint32_t)x[5] + (11));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[2] + (72);
  x[2] = x[19] + x[2];
  x[4] = (uint32_t)((uint32_t)x[5] + (12));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[2] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[4];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[4] + (72);
  x[4] = x[19] + x[4];
  x[2] = (uint32_t)((uint32_t)x[5] + (13));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[7] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[2] + (72);
  x[2] = x[19] + x[2];
  x[5] = (uint32_t)((uint32_t)x[5] + (14));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[4] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (1312))), &t, 1); }
  if (fz) goto L_8a03e4;
  x[5] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[5];
  x[2] = x[5] + (72);
  x[5] = x[19] + x[5];
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[2] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[5] + (1312))), &t, 1); }
L_8a03e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[0] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  x[13] = x[13] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (1);
  x[11] = x[11] + (1);
  if ((fn != fv)) goto L_8a04e4;
L_8a0404:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[5] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] << ((uint32_t)x[25] & 31));
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[5];
  x[16] = x[8] + (1312);
  x[0] = x[8] + x[26];
  x[2] = x[19] + x[16];
  x[0] = x[19] + x[0];
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[8] << 2;
  x[22] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[22] | (uint32_t)x[0]);
  x[0] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[22]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8a0494;
  x[2] = x[2] + (288);
  x[4] = x[24] + x[8];
  x[0] = x[19] + x[2];
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[19] + (x[4] << 2);
  x[6] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((fc) ? 1ULL : 0ULL);
  x[4] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[4]);
  if ((uint32_t)x[4] == 0) goto L_8a0494;
  x[0] = (x[0] >> 2) & 0x3ULL;
  x[22] = -x[0];
  x[22] = (uint32_t)((uint32_t)x[22] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[22]));
  if ((uint32_t)x[22] != 0) goto L_89ffb8;
  x[8] = (uint32_t)((uint32_t)x[10]);
  x[0] = x[9] - x[1];
  goto L_8a0028;
L_8a0494:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[0] = (uint64_t)t; }
  x[5] = x[8] + (72);
  x[4] = x[19] + x[16];
  x[2] = x[8] + x[0];
  x[5] = x[19] + (x[5] << 2);
  x[2] = x[19] + x[2];
  x[0] = x[9] - x[1];
L_8a04b0:;
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(x[5]), &t, 4); }
  x[5] = x[5] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)(x[4]), &t, 1); }
  x[4] = x[4] + (1);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a04b0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[0] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  x[13] = x[13] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (1);
  x[11] = x[11] + (1);
  if ((fn == fv)) goto L_8a0404;
L_8a04e4:;
  x[3] = (uint32_t)((uint32_t)x[3] + (1));
  x[23] = x[23] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89ff5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (124))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8a0550;
  if ((uint32_t)x[28] == 0) goto L_8a0550;
  x[0] = (uint32_t)((uint32_t)x[28] + (-1));
  x[19] = x[20] + (17);
  x[0] = x[0] + (18);
  x[22] = (uint32_t)((uint32_t)x[3]);
  x[20] = x[20] + x[0];
  goto L_8a0524;
L_8a0518:;
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8a0550;
L_8a0524:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_8a0518;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  x[0] = x[21];
  x[19] = x[19] + (1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a0524;
L_8a0550:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (1432))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac13f8UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a0830;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (96);
  sp = sp + (1344);
  return lift_x01{x[0], x[1]};
L_8a0588:;
  x[5] = (uint32_t)((uint32_t)x[4]);
  goto L_8a0028;
L_8a0590:;
  x[5] = (uint32_t)((uint32_t)x[6]);
  goto L_8a0028;
L_8a0598:;
  x[0] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (128))), &t, 8); }
  goto L_89ff34;
L_8a05a4:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (208))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (64))), &t, 8); }
  goto L_89fe94;
L_8a05d0:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (200))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (7))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (56))), &t, 8); }
  goto L_89fe84;
L_8a05fc:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (192))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (48))), &t, 8); }
  goto L_89fe74;
L_8a0628:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (184))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (5))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (40))), &t, 8); }
  goto L_89fe64;
L_8a0654:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (176))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (32))), &t, 8); }
  goto L_89fe54;
L_8a0680:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (168))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (3))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (24))), &t, 8); }
  goto L_89fe44;
L_8a06ac:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (160))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_89fe34;
L_8a06d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 4); x[0] = (uint64_t)t; }
  x[1] = x[29] + (136);
  x[0] = -x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (152))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (8))), &t, 8); }
  goto L_89fe24;
L_8a06fc:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (240))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (96))), &t, 8); }
  goto L_89fed4;
L_8a0728:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (232))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (88))), &t, 8); }
  goto L_89fec4;
L_8a0754:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (224))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (80))), &t, 8); }
  goto L_89feb4;
L_8a0780:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (216))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (72))), &t, 8); }
  goto L_89fea4;
L_8a07ac:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (256))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (112))), &t, 8); }
  goto L_89fef4;
L_8a07d8:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (248))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (104))), &t, 8); }
  goto L_89fee4;
L_8a0804:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (264))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (15))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (120))), &t, 8); }
  goto L_89ff04;
L_8a0830:;
  abort();
  sp = sp + (-1344);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[22] = x[2];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac13f8UL)), 8); x[2] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[2] = (uint64_t)t; }
  x[26] = x[0];
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[29] + (1432))), &t, 8); }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xac1000UL);
  if ((!fc || fz)) goto L_8a0898;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)(0x34ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[29] + (120))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[1] = (uint64_t)t; }
L_8a0898:;
  x[0] = x[26] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (264))), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_8a08c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[2] = (uint64_t)t; }
  x[0] = x[26];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (44))), &t, 4); }
  x[1] = (uint32_t)(0x34ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_8a08c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_8a08ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 8); x[3] = (uint64_t)t; }
  x[0] = x[26];
  x[1] = (uint32_t)(0x1ULL);
  x[2] = 0x620ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[22]), &t, 8); }
L_8a08ec:;
  x[23] = x[21] + (1);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (280))), &t, 8); }
  x[27] = x[23];
  x[22] = (uint32_t)(0x0ULL);
  x[28] = (uint32_t)(0x1ULL);
  x[25] = x[29] + (1168);
L_8a0904:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[24] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a09f4;
L_8a0914:;
  if ((uint32_t)x[24] == 0) goto L_8a0938;
  x[24] = (uint32_t)((uint32_t)x[24] + (-1));
  x[0] = x[25] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[22] << 0);
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  x[1] = (uint32_t)((uint32_t)x[28]);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[24];
  x[22] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[24]);
  x[2] = x[2] + (1);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
L_8a0938:;
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  x[27] = x[27] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a0904;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[22] << 0))), &t, 1); }
  x[2] = (uint32_t)(0x0ULL);
  x[22] = (uint32_t)(0x0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[1] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[1]);
  if ((uint32_t)x[1] == 0) goto L_8a0a4c;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(0x9ULL);
  x[5] = x[29] + (136);
  x[28] = 0x1ULL;
  x[4] = (uint32_t)((uint32_t)x[1]);
  if (!fz) goto L_8a09d4;
L_8a0978:;
  x[24] = (uint32_t)((uint32_t)x[2]);
  x[0] = 0x0ULL;
  x[3] = (uint32_t)((uint32_t)x[24] + (1));
  x[2] = x[5] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2);
  x[3] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[3];
L_8a098c:;
  x[1] = x[25] + x[3];
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[2] + (x[0] << 2))), &t, 4); }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[0] << 0))), 1); x[1] = (uint64_t)t; }
  x[0] = x[0] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8a098c;
  x[0] = x[28] << (x[27] & 63);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[22] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a0a14;
  x[22] = (uint32_t)((uint32_t)x[22] << 1);
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  if ((uint32_t)x[1] == 0) goto L_8a0a4c;
L_8a09c4:;
  x[2] = (uint32_t)((uint32_t)x[24]);
L_8a09c8:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[1]);
  if (fz) goto L_8a0978;
L_8a09d4:;
  x[0] = x[28] << (x[27] & 63);
  x[24] = (uint32_t)((uint32_t)x[2]);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[22] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a0a14;
  x[22] = (uint32_t)((uint32_t)x[22] << 1);
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  x[2] = (uint32_t)((uint32_t)x[24]);
  goto L_8a09c8;
L_8a09f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x9ULL);
  x[0] = x[26];
  x[2] = x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_8a0914;
L_8a0a14:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[2] = (uint64_t)t; }
  x[0] = x[26];
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[29] + (104))), &t, 8); }
  x[22] = (uint32_t)((uint32_t)x[22] << 1);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[29] + (112))), &t, 8); }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[3] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[29] + (120))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[6] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a09c4;
L_8a0a4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a12a8;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (8))), &t, 8); }
L_8a0a5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a127c;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (16))), &t, 8); }
L_8a0a6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a1250;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (24))), &t, 8); }
L_8a0a7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a1224;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (32))), &t, 8); }
L_8a0a8c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (5))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a11f8;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (40))), &t, 8); }
L_8a0a9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a11cc;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (48))), &t, 8); }
L_8a0aac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (7))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a11a0;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (56))), &t, 8); }
L_8a0abc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a1174;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (64))), &t, 8); }
L_8a0acc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (9))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a1350;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (72))), &t, 8); }
L_8a0adc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a1324;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (80))), &t, 8); }
L_8a0aec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a12f8;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (88))), &t, 8); }
L_8a0afc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a12cc;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (96))), &t, 8); }
L_8a0b0c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (13))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a13a8;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (104))), &t, 8); }
L_8a0b1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a137c;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (112))), &t, 8); }
L_8a0b2c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (15))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a13d4;
  x[1] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (120))), &t, 8); }
L_8a0b3c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_8a1168;
  x[2] = x[29] + (136);
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[1] = x[1] - x[3];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (272))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (128))), &t, 8); }
L_8a0b6c:;
  x[1] = 0xfffffULL;
  x[0] = x[19] + (288);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (136))), &t, 8); }
  x[2] = 0x400ULL;
  x[1] = (uint32_t)(0x0ULL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[0] = x[29] + (136);
  x[3] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0x0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (120))), &t, 8); }
L_8a0b94:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8a1114;
  x[0] = (uint32_t)(0x8ULL);
  x[5] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[14];
  x[13] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[3]);
  x[0] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[0] << ((uint32_t)x[13] & 31));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[8] + (-1));
  x[7] = x[5] + (17);
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[9] = x[5] + (18);
  x[16] = x[4];
  x[11] = x[0] + (x[5] << 2);
  x[7] = x[21] + x[7];
  x[9] = x[21] + x[9];
  x[10] = (uint32_t)(0x1ULL);
  x[15] = x[1] + (1312);
  x[17] = x[4] + (1313);
  x[12] = x[1] + (72);
  { uint64_t e = (uint32_t)((uint32_t)x[3]); v[0] = lift_vsplat(e, 4); }
  goto L_8a1038;
L_8a0bec:;
  x[25] = x[6] + (72);
  x[4] = x[7] - x[5];
  x[6] = x[19] + x[6];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[18] + (1));
  x[22] = (uint32_t)((uint32_t)x[16]);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[25] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[25] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[6] + (1312))), &t, 1); }
  if (fz) goto L_8a1160;
  x[24] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[24];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[24] + (72);
  x[24] = x[19] + x[24];
  x[6] = (uint32_t)((uint32_t)x[18] + (2));
  x[22] = (uint32_t)((uint32_t)x[8] + (-2));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[25] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[25] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[24] + (1312))), &t, 1); }
  if (!fz) goto L_8a1158;
  x[6] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[6];
  x[18] = (uint32_t)((uint32_t)x[18] + (3));
  x[24] = x[6] + (72);
  x[6] = x[19] + x[6];
  x[22] = (uint32_t)((uint32_t)x[8] + (-3));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[24] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[24] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[6] + (1312))), &t, 1); }
L_8a0c5c:;
  x[1] = x[1] + ((uint64_t)(uint32_t)(uint32_t)x[2] << 2);
  x[1] = x[19] + x[1];
  x[26] = x[1];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  x[28] = x[1] + (32);
  x[25] = x[1] + (48);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  x[26] = x[26] + (16);
  x[24] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[2]);
  { uint64_t q = (uint64_t)((uint32_t)x[6] & 0xffULL) * 0x101010101010101ULL; v[1] = ((u128)q << 64) | q; }
  x[0] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[2] << 0);
  x[0] = x[19] + x[0];
  x[6] = (uint32_t)((uint32_t)x[24] + (-16));
  x[6] = (uint32_t)((uint32_t)x[6] >> 4);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  x[6] = (uint32_t)((uint32_t)x[6] + (1));
  { u128 t = (u128)(v[0]); memcpy((void *)(x[28]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  x[2] = (uint32_t)((uint32_t)x[6] << 4);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[0]), &t, 16); }
  if (fz) goto L_8a0df8;
  x[25] = x[1] + (64);
  x[28] = x[1] + (80);
  x[27] = x[1] + (96);
  x[26] = x[1] + (112);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  x[25] = x[0] + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[28]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[27]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[25]), &t, 16); }
  if (fz) goto L_8a0df8;
  x[25] = x[1] + (128);
  x[28] = x[1] + (144);
  x[27] = x[1] + (160);
  x[26] = x[1] + (176);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  x[25] = x[0] + (32);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[28]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[27]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[25]), &t, 16); }
  if (fz) goto L_8a0df8;
  x[25] = x[1] + (192);
  x[28] = x[1] + (208);
  x[27] = x[1] + (224);
  x[26] = x[1] + (240);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  x[25] = x[0] + (48);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[28]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[27]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[25]), &t, 16); }
  if (fz) goto L_8a0df8;
  x[25] = x[1] + (256);
  x[28] = x[1] + (272);
  x[27] = x[1] + (288);
  x[26] = x[1] + (304);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  x[25] = x[0] + (64);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[28]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[27]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[25]), &t, 16); }
  if (fz) goto L_8a0df8;
  x[25] = x[1] + (320);
  x[28] = x[1] + (336);
  x[27] = x[1] + (352);
  x[26] = x[1] + (368);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  x[25] = x[0] + (80);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[28]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[27]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[25]), &t, 16); }
  if (fz) goto L_8a0df8;
  x[25] = x[1] + (384);
  x[28] = x[1] + (400);
  x[27] = x[1] + (416);
  x[26] = x[1] + (432);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  x[25] = x[0] + (96);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[28]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[27]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[25]), &t, 16); }
  if (!fz) goto L_8a0df8;
  x[26] = x[1] + (448);
  x[25] = x[1] + (464);
  x[6] = x[1] + (480);
  x[1] = x[1] + (496);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  x[0] = x[0] + (112);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[6]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[1]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[0]), &t, 16); }
L_8a0df8:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[18] = (uint32_t)((uint32_t)x[18] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[2]);
  if (fz) goto L_8a1018;
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[18];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[1] + (72);
  x[1] = x[19] + x[1];
  x[0] = (uint32_t)((uint32_t)x[18] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[0] + (72);
  x[0] = x[19] + x[0];
  x[1] = (uint32_t)((uint32_t)x[18] + (2));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[1] + (72);
  x[1] = x[19] + x[1];
  x[0] = (uint32_t)((uint32_t)x[18] + (3));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[0] + (72);
  x[0] = x[19] + x[0];
  x[1] = (uint32_t)((uint32_t)x[18] + (4));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[1] + (72);
  x[1] = x[19] + x[1];
  x[0] = (uint32_t)((uint32_t)x[18] + (5));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[0] + (72);
  x[0] = x[19] + x[0];
  x[1] = (uint32_t)((uint32_t)x[18] + (6));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[1] + (72);
  x[1] = x[19] + x[1];
  x[0] = (uint32_t)((uint32_t)x[18] + (7));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[0] + (72);
  x[0] = x[19] + x[0];
  x[1] = (uint32_t)((uint32_t)x[18] + (8));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[1] + (72);
  x[1] = x[19] + x[1];
  x[0] = (uint32_t)((uint32_t)x[18] + (9));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[0] + (72);
  x[0] = x[19] + x[0];
  x[1] = (uint32_t)((uint32_t)x[18] + (10));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[1] + (72);
  x[1] = x[19] + x[1];
  x[0] = (uint32_t)((uint32_t)x[18] + (11));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[0] + (72);
  x[0] = x[19] + x[0];
  x[1] = (uint32_t)((uint32_t)x[18] + (12));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[1] + (72);
  x[1] = x[19] + x[1];
  x[0] = (uint32_t)((uint32_t)x[18] + (13));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[6] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[0] + (72);
  x[0] = x[19] + x[0];
  x[18] = (uint32_t)((uint32_t)x[18] + (14));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[1] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (1312))), &t, 1); }
  if (fz) goto L_8a1018;
  x[18] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[18];
  x[0] = x[18] + (72);
  x[18] = x[19] + x[18];
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (x[0] << 2))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[18] + (1312))), &t, 1); }
L_8a1018:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  x[11] = x[11] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[7] + (1);
  x[9] = x[9] + (1);
  if ((!fz && fn == fv)) goto L_8a1114;
L_8a1038:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[18] = (uint64_t)t; }
  x[18] = (uint32_t)((uint32_t)x[18] << ((uint32_t)x[13] & 31));
  x[6] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[18];
  x[0] = x[6] + (1312);
  x[4] = x[6] + x[15];
  x[1] = x[19] + x[0];
  x[4] = x[19] + x[4];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[6] << 2;
  x[2] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] | (uint32_t)x[22]);
  x[4] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8a10c8;
  x[1] = x[1] + (288);
  x[4] = x[12] + x[6];
  x[2] = x[19] + x[1];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[19] + (x[4] << 2);
  x[22] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((fc) ? 1ULL : 0ULL);
  x[4] = (uint32_t)((uint32_t)x[22] | (uint32_t)x[4]);
  if ((uint32_t)x[4] == 0) goto L_8a10c8;
  x[2] = (x[2] >> 2) & 0x3ULL;
  x[2] = -x[2];
  x[2] = (uint32_t)((uint32_t)x[2] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[2]));
  if ((uint32_t)x[2] != 0) goto L_8a0bec;
  x[22] = (uint32_t)((uint32_t)x[8]);
  x[4] = x[7] - x[5];
  goto L_8a0c5c;
L_8a10c8:;
  x[1] = x[6] + (72);
  x[6] = x[6] + x[17];
  x[0] = x[19] + x[0];
  x[6] = x[19] + x[6];
  x[1] = x[19] + (x[1] << 2);
  x[4] = x[7] - x[5];
L_8a10e0:;
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(x[1]), &t, 4); }
  x[1] = x[1] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[5] << 0))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[0]), &t, 1); }
  x[0] = x[0] + (1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a10e0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  x[11] = x[11] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[7] + (1);
  x[9] = x[9] + (1);
  if ((fz || fn != fv)) goto L_8a1038;
L_8a1114:;
  x[3] = (uint32_t)((uint32_t)x[3] + (1));
  x[23] = x[23] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a0b94;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (1016))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (1432))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a1400;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (96);
  sp = sp + (1344);
  return lift_x01{x[0], x[1]};
L_8a1158:;
  x[18] = (uint32_t)((uint32_t)x[6]);
  goto L_8a0c5c;
L_8a1160:;
  x[18] = (uint32_t)((uint32_t)x[24]);
  goto L_8a0c5c;
L_8a1168:;
  x[0] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (128))), &t, 8); }
  goto L_8a0b6c;
L_8a1174:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (208))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (64))), &t, 8); }
  goto L_8a0acc;
L_8a11a0:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (200))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (7))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (56))), &t, 8); }
  goto L_8a0abc;
L_8a11cc:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (192))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (48))), &t, 8); }
  goto L_8a0aac;
L_8a11f8:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (184))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (5))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (40))), &t, 8); }
  goto L_8a0a9c;
L_8a1224:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (176))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (32))), &t, 8); }
  goto L_8a0a8c;
L_8a1250:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (168))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (24))), &t, 8); }
  goto L_8a0a7c;
L_8a127c:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (160))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_8a0a6c;
L_8a12a8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 4); x[0] = (uint64_t)t; }
  x[1] = x[29] + (136);
  x[0] = -x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (152))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (8))), &t, 8); }
  goto L_8a0a5c;
L_8a12cc:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (240))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (96))), &t, 8); }
  goto L_8a0b0c;
L_8a12f8:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (232))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (88))), &t, 8); }
  goto L_8a0afc;
L_8a1324:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (224))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (80))), &t, 8); }
  goto L_8a0aec;
L_8a1350:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (216))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (9))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (72))), &t, 8); }
  goto L_8a0adc;
L_8a137c:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (256))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (112))), &t, 8); }
  goto L_8a0b2c;
L_8a13a8:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (248))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (13))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (104))), &t, 8); }
  goto L_8a0b1c;
L_8a13d4:;
  x[1] = x[29] + (136);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = x[2] - x[3];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[19] + (264))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (15))), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (120))), &t, 8); }
  goto L_8a0b3c;
L_8a1400:;
  abort();
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
  sp = sp + (-80);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[19] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (316))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (624))), 8); x[26] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8a1560;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8a1748;
  if ((uint32_t)x[0] == 0) goto L_8a1768;
L_8a143c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (44))), &t, 4); }
  x[1] = (uint32_t)(0x11ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (52))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (552))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (56))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[1] = (uint64_t)t; }
L_8a1484:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a1544;
  x[25] = x[19] + (456);
  x[24] = (uint32_t)(0x0ULL);
  x[23] = (uint32_t)(0x76ULL);
L_8a149c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)(0x0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[22] = (uint64_t)t; }
  x[0] = (uint64_t)(((int64_t)((uint64_t)x[22] << 32)) >> 32) << 8;
  x[21] = x[2] + x[0];
  if ((uint32_t)x[1] == 0) goto L_8a14c4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (x[0] << 0))), 4); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[1]);
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_8a1a4c;
L_8a14c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_8a1a38;
  x[21] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[20] << 2);
L_8a14d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8a1514;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[2] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[2] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_8a1514:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (552))), 4); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[21]), &t, 4); }
  x[21] = x[21] + (4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_8a14d4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[1] = (uint64_t)t; }
L_8a1530:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  x[25] = x[25] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a149c;
L_8a1544:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[2] = (uint64_t)t; }
  if ((uint32_t)x[2] != 0) goto L_8a1914;
  if ((uint32_t)x[1] != 0) goto L_8a1a08;
  { uint64_t t = (uint64_t)(0x8a1fd8ULL); memcpy((void *)((x[26] + (8))), &t, 8); }
  x[1] = 0x8a1fd8ULL;
  goto L_8a19dc;
L_8a1560:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a1598;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a1598;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (552))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a1598;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a1b3c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a15b4;
L_8a158c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (568))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8a15b8;
L_8a1598:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x7dULL);
  x[0] = x[19];
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_8a15b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (568))), 4); x[0] = (uint64_t)t; }
L_8a15b8:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8a1a40;
  x[0] = 0x8a279cULL;
L_8a15c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[26] + (8))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a1624;
  x[21] = x[19] + (456);
  x[23] = x[26] + (44);
  x[20] = (uint32_t)(0x0ULL);
L_8a15e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[22] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)(0x1ULL);
  { int32_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 4); x[3] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 4); x[2] = (uint64_t)t; }
  x[3] = x[3] + (14);
  x[3] = x[26] + (x[3] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89fbe4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89fbe4
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (568))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a18f4;
L_8a160c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[23]), &t, 4); }
  x[23] = x[23] + (4);
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  x[21] = x[21] + (8);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a15e4;
L_8a1624:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (496))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a171c;
  x[5] = (uint32_t)((uint32_t)x[0] + (-1));
  x[5] = x[5] + (23);
  x[3] = x[19] + (500);
  x[0] = x[26] + (176);
  x[4] = x[26] + (336);
  x[5] = x[26] + (x[5] << 3);
  x[13] = (uint32_t)(0x7ULL);
  x[12] = (uint32_t)(0x6ULL);
  x[11] = (uint32_t)(0x5ULL);
  x[10] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)(0x2ULL);
  x[14] = (uint32_t)(0x1ULL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0x96af50UL);
  x[7] = (uint64_t)&LIFT_DATA_AT(0x96af10UL);
  goto L_8a16d0;
L_8a1678:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (568))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (40))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (36))), 4); x[1] = (uint64_t)t; }
  if ((!fc || fz)) goto L_8a178c;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[6] + (656);
  x[2] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[13]));
  x[2] = (uint64_t)(((int64_t)((uint64_t)x[2] << 32)) >> 32) << 3;
  x[2] = x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[2] << 2))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[4]), &t, 4); }
L_8a16bc:;
  x[0] = x[0] + (8);
  x[3] = x[3] + (4);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[4] + (4);
  if (fz) goto L_8a171c;
L_8a16d0:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[3]), 4); x[1] = (uint64_t)(int64_t)t; }
  x[1] = x[19] + (x[1] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (456))), 8); x[1] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[1] + (20))), 4); x[15] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 4); x[2] = (uint64_t)(int64_t)t; }
  x[15] = x[15] + (14);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (52))), 4); x[16] = (uint64_t)t; }
  x[2] = x[2] + (18);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[15] << 3))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[2] << 3))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[0] + (80))), &t, 8); }
  if ((uint32_t)x[16] != 0) goto L_8a1678;
  x[0] = x[0] + (8);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[4]), &t, 4); }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = x[3] + (4);
  x[4] = x[4] + (4);
  if (!fz) goto L_8a16d0;
L_8a171c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (372))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[26] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[26] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (60))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_8a1748:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a143c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (568))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a143c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a143c;
L_8a1768:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (552))), 4); x[2] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8a1780;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a143c;
L_8a1780:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a1484;
  goto L_8a143c;
L_8a178c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(uint32_t)(uint32_t)x[15] << 0))), 1); x[15] = (uint64_t)t; }
  x[16] = 0x8a179cULL;
  x[15] = x[16] + ((uint64_t)(int64_t)(int8_t)(uint32_t)x[15] << 2);
  switch (x[15]) { case 0x8a179cULL: goto L_8a179c; case 0x8a17a0ULL: goto L_8a17a0; case 0x8a17a4ULL: goto L_8a17a4; case 0x8a17a8ULL: goto L_8a17a8; case 0x8a17acULL: goto L_8a17ac; case 0x8a17b0ULL: goto L_8a17b0; case 0x8a17b4ULL: goto L_8a17b4; case 0x8a17b8ULL: goto L_8a17b8; case 0x8a17bcULL: goto L_8a17bc; case 0x8a17c0ULL: goto L_8a17c0; case 0x8a17c4ULL: goto L_8a17c4; case 0x8a17c8ULL: goto L_8a17c8; case 0x8a17ccULL: goto L_8a17cc; case 0x8a17d0ULL: goto L_8a17d0; case 0x8a17d4ULL: goto L_8a17d4; case 0x8a17d8ULL: goto L_8a17d8; case 0x8a1814ULL: goto L_8a1814; case 0x8a1818ULL: goto L_8a1818; case 0x8a184cULL: goto L_8a184c; case 0x8a1880ULL: goto L_8a1880; case 0x8a1898ULL: goto L_8a1898; case 0x8a18b8ULL: goto L_8a18b8; case 0x8a18ecULL: goto L_8a18ec; case 0x8a1998ULL: goto L_8a1998; case 0x8a1a8cULL: goto L_8a1a8c; case 0x8a1b98ULL: goto L_8a1b98; default: abort(); }  // jump table
L_8a179c:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
L_8a17a0:;
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
L_8a17a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_8a17a8:;
  x[15] = x[6] + (448);
L_8a17ac:;
  x[2] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[12]));
L_8a17b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_8a17b4:;
  x[1] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[12]));
L_8a17b8:;
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
L_8a17bc:;
  x[16] = x[2] << 3;
L_8a17c0:;
  x[2] = x[16] - x[2];
L_8a17c4:;
  x[2] = x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0);
L_8a17c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[2] << 2))), 4); x[1] = (uint64_t)t; }
L_8a17cc:;
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
L_8a17d0:;
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[4]), &t, 4); }
L_8a17d4:;
  goto L_8a16bc;
L_8a17d8:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[6] + (304);
  x[2] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[11]));
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[16] = x[2] << 3;
  x[2] = x[16] - (x[2] << 1);
  x[2] = x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[2] << 2))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[4]), &t, 4); }
  goto L_8a16bc;
L_8a1814:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
L_8a1818:;
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[6] + (192);
  x[2] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[10]));
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[2] = x[2] + (x[2] << 2);
  x[2] = x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[2] << 2))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[4]), &t, 4); }
  goto L_8a16bc;
L_8a184c:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[6] + (128);
  x[2] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[9]));
  x[2] = (uint64_t)(((int64_t)((uint64_t)x[2] << 32)) >> 32) << 2;
  x[2] = x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[2] << 2))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[4]), &t, 4); }
  goto L_8a16bc;
L_8a1880:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[6] + (80);
  x[2] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_8a1898:;
  x[1] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[8]));
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[2] = x[2] + (x[2] << 1);
  x[2] = x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[2] << 2))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[4]), &t, 4); }
  goto L_8a16bc;
L_8a18b8:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)(0ULL + 1));
  x[2] = (uint64_t)(((int64_t)((uint64_t)x[2] << 32)) >> 32) << 1;
  x[2] = x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0);
  x[2] = x[6] + (x[2] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (64))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[4]), &t, 4); }
  goto L_8a16bc;
L_8a18ec:;
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[4]), &t, 4); }
  goto L_8a16bc;
L_8a18f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (24))), 4); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[2]);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[2] = x[2] + (18);
  x[2] = x[26] + (x[2] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8a0834UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8a0834
  goto L_8a160c;
L_8a1914:;
  if ((uint32_t)x[1] == 0) goto L_8a19d0;
  { uint64_t t = (uint64_t)(0x89f72cULL); memcpy((void *)((x[26] + (8))), &t, 8); }
  x[1] = 0x89f72cULL;
L_8a1924:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a19c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 4); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[2]);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[20] = x[2] + (8);
  x[20] = x[26] + (x[20] << 3);
  x[2] = x[20] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8a0834UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8a0834
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[26] + (104))), &t, 8); }
L_8a1958:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (44))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a19c8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (464))), 8); x[1] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a1a7c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8a1b20;
L_8a197c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a19c8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (472))), 8); x[1] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a1ad8;
L_8a1998:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8a1b04;
L_8a19a0:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (52))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a19c8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (480))), 8); x[1] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a1aa8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (548))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8a1a18;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (56))), &t, 4); }
L_8a19c8:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (40))), &t, 4); }
  goto L_8a171c;
L_8a19d0:;
  { uint64_t t = (uint64_t)(0x8a1e48ULL); memcpy((void *)((x[26] + (8))), &t, 8); }
  x[1] = 0x8a1e48ULL;
L_8a19dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a19c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 8); x[0] = (uint64_t)t; }
  if ((uint32_t)x[2] != 0) goto L_8a1958;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (20))), 4); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[3] = x[26] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  x[0] = x[19];
  x[3] = x[3] + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89fbe4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89fbe4
  goto L_8a1958;
L_8a1a08:;
  { uint64_t t = (uint64_t)(0x8a1b44ULL); memcpy((void *)((x[26] + (8))), &t, 8); }
  x[1] = 0x8a1b44ULL;
  goto L_8a1924;
L_8a1a18:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (20))), 4); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[3] = x[26] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  x[1] = (uint32_t)(0x1ULL);
  x[3] = x[3] + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89fbe4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89fbe4
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (56))), &t, 4); }
  goto L_8a19c8;
L_8a1a38:;
  x[1] = (uint32_t)((uint32_t)x[20]);
  goto L_8a1530;
L_8a1a40:;
  x[0] = 0x8a2288ULL;
  goto L_8a15c8;
L_8a1a4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[2] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[2] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (540))), 4); x[20] = (uint64_t)t; }
  goto L_8a14c4;
L_8a1a7c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 4); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[2]);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
L_8a1a8c:;
  x[20] = x[2] + (8);
  x[20] = x[26] + (x[20] << 3);
  x[2] = x[20] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8a0834UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8a0834
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[26] + (104))), &t, 8); }
  goto L_8a197c;
L_8a1aa8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 4); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[2]);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[20] = x[2] + (8);
  x[20] = x[26] + (x[20] << 3);
  x[2] = x[20] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8a0834UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8a0834
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[26] + (104))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (56))), &t, 4); }
  goto L_8a19c8;
L_8a1ad8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 4); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[2]);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[20] = x[2] + (8);
  x[20] = x[26] + (x[20] << 3);
  x[2] = x[20] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8a0834UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8a0834
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[26] + (104))), &t, 8); }
  goto L_8a19a0;
L_8a1b04:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (20))), 4); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[3] = x[26] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  x[1] = (uint32_t)(0x1ULL);
  x[3] = x[3] + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89fbe4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89fbe4
  goto L_8a19a0;
L_8a1b20:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (20))), 4); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[3] = x[26] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  x[1] = (uint32_t)(0x1ULL);
  x[3] = x[3] + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89fbe4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89fbe4
  goto L_8a197c;
L_8a1b3c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (544))), 4); x[0] = (uint64_t)t; }
  goto L_8a158c;
L_8a1b98:;
  if ((uint32_t)x[0] == 0) goto L_8a1bd8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (104))), &t, 4); }
L_8a1ba4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (64))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_8a1bd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (540))), 4); x[28] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[29] + (152))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[29] + (120))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((x[29] + (128))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 8); x[19] = (uint64_t)t; }
  if ((fn != fv)) goto L_8a1df0;
  x[26] = (uint64_t)&LIFT_DATA_AT(0x96a000UL);
  goto L_8a1c60;
L_8a1c14:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[4]);
  if ((fn != fv)) goto L_8a1cf8;
L_8a1c20:;
  x[4] = x[26] + (3920);
  x[7] = (uint32_t)((uint32_t)x[5] + (-1));
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[24] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 2))), 4); x[6] = (uint64_t)(int64_t)t; }
  x[0] = (uint64_t)((int64_t)x[1] >> (x[2] & 63));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 2))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[7] << 2))), 4); x[4] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[3] & (uint32_t)x[0]);
  x[3] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[0]));
  x[0] = (uint32_t)((uint32_t)x[0] << ((uint32_t)x[23] & 31));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[25] + (x[6] << 1))), &t, 2); }
L_8a1c54:;
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_8a1e04;
L_8a1c60:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a1ccc;
L_8a1c68:;
  x[0] = (uint32_t)((uint32_t)x[2] + (-8));
  x[0] = (uint64_t)((int64_t)x[1] >> (x[0] & 63));
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[3] = x[0] + (72);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (x[3] << 2))), 4); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_8a1ca8;
  x[0] = x[19] + x[0];
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[3]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1312))), 1); x[0] = (uint64_t)t; }
L_8a1c8c:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[5] = (uint64_t)r; }
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 4));
  if (!fz) goto L_8a1c14;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a1dac;
  x[28] = (uint32_t)((uint32_t)x[28] + (15));
  goto L_8a1c54;
L_8a1ca8:;
  x[4] = (uint32_t)(0x9ULL);
  x[27] = x[29] + (120);
L_8a1cb0:;
  x[0] = x[27];
  x[3] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f594UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f594
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_8a1d8c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_8a1c8c;
L_8a1ccc:;
  x[27] = x[29] + (120);
  x[3] = (uint32_t)(0x0ULL);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a1d8c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a1c68;
  x[4] = (uint32_t)(0x1ULL);
  goto L_8a1cb0;
L_8a1cf8:;
  x[0] = x[29] + (120);
  x[3] = (uint32_t)((uint32_t)x[5]);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[29] + (96))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a1d8c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (96))), 8); x[5] = (uint64_t)t; }
  goto L_8a1c20;
L_8a1d8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  x[0] = (uint32_t)(0x0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_8a1dac:;
  if ((uint32_t)x[4] == 0) goto L_8a1e04;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(0x1ULL);
  x[19] = (uint32_t)((uint32_t)x[19] << ((uint32_t)x[4] & 31));
  if ((!fz && fn == fv)) goto L_8a1e24;
L_8a1dc0:;
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[4]);
  x[5] = (uint64_t)((int64_t)x[1] >> (x[2] & 63));
  x[19] = (uint32_t)((uint32_t)x[19] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x96af50UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[4] << 2))), 4); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[26] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] & (uint32_t)x[5]);
  x[4] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[27]);
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[29] + (104))), &t, 4); }
  x[6] = (uint64_t)&LIFT_DATA_AT(0x96af50UL);
L_8a1df0:;
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[20] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (32))), &t, 4); }
  goto L_8a1ba4;
L_8a1e04:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[20] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (32))), &t, 4); }
  goto L_8a1ba4;
L_8a1e24:;
  x[0] = x[29] + (120);
  x[3] = (uint32_t)((uint32_t)x[4]);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[29] + (104))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a1d8c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 8); x[4] = (uint64_t)t; }
  goto L_8a1dc0;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void FUN_0099fbe4(long *param_1,int param_2,uint param_3,long *param_4) LIFT_C_LABEL("FUN_0099fbe4");
void FUN_0099fbe4(long *param_1,int param_2,uint param_3,long *param_4)
{
  asm_89fbe4((uint64_t)(uintptr_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)(uintptr_t)param_4, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_89fbe4(0x89fbe4UL, (void *)&asm_89fbe4);
