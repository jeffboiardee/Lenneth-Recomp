#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp10MessageOutEP14windowdata_taghihi @ 0x402308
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

static lift_x01 asm_402308(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-224);
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  x[29] = sp + (208);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[2]);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[3]);
  x[9] = x[9] + ((uint64_t)(uint8_t)(uint32_t)x[2] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[23] = (uint32_t)((uint32_t)x[1]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  x[19] = (uint32_t)((uint32_t)x[4]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] + (16));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[2] = (u128)(uint64_t)(0x41800000ULL);
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[22]);
  x[6] = (uint32_t)((uint32_t)x[21]);
  x[7] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b8c54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])); x[0] = r_.a; x[1] = r_.b; }  // _Z11drawMessagefffihhihihi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[24] = x[0];
  if ((uint32_t)x[19] == 0) goto L_4023d4;
  x[8] = (uint32_t)(0ULL);
  x[9] = 0ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (1))), &t, 1); }
  goto L_4023dc;
L_4023d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
L_4023dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[26] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[25] = (uint64_t)t; }
  x[0] = sp + (32);
  x[9] = x[10] + (x[9] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[27] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb5c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccessC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1518UL)), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb658UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess8setTableEPK12MessageTable
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x11bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_402434;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x22cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_402448;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x902301UL);
  goto L_40243c;
L_402434:;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x90233aUL);
L_40243c:;
  x[0] = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb81cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess16setCurrentPtrTopEPKh
  goto L_402454;
L_402448:;
  x[0] = sp + (32);
  x[1] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb8ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess17setCurrentByMsgIdEj
L_402454:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x64ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[28] + (2));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  if ((uint32_t)x[22] == 0) goto L_402494;
  x[8] = (uint32_t)(0x66ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (11))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (10))), &t, 1); }
  goto L_4024d4;
L_402494:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (369))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (368))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (370))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[9] = (uint32_t)((uint32_t)x[9] + (64));
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)((uint32_t)x[10] + (16384));
  x[8] = (uint32_t)((uint32_t)x[8] + (4194304));
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[9] = (uint32_t)(0x64000000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 4); }
L_4024d4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4f000000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  x[0] = sp + (32);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (12))), &t, 4); }
  v[11] = lift_fbits((fz) ? lift_f32(v[0]) : lift_f32(v[1]));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (28))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb9f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess5getChEv
  if ((uint32_t)x[0] == 0) goto L_402680;
  x[25] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[27]);
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[22] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0x1ULL);
  x[28] = (uint32_t)(0x4001ULL);
  v[8] = (u128)(uint64_t)(0x3f800000ULL);
  v[9] = (u128)(uint64_t)(0x41400000ULL);
  v[10] = (u128)(uint64_t)(0x41600000ULL);
  v[12] = v[11];
  x[26] = (uint32_t)((uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[21] >> 24);
  if ((uint32_t)x[8] == 0) goto L_402594;
  goto L_402570;
L_40253c:;
  x[26] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[24]));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((!fz) ? 1ULL : 0ULL);
L_402554:;
  x[0] = sp + (32);
  x[22] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb9f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess5getChEv
  x[21] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[0] == 0) goto L_402684;
  x[8] = (uint32_t)((uint32_t)x[21] >> 24);
  if ((uint32_t)x[8] == 0) goto L_402594;
L_402570:;
  x[21] = (uint32_t)((uint32_t)x[21] & 0xffffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_40262c;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x4000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_402594;
  if ((((uint32_t)x[27] >> 0) & 1) == 0) goto L_402650;
  x[21] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0x1ULL);
  goto L_402554;
L_402594:;
  x[0] = sp + (32);
  x[3] = sp + (28);
  x[1] = (uint32_t)((uint32_t)x[21]);
  v[0] = v[8];
  v[1] = v[8];
  v[2] = v[9];
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x3fc1fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])));  // _ZN13MessageAccess11getChWidthFEjfffjPf (float result)
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[22] = (uint32_t)((uint32_t)x[8] + (2));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[22]));
  v[12] = lift_fbits((lift_f32(v[12]) - lift_f32(v[0])));
  { double a = lift_f32(v[12]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_4025e0;
  x[27] = (uint32_t)(0ULL);
  if ((uint32_t)x[19] != 0) goto L_40253c;
  goto L_40260c;
L_4025e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] << 2;
  x[23] = (uint32_t)((uint32_t)x[23] + (16));
  v[12] = lift_fbits((lift_f32(v[11]) - lift_f32(v[0])));
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[27] = (uint32_t)(0x1ULL);
  x[26] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  if ((uint32_t)x[19] != 0) goto L_40253c;
L_40260c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[26]));
  v[2] = v[10];
  x[0] = (uint32_t)((uint32_t)x[21]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[23]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b2f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager13addCharVpProgEfffj
  goto L_40253c;
L_40262c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[22]);
  x[9] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b28UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  goto L_402554;
L_402650:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] << 2;
  x[27] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[23] = (uint32_t)((uint32_t)x[23] + (16));
  v[12] = v[11];
  x[26] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  goto L_402554;
L_402680:;
  x[24] = (uint32_t)(0ULL);
L_402684:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4026d4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  x[0] = (uint32_t)((uint32_t)x[24] + (1048576));
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); v[12] = (u128)t; }
  sp = sp + (224);
  return lift_x01{x[0], x[1]};
L_4026d4:;
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
int Camp_MessageOut(windowdata_tag *param_1,uchar param_2,int param_3,uchar param_4,int param_5)
{
  return (int)asm_402308((uint64_t)(uintptr_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)param_4, (uint64_t)param_5, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_402308(0x402308UL, (void *)&asm_402308);
