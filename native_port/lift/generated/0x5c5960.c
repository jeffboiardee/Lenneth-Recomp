#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7MiniMap11MiniMapInitEv @ 0x4c5960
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

static lift_x01 asm_4c5960(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5700UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xaaabULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[11] = (uint32_t)(0x14ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f50UL)), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0ULL | 0x4ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[21] = (uint32_t)((uint32_t)x[9] + (23));
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[21] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[14] = x[13] >> 63;
  x[13] = (uint64_t)((int64_t)x[13] >> 34);
  x[20] = (uint32_t)((uint32_t)x[9] + (23));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 4); }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[20] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  x[27] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[22] = (uint32_t)((uint32_t)x[13] + (1));
  x[23] = (uint32_t)((uint32_t)x[27] + (1));
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((sp + (8))), &t, 8); }
  x[13] = (uint64_t)(((int64_t)((uint64_t)x[22] << 32)) >> 32) << 3;
  x[28] = (uint32_t)((uint32_t)x[27] + (2));
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[23];
  x[25] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[22]);
  x[10] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[23]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[28] * (uint32_t)x[11]);
  x[9] = x[13] * x[9];
  x[26] = (uint64_t)(((int64_t)((uint64_t)x[25] << 32)) >> 32) << 2;
  x[24] = (uint32_t)((uint32_t)x[25] + (2));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[9] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 0);
  x[8] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[23] << 1));
  x[10] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[10]);
  x[9] = x[9] + x[26];
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[9] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 3);
  x[1] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 2);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(sp), &t, 8); }
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0a90UL)), 8); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[26] + (28));
  x[13] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[24] << 3));
  x[10] = (uint32_t)(0x4ULL);
  x[11] = (uint32_t)(0x40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[13] + (4));
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[8] = x[0] + (28);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x17ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[9]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (4))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (24))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (2))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (25))), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
  if ((fn != fv)) goto L_4c5b68;
  x[14] = x[27] + (1);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x1fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4c5aa4;
  x[13] = (uint32_t)(0ULL);
  goto L_4c5b44;
L_4c5aa4:;
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (3248))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (3264))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[11] + (3280))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (3616))), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x910970UL)), 16); v[21] = (u128)t; }
  x[13] = x[14] & 0x1ffffffe0ULL;
  v[16] = ((u128)0x101010101010101ULL << 64) | 0x101010101010101ULL;
  x[15] = x[0] + (92);
  v[4] = ((u128)0x1010101010101010ULL << 64) | 0x1010101010101010ULL;
  x[8] = x[8] + (x[13] << 2);
  v[5] = ((u128)0x1111111111111111ULL << 64) | 0x1111111111111111ULL;
  v[19] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[6] = ((u128)0x2000000020ULL << 64) | 0x2000000020ULL;
  v[7] = ((u128)0x2020202020202020ULL << 64) | 0x2020202020202020ULL;
  x[16] = x[13];
L_4c5ae4:;
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[24] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[25] = r; }
  { u128 r = (v[24] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[0] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[24] = r; }
  { u128 r = (v[25] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[25] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[25] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[25] = r; }
  v[17] = lift_vi(0, v[21], v[4], 8, 16);
  { u128 r = (v[25] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[24] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[25] = r; }
  v[18] = lift_vi(0, v[25], v[5], 8, 16);
  v[22] = lift_vi(0, v[25], v[16], 8, 16);
  v[20] = v[16];
  x[17] = x[15] + (-64);
  v[23] = v[19];
  v[3] = lift_vi(0, v[3], v[6], 32, 4);
  v[1] = lift_vi(0, v[1], v[6], 32, 4);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  v[2] = lift_vi(0, v[2], v[6], 32, 4);
  v[0] = lift_vi(0, v[0], v[6], 32, 4);
  { uint8_t t = (uint8_t)(v[20] >> 0); memcpy((void *)((x[17]) + 0), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 0); memcpy((void *)((x[17]) + 1), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 0); memcpy((void *)((x[17]) + 2), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 0); memcpy((void *)((x[17]) + 3), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 8); memcpy((void *)((x[17]) + 4), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 8); memcpy((void *)((x[17]) + 5), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 8); memcpy((void *)((x[17]) + 6), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 8); memcpy((void *)((x[17]) + 7), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 16); memcpy((void *)((x[17]) + 8), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 16); memcpy((void *)((x[17]) + 9), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 16); memcpy((void *)((x[17]) + 10), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 16); memcpy((void *)((x[17]) + 11), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 24); memcpy((void *)((x[17]) + 12), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 24); memcpy((void *)((x[17]) + 13), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 24); memcpy((void *)((x[17]) + 14), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 24); memcpy((void *)((x[17]) + 15), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 32); memcpy((void *)((x[17]) + 16), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 32); memcpy((void *)((x[17]) + 17), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 32); memcpy((void *)((x[17]) + 18), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 32); memcpy((void *)((x[17]) + 19), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 40); memcpy((void *)((x[17]) + 20), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 40); memcpy((void *)((x[17]) + 21), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 40); memcpy((void *)((x[17]) + 22), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 40); memcpy((void *)((x[17]) + 23), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 48); memcpy((void *)((x[17]) + 24), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 48); memcpy((void *)((x[17]) + 25), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 48); memcpy((void *)((x[17]) + 26), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 48); memcpy((void *)((x[17]) + 27), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 56); memcpy((void *)((x[17]) + 28), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 56); memcpy((void *)((x[17]) + 29), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 56); memcpy((void *)((x[17]) + 30), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 56); memcpy((void *)((x[17]) + 31), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 64); memcpy((void *)((x[17]) + 32), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 64); memcpy((void *)((x[17]) + 33), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 64); memcpy((void *)((x[17]) + 34), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 64); memcpy((void *)((x[17]) + 35), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 72); memcpy((void *)((x[17]) + 36), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 72); memcpy((void *)((x[17]) + 37), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 72); memcpy((void *)((x[17]) + 38), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 72); memcpy((void *)((x[17]) + 39), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 80); memcpy((void *)((x[17]) + 40), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 80); memcpy((void *)((x[17]) + 41), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 80); memcpy((void *)((x[17]) + 42), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 80); memcpy((void *)((x[17]) + 43), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 88); memcpy((void *)((x[17]) + 44), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 88); memcpy((void *)((x[17]) + 45), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 88); memcpy((void *)((x[17]) + 46), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 88); memcpy((void *)((x[17]) + 47), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 96); memcpy((void *)((x[17]) + 48), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 96); memcpy((void *)((x[17]) + 49), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 96); memcpy((void *)((x[17]) + 50), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 96); memcpy((void *)((x[17]) + 51), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 104); memcpy((void *)((x[17]) + 52), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 104); memcpy((void *)((x[17]) + 53), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 104); memcpy((void *)((x[17]) + 54), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 104); memcpy((void *)((x[17]) + 55), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 112); memcpy((void *)((x[17]) + 56), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 112); memcpy((void *)((x[17]) + 57), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 112); memcpy((void *)((x[17]) + 58), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 112); memcpy((void *)((x[17]) + 59), &t, 1); }
  { uint8_t t = (uint8_t)(v[20] >> 120); memcpy((void *)((x[17]) + 60), &t, 1); }
  { uint8_t t = (uint8_t)(v[21] >> 120); memcpy((void *)((x[17]) + 61), &t, 1); }
  { uint8_t t = (uint8_t)(v[22] >> 120); memcpy((void *)((x[17]) + 62), &t, 1); }
  { uint8_t t = (uint8_t)(v[23] >> 120); memcpy((void *)((x[17]) + 63), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 0); memcpy((void *)((x[15]) + 0), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 0); memcpy((void *)((x[15]) + 1), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 0); memcpy((void *)((x[15]) + 2), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 0); memcpy((void *)((x[15]) + 3), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 8); memcpy((void *)((x[15]) + 4), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 8); memcpy((void *)((x[15]) + 5), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 8); memcpy((void *)((x[15]) + 6), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 8); memcpy((void *)((x[15]) + 7), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 16); memcpy((void *)((x[15]) + 8), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 16); memcpy((void *)((x[15]) + 9), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 16); memcpy((void *)((x[15]) + 10), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 16); memcpy((void *)((x[15]) + 11), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 24); memcpy((void *)((x[15]) + 12), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 24); memcpy((void *)((x[15]) + 13), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 24); memcpy((void *)((x[15]) + 14), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 24); memcpy((void *)((x[15]) + 15), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 32); memcpy((void *)((x[15]) + 16), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 32); memcpy((void *)((x[15]) + 17), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 32); memcpy((void *)((x[15]) + 18), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 32); memcpy((void *)((x[15]) + 19), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 40); memcpy((void *)((x[15]) + 20), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 40); memcpy((void *)((x[15]) + 21), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 40); memcpy((void *)((x[15]) + 22), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 40); memcpy((void *)((x[15]) + 23), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 48); memcpy((void *)((x[15]) + 24), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 48); memcpy((void *)((x[15]) + 25), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 48); memcpy((void *)((x[15]) + 26), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 48); memcpy((void *)((x[15]) + 27), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 56); memcpy((void *)((x[15]) + 28), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 56); memcpy((void *)((x[15]) + 29), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 56); memcpy((void *)((x[15]) + 30), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 56); memcpy((void *)((x[15]) + 31), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 64); memcpy((void *)((x[15]) + 32), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 64); memcpy((void *)((x[15]) + 33), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 64); memcpy((void *)((x[15]) + 34), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 64); memcpy((void *)((x[15]) + 35), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 72); memcpy((void *)((x[15]) + 36), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 72); memcpy((void *)((x[15]) + 37), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 72); memcpy((void *)((x[15]) + 38), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 72); memcpy((void *)((x[15]) + 39), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 80); memcpy((void *)((x[15]) + 40), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 80); memcpy((void *)((x[15]) + 41), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 80); memcpy((void *)((x[15]) + 42), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 80); memcpy((void *)((x[15]) + 43), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 88); memcpy((void *)((x[15]) + 44), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 88); memcpy((void *)((x[15]) + 45), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 88); memcpy((void *)((x[15]) + 46), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 88); memcpy((void *)((x[15]) + 47), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 96); memcpy((void *)((x[15]) + 48), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 96); memcpy((void *)((x[15]) + 49), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 96); memcpy((void *)((x[15]) + 50), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 96); memcpy((void *)((x[15]) + 51), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 104); memcpy((void *)((x[15]) + 52), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 104); memcpy((void *)((x[15]) + 53), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 104); memcpy((void *)((x[15]) + 54), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 104); memcpy((void *)((x[15]) + 55), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 112); memcpy((void *)((x[15]) + 56), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 112); memcpy((void *)((x[15]) + 57), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 112); memcpy((void *)((x[15]) + 58), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 112); memcpy((void *)((x[15]) + 59), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 120); memcpy((void *)((x[15]) + 60), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 120); memcpy((void *)((x[15]) + 61), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 120); memcpy((void *)((x[15]) + 62), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 120); memcpy((void *)((x[15]) + 63), &t, 1); }
  v[21] = lift_vi(0, v[21], v[7], 8, 16);
  x[15] = x[15] + (128);
  if (!fz) goto L_4c5ae4;
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c5b68;
L_4c5b44:;
  x[14] = (uint32_t)(0x1ULL);
L_4c5b48:;
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (1))), &t, 1); }
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)(x[8]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (2))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (4);
  if (!fz) goto L_4c5b48;
L_4c5b68:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x17ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4c5b84;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5700UL)), 8); x[20] = (uint64_t)t; }
  x[10] = x[8];
  goto L_4c5c60;
L_4c5b84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[2] = (uint64_t)t; }
  x[14] = x[2] + (1);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0xfULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4c5ba8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5700UL)), 8); x[20] = (uint64_t)t; }
  x[13] = (uint32_t)(0ULL);
  x[10] = x[8];
  goto L_4c5c2c;
L_4c5ba8:;
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (3248))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (3264))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[11] + (3280))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (3616))), 16); v[3] = (u128)t; }
  x[13] = x[14] & 0x1fffffff0ULL;
  v[16] = ((u128)0x101010101010101ULL << 64) | 0x101010101010101ULL;
  { uint64_t e = (uint32_t)((uint32_t)x[28]); v[4] = lift_vsplat(e, 4); }
  x[10] = x[8] + (x[13] << 2);
  v[19] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[5] = ((u128)0x1000000010ULL << 64) | 0x1000000010ULL;
  x[9] = x[13];
L_4c5bd4:;
  v[7] = lift_vi(0, v[3], v[4], 32, 4);
  v[21] = lift_vi(0, v[1], v[4], 32, 4);
  v[6] = lift_vi(0, v[2], v[4], 32, 4);
  v[20] = lift_vi(0, v[0], v[4], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[21] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[21] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[7] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[7] = r; }
  { u128 r = (v[21] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[20] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[21] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[6] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[7] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[7] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[17] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[21] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[17] = r; }
  v[18] = lift_vi(0, v[17], v[16], 8, 16);
  v[3] = lift_vi(0, v[3], v[5], 32, 4);
  v[2] = lift_vi(0, v[2], v[5], 32, 4);
  v[1] = lift_vi(0, v[1], v[5], 32, 4);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  { uint8_t t = (uint8_t)(v[16] >> 0); memcpy((void *)((x[8]) + 0), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 0); memcpy((void *)((x[8]) + 1), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 0); memcpy((void *)((x[8]) + 2), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 0); memcpy((void *)((x[8]) + 3), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 8); memcpy((void *)((x[8]) + 4), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 8); memcpy((void *)((x[8]) + 5), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 8); memcpy((void *)((x[8]) + 6), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 8); memcpy((void *)((x[8]) + 7), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 16); memcpy((void *)((x[8]) + 8), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 16); memcpy((void *)((x[8]) + 9), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 16); memcpy((void *)((x[8]) + 10), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 16); memcpy((void *)((x[8]) + 11), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 24); memcpy((void *)((x[8]) + 12), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 24); memcpy((void *)((x[8]) + 13), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 24); memcpy((void *)((x[8]) + 14), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 24); memcpy((void *)((x[8]) + 15), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 32); memcpy((void *)((x[8]) + 16), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 32); memcpy((void *)((x[8]) + 17), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 32); memcpy((void *)((x[8]) + 18), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 32); memcpy((void *)((x[8]) + 19), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 40); memcpy((void *)((x[8]) + 20), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 40); memcpy((void *)((x[8]) + 21), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 40); memcpy((void *)((x[8]) + 22), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 40); memcpy((void *)((x[8]) + 23), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 48); memcpy((void *)((x[8]) + 24), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 48); memcpy((void *)((x[8]) + 25), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 48); memcpy((void *)((x[8]) + 26), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 48); memcpy((void *)((x[8]) + 27), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 56); memcpy((void *)((x[8]) + 28), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 56); memcpy((void *)((x[8]) + 29), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 56); memcpy((void *)((x[8]) + 30), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 56); memcpy((void *)((x[8]) + 31), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 64); memcpy((void *)((x[8]) + 32), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 64); memcpy((void *)((x[8]) + 33), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 64); memcpy((void *)((x[8]) + 34), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 64); memcpy((void *)((x[8]) + 35), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 72); memcpy((void *)((x[8]) + 36), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 72); memcpy((void *)((x[8]) + 37), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 72); memcpy((void *)((x[8]) + 38), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 72); memcpy((void *)((x[8]) + 39), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 80); memcpy((void *)((x[8]) + 40), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 80); memcpy((void *)((x[8]) + 41), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 80); memcpy((void *)((x[8]) + 42), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 80); memcpy((void *)((x[8]) + 43), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 88); memcpy((void *)((x[8]) + 44), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 88); memcpy((void *)((x[8]) + 45), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 88); memcpy((void *)((x[8]) + 46), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 88); memcpy((void *)((x[8]) + 47), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 96); memcpy((void *)((x[8]) + 48), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 96); memcpy((void *)((x[8]) + 49), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 96); memcpy((void *)((x[8]) + 50), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 96); memcpy((void *)((x[8]) + 51), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 104); memcpy((void *)((x[8]) + 52), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 104); memcpy((void *)((x[8]) + 53), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 104); memcpy((void *)((x[8]) + 54), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 104); memcpy((void *)((x[8]) + 55), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 112); memcpy((void *)((x[8]) + 56), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 112); memcpy((void *)((x[8]) + 57), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 112); memcpy((void *)((x[8]) + 58), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 112); memcpy((void *)((x[8]) + 59), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 120); memcpy((void *)((x[8]) + 60), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 120); memcpy((void *)((x[8]) + 61), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 120); memcpy((void *)((x[8]) + 62), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 120); memcpy((void *)((x[8]) + 63), &t, 1); }
  x[8] = x[8] + (64);
  v[0] = lift_vi(0, v[0], v[5], 32, 4);
  if (!fz) goto L_4c5bd4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5700UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c5c60;
L_4c5c2c:;
  x[8] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  x[11] = (uint32_t)(0x1ULL);
L_4c5c40:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (1))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (3))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 1); }
  x[10] = x[10] + (4);
  if (!fz) goto L_4c5c40;
L_4c5c60:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[10];
  x[11] = (uint32_t)(~(uint32_t)x[27]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[9] + (4);
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] << 2);
  if ((fn != fv)) goto L_4c5d18;
  x[12] = (uint32_t)((uint32_t)x[23]);
  x[11] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[22] << 1));
  x[14] = x[12] + (1);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  if (fc) goto L_4c5ca4;
  x[13] = (uint32_t)(0ULL);
  x[12] = (uint32_t)((uint32_t)x[8]);
  goto L_4c5cf4;
L_4c5ca4:;
  x[13] = x[14] & 0x1fffffffeULL;
  x[12] = (uint32_t)(0x18ULL);
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13] * (uint32_t)x[12]);
  x[9] = x[9] + (x[13] << 3);
  x[10] = x[10] + (8);
  x[15] = (uint32_t)((uint32_t)x[8]);
  x[16] = x[13];
L_4c5cc0:;
  x[17] = (uint32_t)((uint32_t)x[15] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (-4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[10] + (-2))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (8))), &t, 2); }
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[15] = (uint32_t)((uint32_t)x[15] + (48));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[10] + (6))), &t, 2); }
  x[10] = x[10] + (16);
  if (!fz) goto L_4c5cc0;
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c5d18;
L_4c5cf4:;
  x[10] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] + (2));
L_4c5cfc:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (4))), &t, 2); }
  x[9] = x[9] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[12] = (uint32_t)((uint32_t)x[12] + (24));
  if (!fz) goto L_4c5cfc;
L_4c5d18:;
  x[10] = (uint32_t)((uint32_t)x[2] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c5d58;
  x[10] = (uint32_t)(~(uint32_t)x[2]);
  x[12] = (uint32_t)((uint32_t)x[22]);
  x[11] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[23] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[14] = x[12] + (1);
  x[13] = (uint32_t)((uint32_t)x[10] << 2);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[11] << 2);
  if (fc) goto L_4c5d60;
  x[12] = (uint32_t)(0ULL);
  x[11] = (uint32_t)((uint32_t)x[13]);
  x[4] = x[9];
  goto L_4c5da8;
L_4c5d58:;
  x[4] = x[9];
  goto L_4c5dcc;
L_4c5d60:;
  x[12] = x[14] & 0x1fffffffeULL;
  x[11] = (uint32_t)(0x18ULL);
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12] * (uint32_t)x[11]);
  x[4] = x[9] + (x[12] << 3);
  x[9] = x[9] + (8);
  x[15] = x[12];
L_4c5d78:;
  x[16] = (uint32_t)((uint32_t)x[13] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[9] + (-8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (-6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (-4))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = x[9] + (16);
  x[13] = (uint32_t)((uint32_t)x[13] + (48));
  if (!fz) goto L_4c5d78;
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c5dcc;
L_4c5da8:;
  x[9] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
L_4c5db0:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[4]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[4] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[4] + (4))), &t, 2); }
  x[4] = x[4] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[11] = (uint32_t)((uint32_t)x[11] + (24));
  if (!fz) goto L_4c5db0;
L_4c5dcc:;
  x[9] = (uint32_t)(0xc0c0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xc00000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x17ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[4]), &t, 4); }
  if ((fn != fv)) goto L_4c5f64;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x18ULL);
  x[13] = x[2] + (1);
  x[1] = (uint32_t)(0xcULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (28));
  x[17] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[22] * (uint32_t)x[12]);
  x[10] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0x4ULL);
  x[15] = (uint32_t)(0x41ULL);
  x[16] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[13] & 0x1fffffffeULL;
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[2] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[17] + (4));
  x[3] = (uint32_t)(0x1ULL);
  goto L_4c5e34;
L_4c5e1c:;
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[5] + (24))), &t, 4); }
  x[4] = x[5] + (28);
L_4c5e24:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[4]), &t, 4); }
  if (fz) goto L_4c5f64;
L_4c5e34:;
  x[5] = x[4];
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x17ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)(x[5] + (4)), &t, 1); }
  x[5] = x[5] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[5] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[5] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[5] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[5] + (12))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[5] + (20))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[5] + (21))), &t, 1); }
  if ((fn != fv)) goto L_4c5e1c;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = x[5] + (24);
  if ((fc && !fz)) goto L_4c5e68;
  x[4] = (uint32_t)(0ULL);
  goto L_4c5ed4;
L_4c5e68:;
  x[6] = 0ULL;
  x[5] = x[5] + (x[0] << 3);
  x[4] = x[4] + (40);
L_4c5e74:;
  x[7] = (uint32_t)((uint32_t)x[6] | 0x1ULL);
  x[24] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[6] << 1));
  x[7] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 1));
  x[6] = x[6] + (2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[4] + (-11))), &t, 1); }
  x[25] = (uint32_t)((uint32_t)x[24] | 0x1ULL);
  x[24] = (uint32_t)((uint32_t)x[24] + (2));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (-3))), &t, 1); }
  x[26] = (uint32_t)((uint32_t)x[7] + (1));
  x[7] = (uint32_t)((uint32_t)x[7] + (2));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[4] + (-12))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[4] + (-4))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[4] + (-8))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[4]), &t, 1); }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[4] + (-10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[4] + (-9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[4] + (-2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[4] + (-1))), &t, 1); }
  x[4] = x[4] + (16);
  if (!fz) goto L_4c5e74;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[0]);
  if (fz) goto L_4c5f04;
L_4c5ed4:;
  x[6] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[4] << 1));
  x[4] = (uint32_t)((uint32_t)x[4] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[5] + (1))), &t, 1); }
  x[7] = (uint32_t)((uint32_t)x[6] + (1));
  x[6] = (uint32_t)((uint32_t)x[6] + (2));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[5]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[5] + (4))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[5] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[5] + (3))), &t, 1); }
  x[5] = x[5] + (8);
  if (!fz) goto L_4c5ed4;
L_4c5f04:;
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(x[5]), &t, 4); }
  x[5] = x[5] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x17ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[4] = x[5];
  if ((fn != fv)) goto L_4c5e24;
  x[4] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10] * (uint32_t)x[12]);
  x[6] = (uint32_t)((uint32_t)x[4] + (24));
  x[7] = (uint32_t)((uint32_t)x[1]);
  x[24] = (uint32_t)((uint32_t)x[22]);
L_4c5f24:;
  x[25] = (uint32_t)((uint32_t)x[7] + (-24));
  { uint16_t t = (uint16_t)((uint32_t)x[7]); memcpy((void *)(x[5]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[5] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[5] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[5] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[5] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[5] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[5] + (20))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  x[24] = (uint32_t)x[24];
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[5] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[5] + (16))), &t, 2); }
  x[5] = x[5] + (24);
  x[7] = (uint32_t)((uint32_t)x[7] + (24));
  if (!fz) goto L_4c5f24;
  x[4] = x[5];
  goto L_4c5e24;
L_4c5f64:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  x[23] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)(0x118ULL);
  x[1] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[21] = (uint64_t)t; }
  x[9] = (uint32_t)(0xaULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5a98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (1284))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4bc0UL)), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[10] = (uint64_t)t; }
  x[8] = x[22] + x[8] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5b90UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c6168;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0dc8UL)), 8); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0xffffffffffffed72ULL);
  x[15] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[15]);
  x[10] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  x[11] = x[19] + (16);
  x[13] = (uint32_t)(0xaULL);
  x[15] = (uint32_t)((uint32_t)x[15] & 0xffffULL);
  x[16] = (uint32_t)(0x128dULL);
  goto L_4c600c;
L_4c5ffc:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[0] = (uint64_t)(int64_t)t; }
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4c6168;
L_4c600c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[0] = (uint32_t)(int32_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 2))), 4); x[2] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + x[2];
  if (fz) goto L_4c607c;
  x[3] = x[22] + (6);
  goto L_4c603c;
L_4c602c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[3] = x[3] + (10);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c607c;
L_4c603c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + (-4))), 2); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c6058;
  { int16_t t = 0; memcpy(&t, (const void *)(x[3]), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c6158;
L_4c6058:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4c602c;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c602c;
  { int16_t t = 0; memcpy(&t, (const void *)(x[3]), 2); x[4] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c602c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (-2))), 2); x[12] = (uint32_t)(int32_t)t; }
L_4c607c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 2); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_4c612c;
L_4c6084:;
  x[1] = x[1] + x[2];
  x[1] = x[1] + (28);
  x[2] = (uint32_t)(0x1ULL);
L_4c6090:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (-2))), 2); x[3] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); x[5] = (uint64_t)(int64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[3]);
  x[4] = (uint32_t)((uint32_t)x[3] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[3]));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[4] >> 3));
  x[4] = x[17] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[4] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (3358))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] & 0x7ULL);
  x[3] = (uint32_t)((uint32_t)x[23] << ((uint32_t)x[3] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)((uint32_t)x[4]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = x[0] + x[5];
  if (fz) goto L_4c60f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (1284))), 2); x[17] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[4] = (uint64_t)t; }
  x[17] = x[22] + x[17] * x[13];
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (6))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c610c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-4))), 1); x[17] = (uint64_t)t; }
  if ((((uint32_t)x[17] >> 0) & 1) != 0) goto L_4c6100;
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[3] + (18))), &t, 1); }
  goto L_4c610c;
L_4c60f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] | 0x4ULL);
  goto L_4c6108;
L_4c6100:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] | 0x1ULL);
L_4c6108:;
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)(x[3]), &t, 1); }
L_4c610c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 2); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4c6128;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[17] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (1));
  x[1] = x[1] + (8);
  goto L_4c6090;
L_4c6128:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[17] = (uint64_t)t; }
L_4c612c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (1284))), 2); x[1] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  x[1] = x[22] + x[1] * x[13];
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (6))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c5ffc;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[14]), &t, 4); }
  goto L_4c5ffc;
L_4c6158:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (-2))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 2); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] != 0) goto L_4c6084;
  goto L_4c612c;
L_4c6168:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c6430;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[16] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0x8060ULL);
  x[12] = (uint32_t)(0x5030ULL);
  x[13] = (uint32_t)(0x8040ULL);
  x[14] = (uint32_t)(0x4020ULL);
  x[10] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x800000ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x500000ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x400000ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x200000ULL);
  x[15] = (uint32_t)(0x1ULL);
  x[16] = x[19] + x[16];
  x[17] = (uint32_t)(0x40ffULL);
  goto L_4c61c4;
L_4c61ac:;
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[2] + (4))), &t, 4); }
L_4c61b0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[16] = x[16] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4c6430;
L_4c61c4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c624c;
  x[4] = (uint32_t)(0ULL);
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[5] = x[22] + (6);
  goto L_4c6200;
L_4c61ec:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (4))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[5] = x[5] + (10);
  x[4] = (uint32_t)((uint32_t)x[4] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c625c;
L_4c6200:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (-4))), 2); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c61ec;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[5]), 2); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c622c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-2))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (4))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[4]);
L_4c622c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (2))), 2); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c61ec;
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (-2))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[4]);
  goto L_4c61ec;
L_4c624c:;
  x[3] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint32_t)(0ULL);
L_4c625c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[4] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[3] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[3] & 0x7ULL);
  x[7] = (uint32_t)((uint32_t)x[2] + (7));
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[3]));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[2] & 0x7ULL);
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)((uint32_t)x[2]));
  { int32_t t = 0; memcpy(&t, (const void *)((x[16] + (8))), 4); x[7] = (uint64_t)(int64_t)t; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 3));
  x[4] = x[4] + (3358);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), 1); x[2] = (uint64_t)t; }
  x[7] = x[16] + x[7];
  x[5] = (uint32_t)((uint32_t)x[15] << ((uint32_t)x[5] & 31));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> 3));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (28))), 1); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 0))), 1); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[5] & (uint32_t)x[2]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (52))), 1); x[2] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[20] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[7] + (28))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (76))), 1); x[5] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] | 0x80ULL);
  x[6] = (uint32_t)((uint32_t)x[15] << ((uint32_t)x[6] & 31));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[7] + (52))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (100))), 1); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[6] & (uint32_t)x[3]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[7] + (12))), 4); x[6] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (124))), 1); x[20] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[7] + (76))), &t, 1); }
  x[2] = (uint32_t)((uint32_t)x[2] | 0x80ULL);
  x[5] = x[7] + (4);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[7] + (100))), &t, 1); }
  x[2] = x[5] + x[6];
  x[6] = (uint32_t)((uint32_t)x[20] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[7] + (124))), &t, 1); }
  if ((uint32_t)x[3] == 0) goto L_4c632c;
  if ((uint32_t)x[4] == 0) goto L_4c632c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (72))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (96))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (120))), 1); x[20] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[6] & 0x7fULL);
  x[7] = (uint32_t)((uint32_t)x[7] & 0x7fULL);
  x[20] = (uint32_t)((uint32_t)x[20] & 0x7fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[5] + (72))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[5] + (96))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[5] + (120))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (18))), 1); x[5] = (uint64_t)t; }
  if ((((uint32_t)x[5] >> 0) & 1) == 0) goto L_4c6360;
  goto L_4c63a0;
L_4c632c:;
  x[6] = (uint32_t)((uint32_t)x[4] | (uint32_t)x[3]);
  if ((uint32_t)x[6] == 0) goto L_4c6358;
  if ((uint32_t)x[3] == 0) goto L_4c6350;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (24))), 1); x[6] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[6] & 0x7fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[5] + (24))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (18))), 1); x[5] = (uint64_t)t; }
  if ((((uint32_t)x[5] >> 0) & 1) == 0) goto L_4c6360;
  goto L_4c63a0;
L_4c6350:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (18))), 1); x[6] = (uint64_t)t; }
  if ((((uint32_t)x[6] >> 2) & 1) == 0) goto L_4c638c;
L_4c6358:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (18))), 1); x[5] = (uint64_t)t; }
  if ((((uint32_t)x[5] >> 0) & 1) != 0) goto L_4c63a0;
L_4c6360:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[3] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (1284))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(x[2]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (1284))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c61ac;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[2] + (4))), &t, 4); }
  goto L_4c61b0;
L_4c638c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 1); x[6] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[6] & 0x7fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[5] + (48))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (18))), 1); x[5] = (uint64_t)t; }
  if ((((uint32_t)x[5] >> 0) & 1) == 0) goto L_4c6360;
L_4c63a0:;
  if ((uint32_t)x[4] == 0) goto L_4c63c8;
  if ((uint32_t)x[3] == 0) goto L_4c63c8;
  if ((((uint32_t)x[5] >> 2) & 1) == 0) goto L_4c63c8;
  x[3] = (uint32_t)(0x387fULL);
  x[5] = (uint32_t)(0x70ffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(x[2]), &t, 4); }
  x[4] = (uint32_t)(0x207fULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x380000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x700000ULL);
  goto L_4c6400;
L_4c63c8:;
  if ((((uint32_t)x[5] >> 1) & 1) != 0) goto L_4c63ec;
  x[3] = (uint32_t)((uint32_t)x[13] + (64));
  x[5] = (uint32_t)(0x8040ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(x[2]), &t, 4); }
  x[3] = (uint32_t)(0x4020ULL);
  x[4] = (uint32_t)((uint32_t)x[14] + (32));
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x400000ULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x200000ULL);
  goto L_4c6400;
L_4c63ec:;
  x[4] = (uint32_t)(0x4020ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[2]), &t, 4); }
  x[3] = (uint32_t)((uint32_t)x[14] + (32));
  x[5] = (uint32_t)((uint32_t)x[13] + (64));
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x200000ULL);
L_4c6400:;
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[2] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (1284))), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c6420;
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(x[2]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (1284))), 2); x[5] = (uint32_t)(int32_t)t; }
L_4c6420:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c61b0;
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (4))), &t, 4); }
  goto L_4c61b0;
L_4c6430:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c64fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7MiniMap16AutoPointMoveMapEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33c0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c64d0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xaULL);
  x[10] = x[10] + (4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (1284))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[11] = x[22] + x[11] * x[12];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[11] = (uint64_t)t; }
L_4c646c:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c6484;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint64_t)t; }
  x[10] = x[10] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c646c;
  goto L_4c64d0;
L_4c6484:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4c64bc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x7ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[9] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
L_4c64bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
L_4c64d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  x[0] = (uint32_t)(0x9ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  sp = sp + (112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4c5960(0x4c5960UL, (void *)&asm_4c5960);
