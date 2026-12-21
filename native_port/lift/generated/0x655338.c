#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15Draw_DeadEffectPv @ 0x555338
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

static lift_x01 asm_555338(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4000400ULL);
  x[11] = (uint32_t)(0x100000ULL);
  x[12] = (uint32_t)(0x208ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)(0x204ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (306))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[23] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (92))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (308))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (96))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (310))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[14]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (20))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (14))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (420))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (108))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[14] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[9] = (uint64_t)t; }
  x[14] = x[8] + (x[14] << 3);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[11] / (uint32_t)x[8]) : 0);
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (39))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (38))), 1); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[11] + (256));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[24] = (uint64_t)t; }
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (104))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[12] + (1));
  x[12] = x[14] + (136);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (39))), &t, 1); }
  if (!fz) goto L_5556a4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_555688;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (107))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_55555c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (108))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555564;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (109))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_55556c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (110))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555574;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (111))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_55557c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (112))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555584;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (113))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_55558c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (114))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555594;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (115))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_55559c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (116))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (117))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555ac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (118))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555b4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (119))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (120))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (121))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (122))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555d4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (123))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (124))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555e4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (125))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555ec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (126))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5555f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (127))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555600;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (128))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_55560c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (129))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555618;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (130))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555624;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (131))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555630;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (132))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_55563c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (133))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555648;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (134))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555654;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (135))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_555660;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (136))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_55566c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (137))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_555688;
  x[12] = (uint32_t)(0x1fULL);
  goto L_555674;
L_55555c:;
  x[12] = (uint32_t)(0x1ULL);
  goto L_555674;
L_555564:;
  x[12] = (uint32_t)(0x2ULL);
  goto L_555674;
L_55556c:;
  x[12] = (uint32_t)(0x3ULL);
  goto L_555674;
L_555574:;
  x[12] = (uint32_t)(0x4ULL);
  goto L_555674;
L_55557c:;
  x[12] = (uint32_t)(0x5ULL);
  goto L_555674;
L_555584:;
  x[12] = (uint32_t)(0x6ULL);
  goto L_555674;
L_55558c:;
  x[12] = (uint32_t)(0x7ULL);
  goto L_555674;
L_555594:;
  x[12] = (uint32_t)(0x8ULL);
  goto L_555674;
L_55559c:;
  x[12] = (uint32_t)(0x9ULL);
  goto L_555674;
L_5555a4:;
  x[12] = (uint32_t)(0xaULL);
  goto L_555674;
L_5555ac:;
  x[12] = (uint32_t)(0xbULL);
  goto L_555674;
L_5555b4:;
  x[12] = (uint32_t)(0xcULL);
  goto L_555674;
L_5555bc:;
  x[12] = (uint32_t)(0xdULL);
  goto L_555674;
L_5555c4:;
  x[12] = (uint32_t)(0xeULL);
  goto L_555674;
L_5555cc:;
  x[12] = (uint32_t)(0xfULL);
  goto L_555674;
L_5555d4:;
  x[12] = (uint32_t)(0x10ULL);
  goto L_555674;
L_5555dc:;
  x[12] = (uint32_t)(0x11ULL);
  goto L_555674;
L_5555e4:;
  x[12] = (uint32_t)(0x12ULL);
  goto L_555674;
L_5555ec:;
  x[12] = (uint32_t)(0x13ULL);
  goto L_555674;
L_5555f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x14ULL);
  goto L_555674;
L_555600:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x15ULL);
  goto L_555674;
L_55560c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x16ULL);
  goto L_555674;
L_555618:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x17ULL);
  goto L_555674;
L_555624:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x18ULL);
  goto L_555674;
L_555630:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x19ULL);
  goto L_555674;
L_55563c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1aULL);
  goto L_555674;
L_555648:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1bULL);
  goto L_555674;
L_555654:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1cULL);
  goto L_555674;
L_555660:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1dULL);
  goto L_555674;
L_55566c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1eULL);
L_555674:;
  x[13] = x[23];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13] + (42)), 2); x[14] = (uint64_t)t; }
  x[13] = x[13] + (42);
  x[15] = x[23] + (106);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (x[12] << 1))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[15] + (x[12] << 0))), &t, 1); }
L_555688:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (41))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (42))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (39))), &t, 1); }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[23] + (42))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (36))), &t, 2); }
L_5556a4:;
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[21] = 0ULL;
  x[27] = (uint32_t)(0ULL);
  x[12] = x[23] + (42);
  x[13] = x[23] + (106);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  x[8] = x[9] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (76))), &t, 4); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (64))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (x[21] << 1))), 2); x[22] = (uint32_t)(int32_t)t; }
  if (x[21] != 0) goto L_5556fc;
  goto L_55579c;
L_5556d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[12] = (uint64_t)t; }
L_5556e8:;
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_555904;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (x[21] << 1))), 2); x[22] = (uint32_t)(int32_t)t; }
  if (x[21] == 0) goto L_55579c;
L_5556fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[21] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5556e8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (41))), 1); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (x[21] << 0))), &t, 1); }
  if (fz) goto L_5556e8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(uint8_t)(uint32_t)x[8] << 1));
  x[14] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (20))), &t, 2); }
  x[11] = (uint32_t)(((uint32_t)x[10]) ? ((uint32_t)x[8] / (uint32_t)x[10]) : 0);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[11] & 0x1fULL) << 7);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0xfffffULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[10] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)(0x101ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x10000ULL);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 20));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  x[26] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  if ((uint32_t)x[24] != 0) goto L_5557e4;
  goto L_5556e8;
L_55579c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 2); x[19] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5556e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b26ULL);
  x[26] = (uint32_t)(0x8080ULL);
  x[8] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xffff0000ULL) | 0x800000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x4ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (18))), &t, 4); }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  if ((uint32_t)x[24] == 0) goto L_5556e8;
L_5557e4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (100))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[25] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[22]);
  x[27] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[9] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { int8_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_555854;
  goto L_555834;
L_55580c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 0), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 4), 4); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[7] = x[29] + (-104);
  x[1] = (uint32_t)((uint32_t)x[27]);
  x[2] = (uint32_t)((uint32_t)x[28]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5404d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16)); x[0] = r_.a; x[1] = r_.b; }  // _Z23DrawPolyFT4_DynamicPartPmssssiiPK10STAND_TEX2S2_PK11CHAR_ACTIONi
L_555834:;
  x[8] = x[25] + (24);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  x[25] = x[25] + (14);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[25] = (fz) ? (uint64_t)x[25] : (uint64_t)(x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  x[24] = (uint32_t)x[24];
  if (fz) goto L_5556d8;
  { int8_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_555834;
L_555854:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-98))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-94))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-91))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_555834;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fz || fn != fv)) goto L_555834;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  if ((fz || fn != fv)) goto L_555898;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-99))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-99))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[22]);
L_555898:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5558b0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-97))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-91))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
L_5558b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-94))), &t, 2); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[19] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-97))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-91))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_55580c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 0), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 4), 4); x[3] = (uint64_t)t; }
  x[5] = x[29] + (-104);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[1] = (uint32_t)((uint32_t)x[27]);
  x[2] = (uint32_t)((uint32_t)x[28]);
  x[7] = (uint32_t)((uint32_t)x[26]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53fbccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z16DrawPoly_MultiExPmiissPK9STAND_TEXiiiS2_
  goto L_555834;
L_555904:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  x[19] = (uint32_t)(0x1b26ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (92))) + 0), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (92))) + 4), 4); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0xa0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 1); x[8] = (uint64_t)t; }
  x[0] = x[25];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)((uint32_t)x[8] << 4);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x914e18UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x59e6c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_RingTexPmiiPK8tagRibonii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 1); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0xa0ULL);
  x[0] = x[25];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  x[5] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] << 5));
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x914e32UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x59e6c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_RingTexPmiiPK8tagRibonii
  if ((uint32_t)x[27] != 0) goto L_5559c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b48ULL);
  x[0] = x[20];
  x[8] = x[8] + x[9];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (2005))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3d5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_DeadPramP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2512ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  if (!fz) goto L_5559bc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffefULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
L_5559bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2195))), 1); x[1] = (uint64_t)t; }
  x[0] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
L_5559c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5559fc;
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
L_5559fc:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_555338(0x555338UL, (void *)&asm_555338);
