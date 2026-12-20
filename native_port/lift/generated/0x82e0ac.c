#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7cocos2d6GLView26handleTouchesOfEndOrCancelENS_10EventTouch9EventCodeEiPlPfS4_ @ 0x72e0ac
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

static lift_x01 asm_72e0ac(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (12))), &t, 4); }
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[23] = x[0];
  x[0] = sp + (40);
  x[20] = x[5];
  x[21] = x[4];
  x[22] = x[3];
  x[25] = (uint32_t)((uint32_t)x[2]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  x[19] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74da14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d10EventTouchC1Ev
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_72e2fc;
  x[27] = 0ULL;
  x[8] = x[19] + (40);
  x[28] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc872d8UL)), 8); x[8] = (uint64_t)t; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc872d8UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc87000UL);
  if (x[8] != 0) goto L_72e168;
  goto L_72e154;
L_72e130:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc87000UL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc872e0UL)), 8); x[8] = (uint64_t)t; }
  x[1] = x[25];
  x[8] = x[8] + (-1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (736))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30e2ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk113__tree_removeIPNS_16__tree_node_baseIPvEEEEvT_S5_
  x[0] = x[25];
  lift_delete((void *)x[0]);
L_72e154:;
  x[27] = x[27] + (1);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72e2fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_72e154;
L_72e168:;
  x[9] = x[27] << 2;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[27] << 3))), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (x[9] << 0))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (x[9] << 0))), 4); v[1] = (u128)t; }
  x[25] = x[24];
L_72e17c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[25] = ((fn != fv)) ? (uint64_t)x[25] : (uint64_t)(x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_72e17c;
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72e154;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_72e154;
  { int32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc872e8UL) + (x[9] << 3))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  if (x[8] == 0) goto L_72e340;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (28))), 8); v[2] = (u128)t; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[1] >> (32 * 0)) << 32);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (72))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 1); x[9] = (uint64_t)t; }
  v[0] = lift_vf(3, v[0], v[2], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (36))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (28))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[8] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[8] + (44))) + 4), &t, 4); }
  if ((uint32_t)x[9] != 0) goto L_72e204;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (16))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (36))), &t, 8); }
L_72e204:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72e21c;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  x[9] = x[9] + (8);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (88))), &t, 8); }
  goto L_72e228;
L_72e21c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x72e5a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN7cocos2d5TouchENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
L_72e228:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc872e8UL) + (x[8] << 3))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc872e8UL);
  if ((fc && !fz)) goto L_72e260;
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc87000UL);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc87360UL)), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[8] & 31));
  x[8] = (uint32_t)((uint32_t)x[9] & ~(uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (864))), &t, 4); }
L_72e260:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_72e154;
  x[25] = x[24];
  x[8] = x[0];
L_72e270:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[25] = ((fn != fv)) ? (uint64_t)x[25] : (uint64_t)(x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_72e270;
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72e154;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_72e154;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_72e2b4;
L_72e2a4:;
  x[8] = x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_72e2a4;
  goto L_72e2e0;
L_72e2b4:;
  x[9] = x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (16)), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72e2e0;
L_72e2c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[9] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (16)), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_72e2c8;
L_72e2e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc872d0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_72e130;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc872d0UL)), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc87000UL);
  goto L_72e130;
L_72e2fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72e340;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (72))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73b614UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8Director11getInstanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (176))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x743154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d15EventDispatcher13dispatchEventEPNS_5EventE
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72e340;
L_72e32c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f474UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3Ref7releaseEv
  x[20] = x[20] + (8);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_72e32c;
L_72e340:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50d0UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  if (x[0] == 0) goto L_72e360;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_delete((void *)x[0]);
L_72e360:;
  x[0] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73fdc4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d5EventD2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_72e39c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_72e39c:;
  abort();
  goto L_72e3a8;
L_72e3a8:;
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50d0UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  if (x[0] == 0) goto L_72e3cc;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_delete((void *)x[0]);
L_72e3cc:;
  x[0] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73fdc4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d5EventD2Ev
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall cocos2d_GLView_handleTouchesOfEndOrCancel(GLView *self,undefined4 param_2,uint param_3,long param_4,long param_5,long param_6)
{
  asm_72e0ac((uint64_t)(uintptr_t)self, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)param_4, (uint64_t)param_5, (uint64_t)param_6, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_72e0ac(0x72e0acUL, (void *)&asm_72e0ac);
