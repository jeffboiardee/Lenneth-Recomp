#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18Set_AnimeSplineTexP11CHAR_ACTIONiiiiiPK19tagAnimeSplineParamiiPK9POSRECT3DPKN8xpLibgte7SVECTORESA_iii @ 0x517358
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

static lift_x01 asm_517358(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-288);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  x[29] = sp + (272);
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[7]);
  x[20] = x[6];
  x[23] = (uint32_t)((uint32_t)x[5]);
  x[22] = (uint32_t)((uint32_t)x[4]);
  x[24] = (uint32_t)((uint32_t)x[3]);
  x[25] = (uint32_t)((uint32_t)x[2]);
  x[26] = (uint32_t)((uint32_t)x[1]);
  x[27] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (-112))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_517420;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (56))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (48))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c10UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x80ULL);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (16))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] & 0xfcULL);
  x[28] = x[0];
  x[8] = 0ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_517428;
  x[11] = x[9] & 0xfcULL;
  x[13] = 0x517414ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913268UL) + (x[11] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = x[13] + (x[14] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x913268UL);
  switch (x[13]) { case 0x517414ULL: goto L_517414; case 0x517418ULL: goto L_517418; case 0x51741cULL: goto L_51741c; case 0x517420ULL: goto L_517420; case 0x51743cULL: goto L_51743c; case 0x517440ULL: goto L_517440; case 0x517444ULL: goto L_517444; case 0x517448ULL: goto L_517448; case 0x517450ULL: goto L_517450; case 0x517454ULL: goto L_517454; case 0x517464ULL: goto L_517464; case 0x517468ULL: goto L_517468; case 0x51746cULL: goto L_51746c; case 0x517470ULL: goto L_517470; case 0x517474ULL: goto L_517474; case 0x517478ULL: goto L_517478; case 0x51747cULL: goto L_51747c; case 0x517480ULL: goto L_517480; case 0x517484ULL: goto L_517484; case 0x51748cULL: goto L_51748c; case 0x517490ULL: goto L_517490; case 0x517494ULL: goto L_517494; case 0x5174b0ULL: goto L_5174b0; case 0x5174d4ULL: goto L_5174d4; case 0x517514ULL: goto L_517514; case 0x51751cULL: goto L_51751c; case 0x5175a4ULL: goto L_5175a4; case 0x5175b4ULL: goto L_5175b4; case 0x517614ULL: goto L_517614; case 0x51762cULL: goto L_51762c; case 0x517634ULL: goto L_517634; case 0x517694ULL: goto L_517694; case 0x5176f4ULL: goto L_5176f4; case 0x5177acULL: goto L_5177ac; case 0x5177b4ULL: goto L_5177b4; case 0x5177b8ULL: goto L_5177b8; case 0x5177bcULL: goto L_5177bc; case 0x5177d4ULL: goto L_5177d4; case 0x5177d8ULL: goto L_5177d8; case 0x5177e0ULL: goto L_5177e0; case 0x5177e4ULL: goto L_5177e4; case 0x5177e8ULL: goto L_5177e8; case 0x5177f4ULL: goto L_5177f4; case 0x5177fcULL: goto L_5177fc; case 0x517800ULL: goto L_517800; case 0x517810ULL: goto L_517810; default: abort(); }  // jump table
L_517414:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
L_517418:;
  x[8] = x[8] + (1352);
L_51741c:;
  goto L_517480;
L_517420:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  goto L_517a84;
L_517428:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_517484;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (64))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
L_51743c:;
  x[8] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
L_517440:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2320))), 4); x[8] = (uint64_t)(int64_t)t; }
L_517444:;
  x[8] = x[9] + (x[8] << 3);
L_517448:;
  x[8] = x[8] + (1552);
  goto L_517480;
L_517450:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
L_517454:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0x3ULL);
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3);
  x[8] = x[8] + (1320);
  goto L_517480;
L_517464:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
L_517468:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0x3ULL);
L_51746c:;
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3);
L_517470:;
  x[8] = x[8] + (1288);
L_517474:;
  goto L_517480;
L_517478:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
L_51747c:;
  x[8] = x[8] + (1360);
L_517480:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_517484:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (32))), 8); x[10] = (uint64_t)t; }
L_51748c:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (24))), &t, 8); }
L_517490:;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (16))), &t, 8); }
L_517494:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (27))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  if ((uint32_t)x[9] == 0) goto L_517530;
  x[9] = 0ULL;
  x[10] = x[8] + (8);
  x[11] = x[28] + (40);
  x[12] = x[8] + (15);
L_5174b0:;
  x[13] = x[29] + (-108);
  x[14] = x[29] + (-112);
  if (x[8] != 0) goto L_5174d8;
L_5174bc:;
  x[15] = 0ULL;
L_5174c0:;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[11] + (x[9] << 3))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (27))), 1); x[15] = (uint64_t)t; }
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_517530;
L_5174d4:;
  if (x[8] == 0) goto L_5174bc;
L_5174d8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] == 0) goto L_51750c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 1); x[17] = (uint64_t)t; }
  x[15] = (uint32_t)(0ULL);
  x[0] = x[12];
  x[17] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[17]);
L_5174f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_517510;
  x[15] = (uint32_t)((uint32_t)x[15] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + (8);
  if (!fz) goto L_5174f0;
L_51750c:;
  x[15] = (uint32_t)(0ULL);
L_517510:;
  x[15] = x[10] + ((uint64_t)(uint32_t)(uint32_t)x[15] << 3);
L_517514:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[17] = (uint64_t)t; }
L_51751c:;
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[13] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  x[15] = x[8] + x[17];
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (x[9] << 0))), &t, 1); }
  goto L_5174c0;
L_517530:;
  x[19] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[8] = (uint32_t)((uint32_t)x[21] + ((uint32_t)x[21] << 2));
  x[10] = x[19] + (2);
  x[9] = (uint32_t)(0xcULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 3);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (136))), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10] * (uint32_t)x[9]);
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[28] + (72))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[28] + (80))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[28] + (82))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[28] + (84))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[28] + (113))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[28] + (114))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[28] + (86))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[28] + (108))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[28] + (110))), &t, 2); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[29] + (-128))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[28] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[28] + (24))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f935cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11malloc_highm
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[29] + (-116))), &t, 4); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[28] + (16))), &t, 8); }
  if ((fn != fv)) goto L_517a64;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (24))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 4); x[22] = (uint64_t)t; }
L_5175a4:;
  x[21] = (uint32_t)(0ULL);
  x[23] = x[20] + (8);
  x[25] = x[20] + (11);
  x[26] = x[20] + (14);
L_5175b4:;
  x[27] = x[8] + (40);
  x[28] = x[0] + (32);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (128))), &t, 8); }
L_5175c0:;
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[28] + (-5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x14ULL);
  x[12] = (uint32_t)(0x16ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (-22))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (5))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (-20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[28] + (-18))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (-14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (fz) ? (uint64_t)x[25] : (uint64_t)(x[23]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  x[10] = (fz) ? (uint64_t)x[26] : (uint64_t)(x[25]);
  x[11] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-10))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (-12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 1); x[8] = (uint64_t)t; }
L_517614:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (-6))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (-7))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-9))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (x[11] << 0))), 2); x[8] = (uint64_t)t; }
L_51762c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (-16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (27))), 1); x[19] = (uint64_t)t; }
L_517634:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = x[0] & 0xffULL;
  x[8] = x[8] * x[19];
  x[8] = x[8] >> 8;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (-4))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 3))), 8); x[9] = (uint64_t)t; }
  x[10] = x[29] + (-108);
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[28] + (-32))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (-3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-2))), &t, 1); }
  x[9] = x[29] + (-112);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
  x[28] = x[28] + (40);
  if (!fz) goto L_5175c0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_517a64;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
L_517694:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[9] = (uint64_t)t; }
  x[15] = x[29] + (-104);
  x[16] = (uint32_t)((uint32_t)x[12]);
  x[10] = x[13] + (x[13] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[14] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (x[9] << 1);
  x[17] = (uint32_t)(0x6ULL);
  x[11] = x[15] + (4);
  x[23] = x[10] << 1;
  x[10] = x[13] + x[16];
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (96))), &t, 8); }
  x[11] = x[9] << 1;
  x[27] = x[9] << 2;
  x[9] = x[16] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1);
  x[10] = x[24] + x[10] * x[17];
  x[9] = x[9] << 1;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (72))), &t, 8); }
  x[10] = x[11] + (6);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (32))), &t, 8); }
  x[10] = x[11] + x[9];
  x[9] = x[24] + x[9];
  x[12] = x[15] + (5);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (64))), &t, 8); }
L_5176f4:;
  x[9] = x[11] + x[8];
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (88))), &t, 8); }
  x[12] = x[16] & 0xfffffffcULL;
  x[26] = x[14] + x[8];
  x[8] = x[10] + x[8];
  x[9] = x[9] + (6);
  x[25] = 0ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (80))), &t, 8); }
  x[12] = x[16] + (-1);
  x[21] = x[24] + x[23];
  x[8] = x[8] + (6);
  x[28] = x[14] + x[9];
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((sp + (104))), &t, 8); }
  goto L_517774;
L_517734:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[10] = (uint64_t)t; }
  x[11] = x[8] + x[17] * x[0];
  x[25] = x[25] + (1);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[9] = (uint64_t)t; }
  x[26] = x[26] + x[27];
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = x[28] + x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (6))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (10))), &t, 2); }
  if (fz) goto L_517a64;
L_517774:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 2); x[19] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[19] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[29] + (-104))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (30))), 2); x[22] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x1000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 8); x[16] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
L_5177ac:;
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_5177b4:;
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
L_5177b8:;
  x[0] = (uint32_t)(0x6ULL);
L_5177bc:;
  x[8] = (uint32_t)((uint32_t)x[19] + (uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-100))), &t, 4); }
  if ((fn != fv)) goto L_517868;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  x[8] = 0ULL;
L_5177d4:;
  x[10] = x[24] + x[8];
L_5177d8:;
  x[11] = x[21] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[12] = (uint32_t)(int32_t)t; }
L_5177e0:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[13] = (uint32_t)(int32_t)t; }
L_5177e4:;
  x[14] = x[26] + x[8];
L_5177e8:;
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[19]);
  x[15] = (uint32_t)((uint32_t)x[13] + (4095));
L_5177f4:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
L_5177fc:;
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] >> 12));
L_517800:;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (6))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 4); x[15] = (uint64_t)t; }
L_517810:;
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[13] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (8))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 4); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[11] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (10))), &t, 2); }
  if (x[9] == 0) goto L_517868;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 4); x[19] = (uint64_t)t; }
  x[9] = x[9] + (-1);
  x[8] = x[8] + (6);
  goto L_5177d4;
L_517868:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[26]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (4))), &t, 2); }
  x[10] = x[26] + x[17] * x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (6))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (10))), &t, 2); }
  x[8] = x[26] + x[8] * x[0];
  if ((fz || fn != fv)) goto L_517734;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_51795c;
  x[10] = 0ULL;
L_5178b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[10];
  x[10] = x[10] + (x[10] << 1);
  x[11] = x[10] << 1;
  x[10] = x[24] + x[11];
  x[11] = x[28] + x[11];
L_5178cc:;
  x[13] = x[10] + x[23];
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 4); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[12]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[14] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[14] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 4); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[12]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[14] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[14] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (2))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 4); x[14] = (uint64_t)t; }
  x[10] = x[10] + (6);
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[13] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] >> 12));
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (4))), &t, 2); }
  x[11] = x[11] + (6);
  if (!fz) goto L_5178cc;
  goto L_517734;
L_51795c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[11] = (uint64_t)t; }
  x[9] = x[27] * x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[15] = (uint64_t)t; }
  x[10] = 0ULL;
  x[11] = x[11] + x[9];
  x[9] = x[12] + x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[12] = (uint64_t)t; }
  x[13] = x[12] + x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = x[12] + x[11];
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[12]);
  x[9] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[15] = (uint64_t)t; }
  x[11] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_5178b4;
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[12]);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_5178b4;
  x[9] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[13]);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_5178b4;
  x[9] = x[29] + (-104);
  x[9] = x[9] + (4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); u128 r_ = 0; for (int i = 0; i < 4; ++i) r_ |= (u128)t << (32 * i); v[0] = r_; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[10] = (uint64_t)t; }
  x[11] = x[24];
L_5179e8:;
  x[12] = x[11] + x[23];
  { uint64_t a_ = (uint64_t)(x[11]); u128 r_[3] = {};
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 0), 2); r_[0] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 2), 2); r_[1] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 4), 2); r_[2] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 6), 2); r_[0] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 8), 2); r_[1] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 10), 2); r_[2] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 12), 2); r_[0] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 14), 2); r_[1] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 16), 2); r_[2] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 18), 2); r_[0] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 20), 2); r_[1] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 22), 2); r_[2] |= (u128)t << 48; }
    v[1] = r_[0]; v[2] = r_[1]; v[3] = r_[2]; }
  x[11] = x[11] + (24);
  { uint64_t a_ = (uint64_t)(x[12]); u128 r_[3] = {};
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 0), 2); r_[0] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 2), 2); r_[1] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 4), 2); r_[2] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 6), 2); r_[0] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 8), 2); r_[1] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 10), 2); r_[2] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 12), 2); r_[0] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 14), 2); r_[1] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 16), 2); r_[2] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 18), 2); r_[0] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 20), 2); r_[1] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 22), 2); r_[2] |= (u128)t << 48; }
    v[4] = r_[0]; v[5] = r_[1]; v[6] = r_[2]; }
  x[12] = x[26] + x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[10] = x[10] + (24);
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t z = (uint64_t)((int64_t)(int16_t)((uint16_t)(v[4] >> (16 * (i + 0)))) - (int64_t)(int16_t)((uint16_t)(v[1] >> (16 * (i + 0))))); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[7] = r_; }
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t z = (uint64_t)((int64_t)(int16_t)((uint16_t)(v[5] >> (16 * (i + 0)))) - (int64_t)(int16_t)((uint16_t)(v[2] >> (16 * (i + 0))))); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[16] = r_; }
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t z = (uint64_t)((int64_t)(int16_t)((uint16_t)(v[6] >> (16 * (i + 0)))) - (int64_t)(int16_t)((uint16_t)(v[3] >> (16 * (i + 0))))); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[4] = r_; }
  v[5] = lift_vi(2, v[7], v[0], 32, 4);
  v[6] = lift_vi(2, v[16], v[0], 32, 4);
  v[7] = lift_vshift(v[5], 2, 32, 4, 31);  // sshr
  v[4] = lift_vi(2, v[4], v[0], 32, 4);
  v[16] = lift_vshift(v[6], 2, 32, 4, 31);  // sshr
  { u128 a_ = v[7], d_ = v[5], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (20 >= 64 ? 0 : e >> 20); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[5] = r_; }  // usra
  v[17] = lift_vshift(v[4], 2, 32, 4, 31);  // sshr
  { u128 a_ = v[16], d_ = v[6], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (20 >= 64 ? 0 : e >> 20); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // usra
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[5] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 12) & 0xffffULL) << (16 * i); } v[5] = r_; }
  { u128 a_ = v[17], d_ = v[4], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (20 >= 64 ? 0 : e >> 20); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[4] = r_; }  // usra
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[6] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 12) & 0xffffULL) << (16 * i); } v[6] = r_; }
  v[16] = lift_vi(0, v[1], v[5], 16, 4);
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[4] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 12) & 0xffffULL) << (16 * i); } v[4] = r_; }
  v[17] = lift_vi(0, v[2], v[6], 16, 4);
  v[18] = lift_vi(0, v[3], v[4], 16, 4);
  { uint16_t t = (uint16_t)(v[16] >> 0); memcpy((void *)((x[12]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 0); memcpy((void *)((x[12]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[18] >> 0); memcpy((void *)((x[12]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 16); memcpy((void *)((x[12]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 16); memcpy((void *)((x[12]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[18] >> 16); memcpy((void *)((x[12]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 32); memcpy((void *)((x[12]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 32); memcpy((void *)((x[12]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[18] >> 32); memcpy((void *)((x[12]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 48); memcpy((void *)((x[12]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 48); memcpy((void *)((x[12]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[18] >> 48); memcpy((void *)((x[12]) + 22), &t, 2); }
  if (!fz) goto L_5179e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_517734;
  goto L_5178b4;
L_517a64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (96))), &t, 8); }
L_517a84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_517ab4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (288);
  return lift_x01{x[0], x[1]};
L_517ab4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_517358(0x517358UL, (void *)&asm_517358);
