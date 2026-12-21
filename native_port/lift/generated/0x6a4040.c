#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5a4040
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

static lift_x01 asm_5a4040(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-240);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  x[29] = sp + (224);
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (512))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[22] = (uint64_t)t; }
  x[9] = x[20] + (523);
  v[1] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (512))), &t, 8); }
  x[8] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 2); }
  x[8] = (uint32_t)(0xffULL);
  x[9] = x[20] + (596);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (525))), &t, 1); }
  x[8] = (uint32_t)(0x2ULL);
  v[0] = (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (16))), &t, 4); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[20] + (628);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (624))), &t, 4); }
  x[8] = (uint32_t)(0x108ULL);
  x[21] = x[0];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[20] + (616))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (528))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  x[8] = (uint32_t)(0x3c0ULL);
  x[0] = sp + (96);
  x[1] = sp + (104);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (96))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (100))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (88))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (80))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e35a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos210RRotMatrixEPKN8xpLibgte7SVECTOREPNS0_6MATRIXE
  x[0] = sp + (104);
  x[1] = sp + (80);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11TransMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[1] = sp + (104);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e377cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos211RZRotMatrixEiPN8xpLibgte6MATRIXE
  x[0] = sp + (104);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  x[0] = sp + (104);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0238UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetTransMatrixEPKNS_6MATRIXE
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); x[8] = (uint64_t)t; }
  x[14] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (160));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((sp + (40))), &t, 8); }
  if (fz) goto L_5a42c8;
  if ((uint32_t)x[8] != 0) goto L_5a43ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1f39ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x547cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Flash_RealTimeTexv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (48))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a4218;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (44))), 4); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0x88ULL);
  x[10] = (uint32_t)(0x3630ULL);
  x[11] = (uint32_t)(0x3a30ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5a41ac;
L_5a4194:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[14] = (uint32_t)((uint32_t)x[13] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5a4218;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a4194;
L_5a41ac:;
  x[12] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[8];
  x[15] = (uint32_t)((uint32_t)x[12] << 2);
L_5a41bc:;
  x[12] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[13];
  x[16] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[13] << 1));
  x[17] = x[19] + x[12] * x[9];
  x[16] = (uint32_t)((uint32_t)x[16] << 2);
  x[17] = x[17] + (x[14] << 2);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[17] + (9248))), &t, 4); }
  x[17] = (uint32_t)((uint32_t)x[16] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  x[12] = x[19] + (x[12] << 5);
  x[17] = (uint32_t)((uint32_t)x[17] & 0xc0ULL);
  x[12] = x[12] + x[14];
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[17]);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (x[10] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (x[11] << 0))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (44))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[16] = (uint32_t)((uint32_t)x[12] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5a41bc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (48))), 4); x[13] = (uint64_t)t; }
  goto L_5a4194;
L_5a4218:;
  x[0] = (uint32_t)(0x22ULL);
  x[1] = (uint32_t)(0xfff8ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[19] = x[3];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (72))), &t, 4); }
  x[0] = (uint32_t)(0x25ULL);
  x[1] = (uint32_t)(0xfff8ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (76))), &t, 4); }
  x[0] = (uint32_t)(0x26ULL);
  x[1] = (uint32_t)(0xfffaULL);
  x[2] = (uint32_t)(0x7f40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (80))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x40ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (68))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (88))), &t, 1); }
  goto L_5a49fc;
L_5a42c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[10] = (uint32_t)(0xf4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac43a8UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (11))), &t, 1); }
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (16))), &t, 16); }
  x[10] = x[11] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1112))), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1112))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1112))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (36))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (52))), 8); v[1] = (u128)t; }
  v[0] = lift_vi(1, v[0], v[1], 32, 2);
  v[0] = lift_vshift(v[0], 0, 32, 2, 16);  // shl
  v[0] = lift_vshift(v[0], 2, 32, 2, 16);  // sshr
  v[0] = lift_vf1(0, v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[20] + (616))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (92))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (89))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (92))), &t, 2); }
  if ((uint32_t)x[10] == 0) goto L_5a442c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (60))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (64));
  x[10] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (64))), &t, 4); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (60))), &t, 4); }
  if (!fn) goto L_5a4460;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (88))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (60))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (88))), &t, 1); }
  goto L_5a4460;
L_5a43ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (72))), 4); x[1] = (uint64_t)t; }
  x[20] = x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (76))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1f39ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x547cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Flash_RealTimeTexv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (421))), 1); x[8] = (uint64_t)t; }
  x[0] = x[20];
  x[8] = x[8] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53020UL) + (x[8] << 0))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53020UL) + (x[8] << 0))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (421))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53030UL) + (x[8] << 3))), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc53030UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  goto L_5a49fc;
L_5a442c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (60))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (192));
  x[10] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (64))), &t, 4); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x801ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (60))), &t, 4); }
  if ((fn != fv)) goto L_5a4460;
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (64))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (89))), &t, 1); }
L_5a4460:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (68))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x160ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[14] + (44))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[14] + (44))) + 4), 4); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(0x3fffULL);
  x[15] = (uint32_t)(0x88ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[11]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  x[10] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[10] = x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (9248))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (60))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (72))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 14);
  x[10] = (uint32_t)((uint32_t)x[9] << 7);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (2047));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[22] = (uint32_t)((uint32_t)x[8] + (4096));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 11));
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[24] + (4096));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (60))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (76))), 4); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x40ULL);
  x[5] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[9] = (uint32_t)((uint32_t)x[8] + (2047));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 11));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x40ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (60))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (80))), 4); x[1] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 5));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (48))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a4948;
  x[8] = x[20] + (512);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (44))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2420ULL);
  x[15] = (uint32_t)(0x8e39ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (8))), &t, 8); }
  x[24] = x[21] + (640);
  x[25] = x[21] + (648);
  x[23] = x[21] + (656);
  x[28] = x[21] + (660);
  x[10] = (uint32_t)(0x1ULL);
  x[26] = x[19] + x[9];
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x38e30000ULL);
  x[16] = (uint32_t)(0xcULL);
  x[17] = (uint32_t)(0xfffffffffffffffaULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5a4600;
L_5a45e8:;
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a4788;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a45e8;
L_5a4600:;
  x[8] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[10];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (24))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[10] = x[8] + (-1);
  x[8] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[9] << 2);
  x[27] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
L_5a462c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[27];
  x[8] = x[8] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[27] << 4);
  x[22] = x[8] << 3;
  x[19] = x[9] << 2;
  x[8] = x[26] + x[22];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x88ULL);
  x[10] = x[26] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[27] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[11] = x[10] + (-136);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[19] << 0))), 4); x[12] = (uint64_t)t; }
  x[13] = x[13] << 2;
  x[10] = x[10] + (136);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[14] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 4); x[12] = (uint64_t)t; }
  x[14] = x[14] << 2;
  x[0] = x[24];
  x[1] = x[25];
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[19] << 0))), 4); x[12] = (uint64_t)t; }
  x[2] = x[23];
  x[3] = x[28];
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[14] << 0))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[13] << 0))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[13] << 0))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[14] << 0))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[14] << 0))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (668))), &t, 4); }
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[19] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (44))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[16]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9] * (uint32_t)x[17]);
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (640))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (48))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9] * (uint32_t)x[17]);
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (642))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (644))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[4] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (664))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (648))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(0x8e39ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (36))), 4); x[9] = (uint64_t)t; }
  x[10] = x[10] + x[22];
  x[10] = x[10] + x[19];
  x[17] = (uint32_t)(0xfffffffffffffffaULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (-197));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (650))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (40))), 4); x[9] = (uint64_t)t; }
  x[16] = (uint32_t)(0xcULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x38e30000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (-112));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4624))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (44))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[27] + (1));
  x[27] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5a462c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (48))), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  goto L_5a45e8;
L_5a4788:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a4948;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (44))), 4); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[6] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1210ULL);
  x[11] = (uint32_t)(0x8080ULL);
  x[8] = (uint32_t)(0x1ULL);
  v[0] = (u128)(uint64_t)(0x41400000ULL);
  x[9] = x[5] + x[9];
  x[10] = (uint32_t)(0x88ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x10800000ULL);
  x[12] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5a47ec;
L_5a47d0:;
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[14] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5a4948;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a47d0;
L_5a47ec:;
  x[15] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[12] << 1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[16] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] << 2);
  x[14] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[12];
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  x[13] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[12];
  x[14] = x[14] + (1);
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[15] = (uint32_t)(0x1ULL);
L_5a4810:;
  x[17] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[15];
  x[17] = x[17] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 4);
  x[17] = x[17] << 3;
  x[0] = x[13] << 2;
  x[1] = x[5] + x[17];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (x[0] << 0))), 4); v[3] = (u128)t; }
  x[17] = x[9] + x[17];
  x[2] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[15] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[2] = x[2] + (136);
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[20] + (532))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (x[0] << 0))), 4); v[3] = (u128)t; }
  x[3] = x[5] + x[2];
  x[2] = x[9] + x[2];
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[20] + (536))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (x[0] << 0))), 4); v[3] = (u128)t; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[20] + (548))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (x[0] << 0))), 4); v[3] = (u128)t; }
  x[0] = x[14] << 2;
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[20] + (552))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (x[0] << 0))), 4); v[3] = (u128)t; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[20] + (564))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (x[0] << 0))), 4); v[3] = (u128)t; }
  x[17] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[15] << 1));
  x[17] = (uint32_t)((uint32_t)x[17] << 2);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[20] + (568))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (x[0] << 0))), 4); v[3] = (u128)t; }
  v[5] = lift_fbits((lift_f32(v[4]) + lift_f32(v[0])));
  x[15] = (uint32_t)((uint32_t)x[15] + (1));
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[20] + (580))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (x[0] << 0))), 4); v[3] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[20] + (540))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[20] + (544))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[20] + (556))), &t, 4); }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[20] + (560))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[20] + (572))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[20] + (576))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[20] + (588))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[20] + (592))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (520))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[20] + (584))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (1384))), 8); x[16] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[7] + (96))) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[7] + (96))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[7] + (64))) + 0), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[7] + (64))) + 16), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[16] + (112))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[7]) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[7]) + 16), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[7] + (32))) + 0), 16); v[16] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[7] + (32))) + 16), 16); v[17] = (u128)t; }
  { u128 t = (u128)(v[6]); memcpy((void *)(((x[16] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[16] + (80))) + 16), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[16] + (112))), &t, 4); }
  { u128 t = (u128)(v[3]); memcpy((void *)(x[16]), &t, 16); }
  { u128 t = (u128)(v[17]); memcpy((void *)(((x[16] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)(((x[16] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[7]); memcpy((void *)(((x[16] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[16]); memcpy((void *)(((x[16] + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (1120))), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[0] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[0] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[16]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (1120))), 8); x[17] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[6] + (1120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (1384))), 8); x[17] = (uint64_t)t; }
  x[17] = x[17] + (128);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[16] + (1384))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (44))), 4); x[17] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[17] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5a4810;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (48))), 4); x[13] = (uint64_t)t; }
  goto L_5a47d0;
L_5a4948:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xf4ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4800UL)), 8); x[10] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[10];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (16))), &t, 16); }
  x[9] = x[11] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1408))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1408))), 8); x[11] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (1408))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[20] = (uint64_t)t; }
  x[19] = x[20] + (32);
  x[0] = x[19];
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1120))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1120))), 8); x[8] = (uint64_t)t; }
  x[19] = (x[19] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[10] + (1120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
L_5a49fc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a4a30;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (240);
  return lift_x01{x[0], x[1]};
L_5a4a30:;
  abort();
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (34))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (33))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (34))), &t, 1); }
  if (!fz) goto L_5a4b28;
  { int8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (34))), &t, 1); }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_5a4b28;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5a4ac8;
  x[8] = x[23] + (-1);
  x[9] = x[19] + (x[8] << 5);
L_5a4aac:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (-32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (-32))) + 16), 16); v[1] = (u128)t; }
  x[8] = x[8] + (-1);
  x[10] = x[9] + (-32);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9]) + 16), &t, 16); }
  x[9] = x[10];
  if ((!fz && fn == fv)) goto L_5a4aac;
L_5a4ac8:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 1); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (256))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (6))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (312))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (200))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (316))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2168))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2170))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (14))), &t, 2); }
L_5a4b28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[1] = sp + (72);
  x[2] = sp + (68);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (420))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2195))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (421))), 1); x[19] = (uint64_t)t; }
  x[3] = sp + (64);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x4ULL);
  x[4] = sp + (60);
  x[21] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x70000ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (18))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5a4b9c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = 0ULL;
  if (!fz) goto L_5a4bcc;
  x[9] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)(0x4ULL);
  goto L_5a4ba4;
L_5a4b9c:;
  x[8] = 0xfffffffffffffffcULL;
  x[9] = (uint32_t)(0x7ULL);
L_5a4ba4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (20))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (x[10] << 3);
  x[8] = x[9] + (x[8] << 3);
  x[20] = x[8] + (128);
L_5a4bcc:;
  if ((uint32_t)x[23] == 0) goto L_5a4e1c;
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[19]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x600ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x700ULL);
  x[27] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0ULL);
  x[28] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  x[19] = (uint32_t)(0xeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5a4c1c;
L_5a4c04:;
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[25] + (32);
  if (fz) goto L_5a4e20;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5a4c04;
L_5a4c1c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 8); x[21] = (uint64_t)t; }
  x[3] = sp + (84);
  x[4] = sp + (80);
  x[5] = sp + (76);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5a4c98;
  if ((uint32_t)x[8] != 0) goto L_5a4c64;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (14))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (16))), &t, 2); }
L_5a4c64:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (10))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5a4ce4;
L_5a4c6c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  goto L_5a4d00;
L_5a4c98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2c0ULL);
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  x[9] = (uint32_t)((uint32_t)x[9] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 4));
  x[9] = (uint32_t)((uint32_t)x[9] << 4);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (10))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5a4c6c;
L_5a4ce4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
  x[8] = (uint32_t)(0xfbffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
L_5a4d00:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  if ((uint32_t)x[26] == 0) goto L_5a4e04;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (35))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (36))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (37))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (38))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[8]);
  x[11] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[11] / (uint32_t)x[12]) : 0);
  x[13] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[13] / (uint32_t)x[12]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[8] / (uint32_t)x[12]) : 0);
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[23] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[14] = (uint64_t)t; }
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (40))), &t, 4); }
  x[21] = x[21] + (20);
  x[22] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[14]);
  x[24] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  goto L_5a4dc8;
L_5a4d88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[3] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[0] = x[20];
  x[4] = (uint32_t)((uint32_t)x[24]);
L_5a4da4:;
  x[5] = x[21];
  x[7] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_5a4db0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[19] : (uint64_t)(x[28]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[26] = (uint64_t)r; }
  x[26] = (uint32_t)x[26];
  x[21] = x[21] + x[8];
  if (fz) goto L_5a4df8;
L_5a4dc8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5a4d88;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_5a4db0;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[3] = (uint64_t)t; }
  x[0] = x[20];
  x[4] = (uint32_t)((uint32_t)x[22]);
  goto L_5a4da4;
L_5a4df8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[24] = (uint64_t)t; }
L_5a4e04:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1))), &t, 1); }
  if (!fz) goto L_5a4c04;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[25]), &t, 1); }
  goto L_5a4c04;
L_5a4e1c:;
  x[24] = (uint32_t)(0ULL);
L_5a4e20:;
  if ((uint32_t)x[24] != 0) goto L_5a4e5c;
  { int8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_5a4e5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (72))), &t, 8); }
L_5a4e5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a4e90;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_5a4e90:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5a4040(0x5a4040UL, (void *)&asm_5a4040);
