#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp18ItemExplanationOutEsii @ 0x43092c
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

static lift_x01 asm_43092c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[25] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  x[19] = (uint32_t)((uint32_t)x[2]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  x[8] = (uint32_t)(0x3aULL);
  x[20] = (uint32_t)((uint32_t)x[1]);
  x[22] = (uint32_t)((uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (1))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[1] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[25] + (2000));
  x[28] = (uint32_t)(0xffffULL);
  x[0] = sp;
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[23] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[22];
  x[21] = x[8] + (-1);
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[8] = x[23] + (x[21] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (31))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x20ULL);
  x[0] = sp;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (48));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x404e1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17SystemCharOutMainP14windowdata_tag
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[27] = (uint64_t)t; }
  if ((uint32_t)x[19] == 0) goto L_430a54;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)(0x19c8ULL);
  x[0] = sp;
  x[1] = (uint32_t)(0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (40));
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[21]);
  x[0] = sp;
  x[1] = (uint32_t)(0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (72));
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  goto L_430af4;
L_430a54:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[24] + (70));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[24] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1a8eULL);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[2] = (uint32_t)(0x5ULL);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a90ULL);
  x[0] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[9]);
  x[1] = x[24];
  x[8] = (uint32_t)((uint32_t)x[8] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[2] = (uint32_t)(0x5ULL);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[1] = x[24];
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[0] = (uint32_t)(0x1a8fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[2] = (uint32_t)(0x5ULL);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_430bfc;
L_430af4:;
  x[8] = (uint32_t)((uint32_t)x[20] + (16));
  x[9] = (uint32_t)(0x20ULL);
  x[10] = (uint32_t)(0x1c0ffffULL);
  x[11] = (uint32_t)((uint32_t)x[25] + (3000));
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  x[8] = (uint32_t)((uint32_t)x[0] >> 16);
  x[22] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  if ((uint32_t)x[19] != 0) goto L_430b64;
L_430b3c:;
  x[8] = (uint32_t)(0x1b0ULL);
  x[9] = (uint32_t)((uint32_t)x[20] + (-4));
  x[10] = (uint32_t)(0x9ULL);
  x[11] = (uint32_t)(0x1ULL);
  x[0] = sp;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x404e1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17SystemCharOutMainP14windowdata_tag
L_430b64:;
  x[8] = (uint32_t)(0x18ULL);
  x[9] = (uint32_t)(0x1d0ULL);
  x[0] = sp;
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((sp + (18))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40543cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17ExplanationBoxOutP14windowdata_tag
  if ((uint32_t)x[19] != 0) goto L_430bcc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1294))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_430bcc;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x200000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[27]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_430bcc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4310a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_430bfc:;
  x[8] = x[23] + (x[21] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1fULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_430d1c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_430d58;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1eULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4310a0;
  x[28] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((uint32_t)x[20] + (19));
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)(0x199ULL);
  x[1] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[1] = x[23];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[8] + (140));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[24] = (uint64_t)t; }
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x413a34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14GetArmorDefendsPK12ITEMINITDATA
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  x[0] = sp;
  x[1] = x[23];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x19aULL);
  x[1] = x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[1] = x[23];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = x[24];
  x[8] = (uint32_t)((uint32_t)x[8] + (140));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x413a44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetArmorDefendTrustsPK12ITEMINITDATA
  x[2] = x[25];
  x[3] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  x[0] = sp;
  x[1] = x[23];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  x[8] = (uint32_t)(0xe4ULL);
  x[9] = (uint32_t)((uint32_t)x[20] + (18));
  x[0] = sp;
  x[1] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4307ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17CampItemExpAtrOutEP14windowdata_tagi
  x[22] = (uint32_t)(0x28ULL);
  goto L_430b3c;
L_430d1c:;
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_43103c;
L_430d20:;
  x[22] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((uint32_t)x[20] + (19));
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1a9ULL);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  goto L_430b3c;
L_430d58:;
  x[9] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((uint32_t)x[20] + (19));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[24] = (uint64_t)t; }
  x[0] = (uint32_t)(0x190ULL);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[1] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[1] = x[23];
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (12));
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4139c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15GetWeaponAttacksPK12ITEMINITDATA
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  x[0] = sp;
  x[1] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  x[28] = (uint32_t)(0x9cULL);
  x[0] = (uint32_t)(0x191ULL);
  x[1] = x[24];
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[1] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = x[23];
  x[8] = (uint32_t)((uint32_t)x[8] + (120));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4139d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17GetWpnAttackTrustsPK12ITEMINITDATA
  x[2] = x[25];
  x[3] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  x[0] = sp;
  x[1] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x192ULL);
  x[1] = x[24];
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[1] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = x[23];
  x[8] = (uint32_t)((uint32_t)x[8] + (120));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x413a04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14GetWpnHitTrustsPK12ITEMINITDATA
  x[2] = x[25];
  x[3] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  x[0] = sp;
  x[1] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  x[8] = (uint32_t)(0x14cULL);
  x[9] = (uint32_t)((uint32_t)x[20] + (18));
  x[0] = sp;
  x[1] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4307ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17CampItemExpAtrOutEP14windowdata_tagi
  x[8] = (uint32_t)(0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[20] + (29));
  x[3] = (uint32_t)(0x1ULL);
  x[22] = x[23] + (x[21] << 5);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x902a90UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  x[0] = sp;
  x[2] = (uint32_t)(0x7ULL);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x902a94UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22] + (28)), 1); x[8] = (uint64_t)t; }
  x[22] = x[22] + (28);
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_430f0c;
  x[8] = (uint32_t)(0x26ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
L_430f0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[21] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  x[3] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x902a90UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  x[0] = sp;
  x[2] = (uint32_t)(0x7ULL);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x902a94UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_430f90;
  x[8] = (uint32_t)(0x26ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
L_430f90:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[21] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  x[3] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x902a90UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  x[0] = sp;
  x[2] = (uint32_t)(0x7ULL);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x902a94UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4310acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4310ac
  { int8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_431014;
  x[8] = (uint32_t)(0x26ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
L_431014:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(0x28ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  goto L_430b3c;
L_43103c:;
  x[8] = x[23] + (x[21] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_431078;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_431078;
  x[8] = x[23] + (x[21] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_431078;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (15))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_431078;
  x[8] = x[23] + (x[21] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_431078;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (17))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_430d20;
L_431078:;
  x[8] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)((uint32_t)x[20] + (18));
  x[0] = sp;
  x[1] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4307ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17CampItemExpAtrOutEP14windowdata_tagi
  x[22] = (uint32_t)(0x22ULL);
  goto L_430b3c;
L_4310a0:;
  x[22] = (uint32_t)(0x28ULL);
  goto L_430b3c;
L_4310a8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_43092c(0x43092cUL, (void *)&asm_43092c);
