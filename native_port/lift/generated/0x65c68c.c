#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x55c68c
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

static lift_x01 asm_55c68c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[28] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_55cc70;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[20] = (uint64_t)t; }
  x[10] = 0x55c6f0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915110UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915110UL);
  switch (x[10]) { case 0x55c6f0ULL: goto L_55c6f0; case 0x55c99cULL: goto L_55c99c; case 0x55c9c8ULL: goto L_55c9c8; case 0x55c9fcULL: goto L_55c9fc; default: abort(); }  // jump table
L_55c6f0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)(0x1ULL);
  x[23] = (uint32_t)(0x318ULL);
  x[8] = (uint32_t)(0x68ULL);
  x[9] = (uint32_t)(0x78ULL);
  x[26] = (uint32_t)(0x80ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x70ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x28ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)(sp), &t, 1); }
  x[24] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[27] = (uint32_t)(0xb0ULL);
  x[3] = (uint32_t)(0x50ULL);
  x[4] = (uint32_t)(0x28ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x6eULL);
  x[7] = (uint32_t)(0x28ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[3] = (uint32_t)(0x50ULL);
  x[4] = (uint32_t)(0x78ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x6eULL);
  x[7] = (uint32_t)(0x28ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[8] = (uint32_t)(0x4ULL);
  x[26] = (uint32_t)(0x1cULL);
  x[6] = (uint32_t)(0x10ULL);
  x[7] = (uint32_t)(0xaULL);
  x[0] = x[20];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9151a2UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9151bcUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  x[8] = (uint32_t)(0xa0ULL);
  x[9] = (uint32_t)(0xc0ULL);
  x[3] = (uint32_t)(0x10ULL);
  x[4] = (uint32_t)(0x30ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x6eULL);
  x[7] = (uint32_t)(0x2dULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[8] = (uint32_t)(0x41ULL);
  x[27] = (uint32_t)(0x400ULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x12ULL);
  x[0] = x[20];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9151ccUL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9151c4UL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[23] = (uint64_t)&LIFT_DATA_AT(0x9151ccUL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x9151c4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x4bULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x12ULL);
  x[0] = x[20];
  x[1] = x[23];
  x[2] = x[24];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x55ULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x12ULL);
  x[0] = x[20];
  x[1] = x[23];
  x[2] = x[24];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x5fULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[1] = x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x12ULL);
  x[0] = x[20];
  x[2] = x[24];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (24))), &t, 1); }
  goto L_55cd50;
L_55c99c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (7));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x92ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (30))), &t, 2); }
  if ((fn != fv)) goto L_55cd5c;
  x[8] = (uint32_t)(0x91ULL);
  x[9] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 1); }
  goto L_55cd5c;
L_55c9c8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (30))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (28))), &t, 2); }
  if ((!fz && fn == fv)) goto L_55cd5c;
  x[8] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (24))), &t, 1); }
  goto L_55cf20;
L_55c9fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (25))), &t, 1); }
  if (!fc) goto L_55cf20;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[28] = (uint64_t)t; }
  x[23] = 0ULL;
  x[8] = (uint32_t)(0x2ULL);
  x[27] = (uint32_t)(0xfffffffffffffffaULL);
  x[24] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  x[25] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (72))) + 4), &t, 4); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x915228UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] != 0) goto L_55ca68;
L_55ca50:;
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (4);
  if (fz) goto L_55cc9c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55ca50;
L_55ca68:;
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x55cf54ULL); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x41cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (60))), &t, 2); }
  x[8] = (uint32_t)(0x7ULL);
  x[26] = x[0];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (62))), &t, 1); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x3b8ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[9] = x[0] + (896);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[26] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[26] + (16))) + 8), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (896))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[9] = x[23] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915258UL) + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (898))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x160ULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[10] + (255));
  x[8] = (uint32_t)(-((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (900))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (902))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915240UL) + (x[9] << 0))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] << 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (904))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (908))), &t, 2); }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (906))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (910))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (912))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (914))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (916))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] << 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (918))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (922))), &t, 2); }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (920))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (924))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (926))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (928))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (930))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] << 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (932))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (936))), &t, 2); }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (934))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (938))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (940))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (942))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (944))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] << 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (946))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (61))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (950))), &t, 2); }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (948))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[10] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (56))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (58))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x32ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x1ULL) | (((uint32_t)x[23] >> 0) & 0x1ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (64))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (65))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (11))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[23] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] + (120));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (66))), &t, 1); }
  x[8] = 0xc8ULL;
  x[8] = (x[8] & ~0xffff00000000ULL) | 0xfc0000000000ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (10))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (40))), &t, 8); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x915240UL);
  goto L_55ca50;
L_55cc70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x24ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (25))), &t, 1); }
  if (!fc) goto L_55cd50;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (2210))), &t, 1); }
  goto L_55cf20;
L_55cc9c:;
  x[0] = (uint32_t)(0xb1ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 4), 4); x[24] = (uint64_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9151e6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  x[0] = (uint32_t)(0x12ULL);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[1] = (uint32_t)(0x5aULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xffULL);
  x[0] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[1] = (uint32_t)(0x50ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b39ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = x[20];
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[8] = x[8] + x[9];
  x[3] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[8] + (2))), &t, 1); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x91520eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[28] = (uint64_t)t; }
L_55cd50:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55cf20;
L_55cd5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  x[5] = sp + (92);
  x[20] = x[8] + (1120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[24] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  x[0] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
  x[21] = (uint32_t)(0xf0ULL);
  x[22] = (uint32_t)(0xd8ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  x[10] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[21]);
  x[23] = (uint32_t)(0xc8ULL);
  x[11] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[8] >> 10);
  x[8] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[25] << 2));
  x[12] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[23]);
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[9] << 4);
  x[10] = (uint32_t)((uint32_t)x[12] + (127));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 3);
  x[14] = (uint32_t)((uint32_t)x[13] + (127));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[9] + (127));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[4] = (uint32_t)(((uint32_t)x[14] >> 3) & 0x1ffffffULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[8] = (uint32_t)((uint32_t)x[13] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[24] = (uint32_t)(0x3ULL);
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] >> 15));
  x[25] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[19] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[26] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[25] >> 1));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[10] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[26]);
  x[9] = (uint32_t)(0xaaabULL);
  x[11] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[22]);
  x[14] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[12] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[23]);
  x[13] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[25] << 2));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[15] = (uint32_t)((uint32_t)x[11] + (127));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[12] + (127));
  x[14] = (uint32_t)((uint32_t)x[13] << 4);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 3);
  x[15] = (uint32_t)((uint32_t)x[14] + (127));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] + (127));
  x[3] = x[8] >> 40;
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[10] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[4] = (uint32_t)(((uint32_t)x[10] >> 3) & 0x1ffffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
L_55cf20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55cf50;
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
L_55cf50:;
  abort();
  sp = sp + (-272);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  x[29] = sp + (256);
  x[9] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915270UL)), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91527aUL)), 16); v[1] = (u128)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (42))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[2] = (uint64_t)t; }
  x[3] = sp + (76);
  x[4] = sp + (72);
  x[5] = sp + (68);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x915270UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 8), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[17] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (798))), 2); x[12] = (uint64_t)(int64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] << 12);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[16]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (5416))), 8); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)(((uint32_t)x[16]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[16]) : 0);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 1); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[15] = (uint64_t)t; }
  x[12] = x[17] + (x[12] << 3);
  x[8] = 0ULL;
  x[11] = sp + (112);
  x[13] = sp + (128);
  x[14] = sp + (16);
  { uint64_t e = (uint32_t)((uint32_t)x[16]); v[0] = lift_vsplat(e, 2); }
  x[16] = (uint32_t)(0xfffULL);
  x[12] = x[12] + (128);
  x[17] = (uint32_t)(0xc0ULL);
  goto L_55d030;
L_55d020:;
  x[5] = (uint32_t)(0ULL);
L_55d024:;
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55d27c;
L_55d030:;
  { uint32_t r = (uint32_t)((uint32_t)x[5]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[11] + (x[8] << 2))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[13] + (x[8] << 3))), &t, 8); }
  if (fz) goto L_55d020;
  x[4] = x[8] << 9;
  x[1] = x[4] + (1024);
  x[2] = x[4] + (2048);
  x[3] = x[4] + (1536);
  x[4] = (uint32_t)((uint32_t)x[4] + (2560));
  x[0] = (uint32_t)(0ULL);
  x[4] = x[4] & 0xe00ULL;
  goto L_55d074;
L_55d060:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 1); x[5] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  x[10] = x[10] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_55d024;
L_55d074:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[5] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[5] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)(x[10]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[6] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[5] + 1));
  x[6] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[5]);
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)(x[10]), &t, 2); }
  if ((((uint32_t)x[6] >> 31) & 1) != 0) goto L_55d060;
  x[5] = x[8] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[5] << 0))), 4); x[6] = (uint64_t)t; }
  x[21] = x[1] << 1;
  x[6] = (uint32_t)((uint32_t)x[6] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[11] + (x[5] << 0))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (61))), 1); x[6] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[5]);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[6] << 32);
  v[2] = lift_vi(2, v[0], v[1], 32, 2);
  v[1] = lift_vi(2, v[2], v[1], 32, 2);
  v[2] = lift_vshift(v[1], 2, 32, 2, 31);  // sshr
  { u128 a_ = v[2], d_ = v[1], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (20 >= 64 ? 0 : e >> 20); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[1] = r_; }  // usra
  v[1] = lift_vshift(v[1], 2, 32, 2, 12);  // sshr
  v[2] = v[1];
  { uint32_t t = (uint32_t)(v[1] >> 0); memcpy((void *)((x[14]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(v[2] >> 0); memcpy((void *)((x[14]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 32); memcpy((void *)((x[14]) + 8), &t, 4); }
  { uint32_t t = (uint32_t)(v[2] >> 32); memcpy((void *)((x[14]) + 12), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[7] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[20] = (uint64_t)t; }
  x[22] = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL));
  x[23] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[5]);
  x[20] = (uint32_t)(-(uint32_t)x[20]);
  x[6] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[7]);
  x[7] = (uint32_t)(((uint32_t)x[20]) ? (uint64_t)((int32_t)(uint32_t)x[23] / (int32_t)(uint32_t)x[20]) : 0);
  x[6] = (uint32_t)(((uint32_t)x[20]) ? (uint64_t)((int32_t)(uint32_t)x[6] / (int32_t)(uint32_t)x[20]) : 0);
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)(((sp + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)(((sp + (96))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)(((sp + (104))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)(((sp + (104))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)(x[9]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[21] << 0))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[20] = x[2] << 1;
  x[5] = (uint32_t)((uint32_t)x[5] + ((uint32_t)x[5] << 2));
  x[5] = (uint32_t)((uint32_t)x[5] << 5);
  x[6] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[6] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)((uint32_t)x[6]));
  x[6] = (uint32_t)((uint32_t)x[6] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[6] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[20] << 0))), 2); x[7] = (uint32_t)(int32_t)t; }
  x[23] = x[4] << 1;
  x[22] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[7]);
  x[6] = (uint32_t)((0 - (uint32_t)x[6] * (uint32_t)x[7]));
  x[7] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)(-(uint32_t)x[22]));
  x[6] = (uint32_t)((uint32_t)x[6] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[6] = (uint64_t)t; }
  x[7] = x[3] << 1;
  x[6] = (uint32_t)(((uint32_t)x[6]) ? (uint64_t)((int32_t)(uint32_t)x[5] / (int32_t)(uint32_t)x[6]) : 0);
  x[6] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[6]);
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (8))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[6] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[7] << 0))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[22]);
  x[24] = (uint32_t)((uint32_t)x[22] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[22]));
  x[22] = (uint32_t)((uint32_t)x[22] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[9] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[23] << 0))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[22]);
  x[6] = (uint32_t)((0 - (uint32_t)x[6] * (uint32_t)x[22]));
  x[22] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[24]);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[22] : (uint64_t)(-(uint32_t)x[24]));
  x[6] = (uint32_t)((uint32_t)x[6] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[6] = (uint64_t)t; }
  x[6] = (uint32_t)(((uint32_t)x[6]) ? (uint64_t)((int32_t)(uint32_t)x[5] / (int32_t)(uint32_t)x[6]) : 0);
  x[6] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[6]);
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[6] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[21] << 0))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[21]);
  x[22] = (uint32_t)((uint32_t)x[21] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[22] : (uint64_t)((uint32_t)x[21]));
  x[21] = (uint32_t)((uint32_t)x[21] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[9] + (18))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[20] << 0))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[20]);
  x[6] = (uint32_t)((0 - (uint32_t)x[6] * (uint32_t)x[20]));
  x[20] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[21]);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)(-(uint32_t)x[21]));
  x[6] = (uint32_t)((uint32_t)x[6] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (20))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[6] = (uint64_t)t; }
  x[6] = (uint32_t)(((uint32_t)x[6]) ? (uint64_t)((int32_t)(uint32_t)x[5] / (int32_t)(uint32_t)x[6]) : 0);
  x[6] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[6]);
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (24))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[6] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[7] << 0))), 2); x[7] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[7]);
  x[20] = (uint32_t)((uint32_t)x[7] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[7]));
  x[7] = (uint32_t)((uint32_t)x[7] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[7]); memcpy((void *)((x[9] + (26))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[23] << 0))), 2); x[7] = (uint32_t)(int32_t)t; }
  x[20] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[7]);
  x[6] = (uint32_t)((0 - (uint32_t)x[6] * (uint32_t)x[7]));
  x[7] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)(-(uint32_t)x[20]));
  x[6] = (uint32_t)((uint32_t)x[6] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (28))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[6] = (uint64_t)t; }
  x[5] = (uint32_t)(((uint32_t)x[6]) ? (uint64_t)((int32_t)(uint32_t)x[5] / (int32_t)(uint32_t)x[6]) : 0);
  x[5] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[5]);
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)((x[9] + (30))), &t, 2); }
  x[9] = x[9] + (32);
  goto L_55d060;
L_55d27c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[9] = (uint64_t)t; }
  x[20] = x[12] + (40);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55d2a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 1); x[11] = (uint64_t)t; }
  goto L_55d2f0;
L_55d2a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[13] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 34);
  x[10] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 34);
  x[12] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
L_55d2f0:;
  x[28] = 0ULL;
  x[24] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[25] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[26] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  x[21] = x[19] + (40);
  x[27] = (uint32_t)(0x40ULL);
  x[23] = sp + (112);
  x[22] = (uint32_t)(0x1400ULL);
L_55d310:;
  x[9] = (uint32_t)((uint32_t)x[27] & 0xffULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x91528aUL) + x[28];
  x[11] = sp + (128);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[28] << 3))), 8); x[3] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[24]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1))), 1); x[27] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 7);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (88))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (80))), &t, 1); }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[26]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (90))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (82))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[24]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (72))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[28] << 2))), 4); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (92))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (84))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[25]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (93))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (85))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[26]);
  x[11] = (uint32_t)((uint32_t)x[11] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[5] = sp + (80);
  x[6] = sp + (32);
  x[0] = x[20];
  x[7] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (89))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (81))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (94))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (86))), &t, 1); }
  x[28] = x[28] + (1);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x504820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z15Draw_RotPolyGT4PmiiPKN8xpLibgte7SVECTOREiPK9GURO_INFOPK8tagRibonS3_i
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55d310;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (11))), &t, 1); }
  if (!fz) goto L_55d3fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
L_55d3fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55d430;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (272);
  return lift_x01{x[0], x[1]};
L_55d430:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_55c68c(0x55c68cUL, (void *)&asm_55c68c);
