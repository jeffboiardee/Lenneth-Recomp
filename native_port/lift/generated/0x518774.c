#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp20ItemUseItemDataSetupEv @ 0x418774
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

static lift_x01 asm_418774(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp + (-48)), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4f70UL)), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0x4c8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac59a0UL)), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0x4c8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac24d8UL)), 8); x[21] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0x4c8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[19] = (uint64_t)t; }
  x[13] = 0ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (42))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[12] = (uint64_t)t; }
  goto L_418810;
L_418804:;
  x[13] = x[13] + (1);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188a8;
L_418810:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[15] = (uint64_t)t; }
  x[14] = x[15] + (x[13] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (1302))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_418804;
  x[14] = 0ULL;
  x[17] = x[15] + (1522);
L_418828:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (x[14] << 1))), 2); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_418844;
  x[14] = x[14] + (1);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x264ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_418828;
  goto L_418804;
L_418844:;
  x[15] = x[15] + (x[14] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (1522))), 2); x[15] = (uint64_t)t; }
  x[15] = x[12] + (x[15] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15] + (-9)), 1); x[16] = (uint64_t)t; }
  x[15] = x[15] + (-9);
  if ((((uint32_t)x[16] >> 0) & 1) != 0) goto L_418864;
  if ((((uint32_t)x[16] >> 2) & 1) != 0) goto L_41887c;
L_41885c:;
  if ((((uint32_t)x[16] >> 1) & 1) == 0) goto L_418804;
  goto L_418894;
L_418864:;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(x[8]), &t, 2); }
  x[8] = x[8] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (10))), &t, 2); }
  if ((((uint32_t)x[16] >> 2) & 1) == 0) goto L_41885c;
L_41887c:;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(x[10]), &t, 2); }
  x[10] = x[10] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[17] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (42))), &t, 2); }
  if ((((uint32_t)x[16] >> 1) & 1) == 0) goto L_418804;
L_418894:;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = x[9] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (26))), &t, 2); }
  goto L_418804;
L_4188a8:;
  x[13] = 0ULL;
  goto L_4188bc;
L_4188b0:;
  x[13] = x[13] + (1);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x264ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_418a28;
L_4188bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[15] = (uint64_t)t; }
  x[14] = x[15] + (x[13] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (1522))), 2); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_4188b0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1302))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_4188dc;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_4188dc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1304))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_4188ec;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_4188ec:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1306))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_4188fc;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_4188fc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1308))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41890c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41890c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1310))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41891c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41891c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1312))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41892c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41892c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1314))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41893c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41893c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1316))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41894c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41894c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1318))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41895c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41895c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1320))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41896c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41896c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1322))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41897c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41897c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1324))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41898c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41898c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1326))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_41899c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_41899c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1328))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_4189ac;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_4189ac:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1330))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_4189bc;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_4189bc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (1332))), 2); x[15] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[15] == 0) goto L_4189cc;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4188b0;
L_4189cc:;
  x[14] = x[12] + (x[14] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14] + (-9)), 1); x[15] = (uint64_t)t; }
  x[14] = x[14] + (-9);
  if ((((uint32_t)x[15] >> 0) & 1) != 0) goto L_4189e4;
  if ((((uint32_t)x[15] >> 2) & 1) != 0) goto L_4189fc;
L_4189dc:;
  if ((((uint32_t)x[15] >> 1) & 1) == 0) goto L_4188b0;
  goto L_418a14;
L_4189e4:;
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[8]), &t, 2); }
  x[8] = x[8] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (10))), &t, 2); }
  if ((((uint32_t)x[15] >> 2) & 1) == 0) goto L_4189dc;
L_4189fc:;
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[10]), &t, 2); }
  x[10] = x[10] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[16] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (42))), &t, 2); }
  if ((((uint32_t)x[15] >> 1) & 1) == 0) goto L_4188b0;
L_418a14:;
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = x[9] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (26))), &t, 2); }
  goto L_4188b0;
L_418a28:;
  x[1] = (uint32_t)(0xaULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x431490UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp23ReviseCursorScrollPointEP15CAMP_SCROLLINFOi
  x[0] = x[19] + (16);
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x431490UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp23ReviseCursorScrollPointEP15CAMP_SCROLLINFOi
  x[0] = x[19] + (32);
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x431490UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp23ReviseCursorScrollPointEP15CAMP_SCROLLINFOi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] << 4));
  x[9] = (uint32_t)(-((uint32_t)x[9] << 4));
  x[10] = (uint32_t)(-((uint32_t)x[10] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_418774(0x418774UL, (void *)&asm_418774);
