#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18Draw_Dancing_SwordP12DancingSword @ 0x5331b4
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

static lift_x01 asm_5331b4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[26] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_533208;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
L_533208:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2653))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[29] + (-92))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[29] + (-96))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[29] + (-100))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_533a30;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (64))), &t, 8); }
  x[22] = 0ULL;
  x[23] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0x2aULL);
  x[19] = x[26];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (100))), &t, 4); }
  goto L_533264;
L_533244:;
  x[21] = (uint32_t)(0x2aULL);
  if ((uint32_t)x[27] == 0) goto L_5333dc;
L_53324c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[23] = (uint64_t)t; }
L_533250:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[22] = x[22] + (1);
  x[19] = x[19] + (42);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_533a28;
L_533264:;
  x[28] = x[26] + x[22] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (50)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (50);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_533250;
  x[9] = x[26] + x[22] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (51)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (51);
  x[11] = x[28] + (-18);
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (112))), &t, 8); }
  if ((uint32_t)x[10] == 0) goto L_5332fc;
  x[8] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  if (!fz) goto L_533250;
  x[9] = x[26] + x[22] * x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (34))), 2); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)(0xcULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)(0x80ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  x[8] = (uint32_t)(0x60ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  x[4] = (uint32_t)(0x8ULL);
  x[5] = (uint32_t)(0x18ULL);
  x[6] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)(0x40ULL);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  goto L_533250;
L_5332fc:;
  x[10] = x[26] + x[22] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (46)), 1); x[9] = (uint64_t)t; }
  x[10] = x[10] + (46);
  if ((uint32_t)x[9] == 0) goto L_533358;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 1); }
  if (!fz) goto L_533324;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
L_533324:;
  x[10] = x[26] + x[22] * x[21];
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (38))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xcccdULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 7);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[9] = x[9] >> 36;
  x[12] = (uint32_t)(0x80ULL);
  x[24] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (38))), &t, 2); }
  goto L_533438;
L_533358:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_533434;
  x[8] = x[26] + x[22] * x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8] + (38)), 2); x[9] = (uint64_t)t; }
  x[8] = x[8] + (38);
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  if ((!fz && fn == fv)) goto L_5333e8;
  x[9] = (uint32_t)(0x30ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 8); x[8] = (uint64_t)t; }
  x[10] = x[26] + x[22] * x[21];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10] + (40)), &t, 2); }
  x[10] = x[10] + (40);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914462UL) + (x[22] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  if ((fz || fn != fv)) goto L_533400;
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_5333f4;
  if ((uint32_t)x[11] == 0) goto L_533400;
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[8]);
  goto L_5333f8;
L_5333dc:;
  x[8] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
  goto L_53324c;
L_5333e8:;
  x[24] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)(0x1ULL);
  goto L_533438;
L_5333f4:;
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[12]);
L_5333f8:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
L_533400:;
  x[20] = x[26] + x[22] * x[21];
  x[10] = (uint32_t)(0xaULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (-10));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[0] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[1] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (42))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (44))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
L_533434:;
  x[24] = (uint32_t)(0x80ULL);
L_533438:;
  x[25] = x[26] + x[22] * x[21];
  { int16_t t = 0; memcpy(&t, (const void *)(x[25] + (34)), 2); x[27] = (uint32_t)(int32_t)t; }
  x[25] = x[25] + (34);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[25];
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9] + (4)), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + (4);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25] + (2)), 2); x[11] = (uint64_t)t; }
  x[25] = x[25] + (2);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[25]), &t, 2); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (80))), &t, 8); }
  if (fz) goto L_53364c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (88))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[13] = (uint32_t)(int32_t)t; }
  if (fz) goto L_533518;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (96))), &t, 4); }
  if (!fz) goto L_53369c;
  x[8] = x[26] + x[22] * x[21];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53369c;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 2); }
  x[8] = (uint32_t)(0x3ULL);
  x[20] = x[26] + x[22] * x[21];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[9]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
  x[8] = (uint32_t)(0xaULL);
  x[0] = (uint32_t)(0x6dULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)((uint32_t)x[13]);
  x[2] = (uint32_t)((uint32_t)x[27]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (47))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[8] = 0x201ULL;
  x[8] = (x[8] & ~0xffff0000ULL) | 0x4030000ULL;
  x[8] = (x[8] & ~0xffff00000000ULL) | 0x60500000000ULL;
  x[8] = (x[8] & ~0xffff000000000000ULL) | 0x807000000000000ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (53))), &t, 8); }
  x[8] = 0x4844ULL;
  x[8] = (x[8] & ~0xffff0000ULL) | 0x504c0000ULL;
  x[8] = (x[8] & ~0xffff00000000ULL) | 0x585400000000ULL;
  x[8] = (x[8] & ~0xffff000000000000ULL) | 0x605c000000000000ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (63))), &t, 8); }
  x[8] = (uint32_t)(0x4009ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (61))), &t, 2); }
  x[8] = (uint32_t)(0x64ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (52))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (71))), &t, 1); }
  goto L_53369c;
L_533518:;
  x[9] = x[26] + x[22] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (47))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (47))), &t, 1); }
  if (!fz) goto L_53353c;
  x[9] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[28]), &t, 1); }
L_53353c:;
  x[20] = x[26] + x[22] * x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (429))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  x[12] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[27]);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 32;
  x[11] = x[11] >> 63;
  x[11] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[12] >> 2));
  x[12] = x[8] >> 32;
  x[8] = x[8] >> 63;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[12] >> 2));
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (49)), 1); x[12] = (uint64_t)t; }
  x[20] = x[20] + (49);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[13] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[27] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[27]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (96))), &t, 4); }
  if ((uint32_t)x[12] == 0) goto L_53369c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 8); x[4] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[13]);
  x[3] = (uint32_t)((uint32_t)x[27]);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[8] = (uint64_t)t; }
  x[5] = (uint32_t)(0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_53369c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[27]);
  x[5] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (428))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (455))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x67ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (454))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4020ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fe0cUL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 8), 8); x[1] = (uint64_t)t; }
  x[4] = (uint64_t)&LIFT_DATA_AT(0xb0fe08UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x67ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  goto L_53369c;
L_53364c:;
  x[9] = x[26] + x[22] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (48))), &t, 1); }
  if (!fz) goto L_533670;
  x[9] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[28]), &t, 1); }
L_533670:;
  x[9] = x[26] + x[22] * x[21];
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (42))), 2); x[27] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[9] = (uint32_t)(0x8889ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x88880000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[8] = x[8] >> 36;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (96))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
L_53369c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  x[25] = x[8] + (168);
  if ((fc && !fz)) goto L_533828;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (118))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-100);
  x[1] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[20] = x[26] + x[22] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[23]);
  x[9] = (uint32_t)((uint32_t)x[8] << 7);
  x[9] = x[9] & 0xf80ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (72))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[9] >> 25) & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 54));
  x[9] = (uint32_t)((uint32_t)x[8] + (64));
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] + (65));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] << 5);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[7] = (uint32_t)(((uint32_t)x[8] >> 1) & 0xffULL);
  x[23] = (uint32_t)((uint32_t)x[27]);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[10] >> 7);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  x[8] = (uint32_t)(0x8ULL);
  x[3] = (uint32_t)(0x500ULL);
  x[6] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[25];
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0xb0fdfaUL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fdfeUL)), &t, 1); }
  x[27] = (uint64_t)&LIFT_DATA_AT(0xb0fdfaUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (73))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  x[3] = (uint32_t)(0x500ULL);
  x[9] = (uint32_t)((uint32_t)x[8] << 7);
  x[9] = x[9] & 0xf80ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (73))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[9] >> 25) & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 54));
  x[11] = (uint32_t)((uint32_t)x[8] + (64));
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] + (65));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] << 5);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  x[7] = (uint32_t)(((uint32_t)x[8] >> 1) & 0xffULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xff0000ULL) | (((uint32_t)x[10] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[9] >> 7);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  x[8] = (uint32_t)(0x1cULL);
  x[6] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[25];
  x[4] = (uint32_t)(0ULL);
  x[5] = x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (100))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (4))), &t, 1); }
  x[27] = (uint32_t)((uint32_t)x[23]);
  x[23] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5339a8;
L_533828:;
  x[8] = x[26] + x[22] * x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((sp + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((sp + (72))) + 4), &t, 4); }
  x[20] = 0ULL;
  x[27] = (uint32_t)(0ULL);
  x[23] = x[8] + (40);
  x[21] = x[8] + (42);
  goto L_533858;
L_533844:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (52))), &t, 1); }
L_53384c:;
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_533994;
L_533858:;
  x[24] = x[19] + x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (52))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_533844;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (62))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53384c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 8), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0x6667ULL);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x66660000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (118))), 2); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[20]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[8] >> 63;
  x[8] = x[8] >> 34;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[12] = x[10] >> 63;
  x[10] = x[10] >> 34;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  x[0] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[3] = x[29] + (-92);
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-100);
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (62))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[20] & 0x1ULL);
  x[10] = (uint32_t)(0x14ULL);
  x[11] = (uint32_t)(0ULL | 0x8ULL);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fdfeUL)), &t, 1); }
  x[9] = (uint32_t)(0x58ULL);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[10] = (uint32_t)(0xb0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((uint32_t)x[10] >> 7) & 0xffULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[8] + (127));
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (62))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)((uint32_t)x[8] & 0xff00ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffULL) | (((uint32_t)x[9] >> 7) & 0xffULL));
  x[8] = (uint32_t)((uint32_t)x[10] >> 7);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 2));
  x[9] = (uint32_t)(0x680ULL);
  x[3] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[6] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[25];
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0xb0fdfaUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (62))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if (!fc) goto L_53384c;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (62))), &t, 1); }
  goto L_53384c;
L_533994:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_533244;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 4); x[27] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 4), 4); x[23] = (uint64_t)t; }
  x[21] = (uint32_t)(0x2aULL);
L_5339a8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (118))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-100);
  x[1] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[8];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  x[8] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fdecUL)), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[7] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[4] = (uint32_t)(0x400ULL);
  x[6] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[25];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0xb0fdecUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_533250;
L_533a28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[21] = (uint64_t)t; }
  if ((uint32_t)x[23] != 0) goto L_533a38;
L_533a30:;
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_533a38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_533a68;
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
L_533a68:;
  abort();
  x[19] = x[0];
  x[0] = x[20];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5331b4(0x5331b4UL, (void *)&asm_5331b4);
