#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field12MovieProcessEP10ACTIONDATA @ 0x451868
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

static lift_x01 asm_451868(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4518a4;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45175cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21MovieProcessInitializEP10ACTIONDATA
L_4518a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (93))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac49f0UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f0UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if (fz) goto L_451958;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4519d4;
  if ((uint32_t)x[8] != 0) goto L_451b48;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_451b48;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_451b48;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 26) & 1) != 0) goto L_451b48;
  if ((((uint32_t)x[8] >> 20) & 1) == 0) goto L_451918;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_451b48;
L_451918:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3892))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[26] + (3896))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3384UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18vppspGetFileNameIDi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_451aec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (3896))), 4); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x500ULL);
  x[5] = (uint32_t)(0x2d0ULL);
  x[1] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d8af8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7XpMovie6createEibbbii
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_451b08;
  goto L_451b40;
L_451958:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[21] >> 7) & 1) != 0) goto L_451a1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (3904))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d9d18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN17MovieImgToTexture6updateEv
  if ((((uint32_t)x[21] >> 2) & 1) != 0) goto L_451a48;
  if (x[20] == 0) goto L_451a48;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_451a48;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2670UL)), 8); x[8] = (uint64_t)t; }
  if (fz) goto L_4519a4;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3728UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
L_4519a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_451b48;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac36f0UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  goto L_451b48;
L_4519d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_451b48;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_451b48;
  if ((((uint32_t)x[8] >> 7) & 1) == 0) goto L_451a14;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c58UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_451ad8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-5));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_451acc;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x451e00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_451e00
L_451a14:;
  x[8] = (uint32_t)(0x2ULL);
  goto L_451b44;
L_451a1c:;
  if ((((uint32_t)x[21] >> 2) & 1) == 0) goto L_451a38;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c58UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_451a38;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (75))), &t, 1); }
L_451a38:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x451e00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_451e00
  goto L_451b48;
L_451a48:;
  if ((((uint32_t)x[21] >> 2) & 1) != 0) goto L_451a58;
  if (x[20] != 0) goto L_451a58;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (3904))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_451b48;
L_451a58:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_451b48;
  if (x[20] == 0) goto L_451a98;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac36f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3728UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2670UL)), 8); x[10] = (uint64_t)t; }
  x[0] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[9]), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[10]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_451a98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (93))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffffffefULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (3892))), &t, 4); }
  if ((((uint32_t)x[21] >> 2) & 1) == 0) goto L_451d8c;
L_451abc:;
  x[8] = (uint32_t)(0ULL);
  x[20] = 0ULL;
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_451d38;
  goto L_451d68;
L_451acc:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_451b48;
L_451ad8:;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x451e00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_451e00
  x[8] = (uint32_t)(0xffULL);
  goto L_451b44;
L_451aec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac49f0UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[22]), &t, 4); }
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_451b40;
L_451b08:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (84))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x58ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (86))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[2] = (uint64_t)t; }
  x[21] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[3] = (uint64_t)t; }
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d9b04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN17MovieImgToTextureC1EPKviiib
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[24] + (3904))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[23]), &t, 8); }
L_451b40:;
  x[8] = (uint32_t)(0x1ULL);
L_451b44:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (93))), &t, 1); }
L_451b48:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (3892))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_451d30;
L_451b54:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3892))), &t, 4); }
  if (!fz) goto L_451d38;
  if (x[20] == 0) goto L_451b74;
L_451b64:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_451b74:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (3904))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[23]), &t, 8); }
  if (x[20] == 0) goto L_451b98;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d9c64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN17MovieImgToTextureD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_451b98:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[24] + (3904))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[22]), &t, 4); }
L_451ba0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_451ba0;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x7fffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[28]), &t, 4); }
L_451bbc:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3892))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (3904))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_451d40;
L_451bc8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) != 0) goto L_451bd4;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_451d40;
L_451bd4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_451d40;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (84))), 2); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x48ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (86))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); v[2] = (u128)t; }
  x[8] = x[8] + x[9] * x[10];
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (3904))), 8); x[0] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[20] = (uint64_t)t; }
  v[8] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 4); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  x[12] = (uint32_t)(0xcccdULL);
  v[9] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xcccc0000ULL);
  v[10] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (460))), 4); v[0] = (u128)t; }
  x[10] = x[11] * x[12];
  x[13] = (uint32_t)(0xaULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  x[10] = x[10] >> 35;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  x[8] = x[10] + (x[10] << 4);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10] * (uint32_t)x[13]);
  x[9] = x[20] + x[14] * x[9];
  x[19] = x[8] + ((uint64_t)(uint8_t)(uint32_t)x[10] << 0);
  v[11] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  x[1] = x[9] + (x[19] << 3);
  v[0] = v[10];
  v[1] = v[11];
  v[2] = v[8];
  v[3] = v[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d9dd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN17MovieImgToTexture7addprimEPmRPhffff
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (3896))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdb8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_451d40;
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[22] = x[19] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (3904))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[19] = (uint64_t)t; }
  x[21] = (uint32_t)(0xa00ULL);
  v[0] = (u128)(uint64_t)(0x40400000ULL);
  x[8] = x[20] + x[8] * x[21];
  x[1] = x[8] + x[22];
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  x[2] = x[19];
  v[1] = v[11];
  v[2] = v[8];
  v[3] = v[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d9dd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN17MovieImgToTexture7addprimEPmRPhffff
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  v[0] = (u128)(uint64_t)(0x40000000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (3904))), 8); x[0] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  x[8] = x[20] + x[8] * x[21];
  x[1] = x[8] + x[22];
  x[2] = x[19];
  v[0] = v[10];
  v[2] = v[8];
  v[3] = v[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[10] = (u128)t; }
  sp = sp + (144);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d9dd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN17MovieImgToTexture7addprimEPmRPhffff
  return lift_x01{x[0], x[1]};
L_451d30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_451d68;
L_451d38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (3904))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_451bc8;
L_451d40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[10] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_451d68:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_451d7c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (3892))), &t, 4); }
  if (x[20] != 0) goto L_451b64;
  goto L_451b74;
L_451d7c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (3892))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_451b54;
  goto L_451d38;
L_451d8c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (3896))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (-3566));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_451db4;
  x[9] = (uint32_t)(0x78ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (3892))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  x[8] = (uint32_t)(0x77ULL);
  goto L_451bbc;
L_451db4:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xdb6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_451dd4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xdbeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_451abc;
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3892))), &t, 4); }
  x[8] = (uint32_t)(0x3ULL);
  goto L_451bbc;
L_451dd4:;
  x[9] = (uint32_t)(0x3cULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x18ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (3892))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  x[8] = (uint32_t)(0x3bULL);
  goto L_451bbc;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_451868(0x451868UL, (void *)&asm_451868);
