#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18StealMagic_ControlP10StealMagic @ 0x534b30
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

static lift_x01 asm_534b30(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (52))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (44))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_534d68;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[21] = (uint64_t)t; }
  x[10] = 0x534b9cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914397UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914397UL);
  switch (x[10]) { case 0x534b9cULL: goto L_534b9c; case 0x534bb8ULL: goto L_534bb8; case 0x534d00ULL: goto L_534d00; case 0x534d44ULL: goto L_534d44; default: abort(); }  // jump table
L_534b9c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (56))), &t, 2); }
  if (fz) goto L_534f30;
  x[21] = (uint32_t)(0ULL);
  goto L_534e1c;
L_534bb8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (54))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[8] >> 25) & 0x3fULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (40))), &t, 2); }
  if ((fz || fn != fv)) goto L_534cbc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0xc0ULL);
  x[10] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0x28ULL);
  x[4] = (uint32_t)(0x19ULL);
  x[5] = (uint32_t)(0x4ULL);
  x[6] = (uint32_t)(0x14ULL);
  x[7] = (uint32_t)(0x18ULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  x[22] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MildCircleObjP11CHAR_ACTIONiiiissshhhh
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (56))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (40))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2020))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x851fULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2016))), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2020))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2016))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x515fb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_UpDownDmeP11CHAR_ACTIONii
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x503ed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Particle1P11CHAR_ACTION
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[1] = (uint32_t)(0x400ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_CloseUpChr2PK11CHAR_ACTIONi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 2); x[8] = (uint64_t)t; }
L_534cbc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (46))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (50))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[13] = (uint32_t)x[13];
  x[21] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[8] << 16);
  if ((fz || fn != fv)) goto L_534d74;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[13]);
  goto L_534d80;
L_534d00:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (56))), &t, 2); }
  if (!fz) goto L_534e1c;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffbffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  goto L_534e1c;
L_534d44:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 2); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (56))), &t, 2); }
  if (!fz) goto L_534e1c;
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  goto L_534e2c;
L_534d68:;
  x[21] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  goto L_534e20;
L_534d74:;
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[10]);
L_534d80:;
  x[11] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[12]) : 0);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (52))), 2); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffffULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (76))), 1); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14] * (uint32_t)x[9]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (62))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (70))), 2); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (77))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (58))), 4); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (64))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (72))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (75))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (60))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (54))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (70))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (66))), 2); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (76))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (74))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[10] >> 16));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (68))), &t, 2); }
  x[14] = (uint32_t)(0x380ULL);
  x[8] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x380ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (75))), &t, 1); }
  x[11] = (uint32_t)(0x28ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (66))), &t, 2); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[14]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (58))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (54))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (74))), &t, 1); }
L_534e1c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 2); x[8] = (uint64_t)t; }
L_534e20:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_534f80;
L_534e2c:;
  x[25] = x[20] + (74);
  x[26] = x[20] + (66);
  x[24] = (uint32_t)(0xcccdULL);
  x[27] = (uint32_t)(0x140ULL);
  x[28] = (uint32_t)(0x230ULL);
  x[23] = (uint32_t)(0x200ULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0xcccc0000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xb0febcUL);
  if ((uint32_t)x[8] != 0) goto L_534e78;
L_534e58:;
  x[27] = (uint32_t)((uint32_t)x[27] + (-64));
  x[28] = (uint32_t)((uint32_t)x[28] + (-112));
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x80ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  x[25] = x[25] + (1);
  x[26] = x[26] + (2);
  if (fz) goto L_534f80;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_534e58;
L_534e78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (-8))), 2); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[3] = sp + (52);
  x[4] = sp + (48);
  x[5] = sp + (44);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[8] = x[8] + (x[9] << 3);
  x[22] = x[8] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[23] + (128));
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[28] * (uint64_t)(uint32_t)(uint32_t)x[24]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[24]);
  x[10] = x[10] >> 34;
  x[8] = x[8] >> 34;
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[11] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[27] * (uint64_t)(uint32_t)(uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[24]);
  x[11] = x[11] >> 34;
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[24]);
  x[10] = x[10] >> 32;
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[6] = (x[8] >> 37) & 0xffULL;
  x[8] = (uint32_t)((uint32_t)x[10] >> 5);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (48))), 2); x[2] = (uint64_t)t; }
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (52))), 2); x[1] = (uint64_t)t; }
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[24]);
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] >> 5);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[3] = (uint32_t)(0x400ULL);
  x[0] = x[22];
  x[4] = (uint32_t)(0ULL);
  x[5] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  goto L_534e58;
L_534f30:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0xc0ULL);
  x[10] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0x28ULL);
  x[4] = (uint32_t)(0x1eULL);
  x[5] = (uint32_t)(0x1eULL);
  x[6] = (uint32_t)(0x4ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[21];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  x[19] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MildCircleObjP11CHAR_ACTIONiiiissshhhh
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (56))), &t, 2); }
L_534f80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_534fb4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_534fb4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_534b30(0x534b30UL, (void *)&asm_534b30);
