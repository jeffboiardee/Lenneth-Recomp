#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17BattlePhageManagei @ 0x539c14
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

static lift_x01 asm_539c14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_539c64;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6548))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_539c64;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6548))), &t, 4); }
L_539c64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53ad30;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2568))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_53af08;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6598))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[19] != 0) goto L_539c90;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6602))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_539c90;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6602))), &t, 2); }
L_539c90:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2a30UL)), 8); x[28] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_539d28;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539da8;
  x[24] = 0ULL;
  x[25] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  x[26] = sp + (8);
  goto L_539cec;
L_539cc8:;
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
L_539ccc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1998))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[24] = x[24] + (1);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[25] + 1) : (uint64_t)(uint32_t)x[25]);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539db0;
L_539cec:;
  x[9] = x[24] << 3;
  x[8] = x[8] + x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[26] + (x[9] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539cc8;
  if ((uint32_t)x[8] != 0) goto L_539ccc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539cc8;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52d8a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Judge_CharDontMoveP11CHAR_ACTION
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_539cc8;
  goto L_539ccc;
L_539d28:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539e8c;
  x[24] = 0ULL;
  x[25] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  x[26] = sp + (8);
  goto L_539d6c;
L_539d48:;
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
L_539d4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1998))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[24] = x[24] + (1);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[25] + 1) : (uint64_t)(uint32_t)x[25]);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539e94;
L_539d6c:;
  x[9] = x[24] << 3;
  x[8] = x[8] + x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[26] + (x[9] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539d48;
  if ((uint32_t)x[8] != 0) goto L_539d4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539d48;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52d8a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Judge_CharDontMoveP11CHAR_ACTION
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_539d48;
  goto L_539d4c;
L_539da8:;
  x[21] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
L_539db0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539f6c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539dcc;
  x[10] = 0ULL;
  goto L_539e44;
L_539dcc:;
  x[10] = x[9] & 0xfffffffffffffffeULL;
  x[13] = (uint32_t)(0ULL);
  x[11] = x[10];
  x[12] = x[8];
L_539ddc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1728))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1736))), 8); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 2); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1998))), 1); x[16] = (uint64_t)t; }
  x[0] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[25] + 1) : (uint64_t)(uint32_t)x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1998))), 1); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (6784))), 8); x[16] = (uint64_t)t; }
  x[0] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[0] + 1) : (uint64_t)(uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (6792))), 8); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[0] + 1) : (uint64_t)(uint32_t)x[0]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[17]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[12] = x[12] + (16);
  if (!fz) goto L_539ddc;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[25]);
  if (fz) goto L_539f6c;
L_539e44:;
  x[11] = (uint32_t)(0x1a80ULL);
  x[11] = x[8] + x[11];
L_539e4c:;
  x[12] = x[10] << 3;
  x[13] = x[8] + x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1728))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[12] << 0))), 8); x[12] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 2); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1998))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[25] + 1) : (uint64_t)(uint32_t)x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539e4c;
  goto L_539f6c;
L_539e8c:;
  x[21] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
L_539e94:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539f6c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539eb0;
  x[10] = 0ULL;
  goto L_539f28;
L_539eb0:;
  x[10] = x[9] & 0xfffffffffffffffeULL;
  x[13] = (uint32_t)(0ULL);
  x[11] = x[10];
  x[12] = x[8];
L_539ec0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1760))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1768))), 8); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 2); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1998))), 1); x[16] = (uint64_t)t; }
  x[0] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[25] + 1) : (uint64_t)(uint32_t)x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1998))), 1); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (6784))), 8); x[16] = (uint64_t)t; }
  x[0] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[0] + 1) : (uint64_t)(uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (6792))), 8); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[0] + 1) : (uint64_t)(uint32_t)x[0]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[17]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[12] = x[12] + (16);
  if (!fz) goto L_539ec0;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[25]);
  if (fz) goto L_539f6c;
L_539f28:;
  x[11] = (uint32_t)(0x1a80ULL);
  x[11] = x[8] + x[11];
L_539f30:;
  x[12] = x[10] << 3;
  x[13] = x[8] + x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1760))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[12] << 0))), 8); x[12] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 2); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1998))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[25] + 1) : (uint64_t)(uint32_t)x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539f30;
L_539f6c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6652))), 2); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f48UL)), 8); x[9] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_53a018;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a018;
  x[13] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  x[14] = x[8] + (1728);
  goto L_539fb8;
L_539f98:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6646))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 48)) >> 48) << 1);
  x[16] = (uint32_t)((uint32_t)x[16] + (-3));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(0ULL + 1));
L_539fac:;
  x[13] = x[13] + (1);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_539fe0;
L_539fb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 3))), 8); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539fac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (2016))), 4); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539f98;
  x[11] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (6652))), &t, 2); }
  goto L_539fac;
L_539fe0:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a018;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a010;
  x[10] = 0ULL;
  x[11] = x[8] + (1728);
L_539ff8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 3))), 8); x[12] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[12] + (2016))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539ff8;
L_53a010:;
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
L_53a018:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac47f8UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a040;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a048;
  x[12] = 0ULL;
  x[13] = (uint32_t)(0ULL);
  goto L_53a0dc;
L_53a040:;
  x[13] = (uint32_t)(0ULL);
  goto L_53a114;
L_53a048:;
  x[12] = x[11] & 0xfffffffffffffffeULL;
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[15] = x[8] + (1768);
  x[16] = x[12];
  goto L_53a09c;
L_53a060:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[17] = (uint32_t)((uint32_t)x[17] & (uint32_t)x[0]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[17]);
  x[17] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[17]);
  x[15] = x[15] + (16);
  if (fz) goto L_53a0d0;
L_53a09c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[15] + (-8))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[15] + (-8))) + 8), 8); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (6))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (6))), 2); x[0] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[0] & 0xfffffffeULL);
  if (!fz) goto L_53a0bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[0] = (uint64_t)t; }
L_53a0bc:;
  x[3] = (uint32_t)((uint32_t)x[3] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a060;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[2] = (uint64_t)t; }
  goto L_53a060;
L_53a0d0:;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  if (fz) goto L_53a114;
L_53a0dc:;
  x[14] = x[8] + (1760);
  goto L_53a0f0;
L_53a0e4:;
  x[12] = x[12] + (1);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53a114;
L_53a0f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[12] << 3))), 8); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 2); x[16] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a0e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 8); x[15] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  goto L_53a0e4;
L_53a114:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a134;
  x[11] = (uint32_t)(0x23f2ULL);
  x[11] = x[8] + x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_53a134;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_53a3c4;
L_53a134:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a154;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a164;
  x[12] = 0ULL;
  x[13] = (uint32_t)(0ULL);
  goto L_53a1ac;
L_53a154:;
  x[13] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a1d4;
  goto L_53a2e0;
L_53a164:;
  x[12] = x[11] & 0xfffffffffffffffeULL;
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[15] = x[8] + (1736);
  x[16] = x[12];
L_53a178:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[15] + (-8))) + 0), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[15] + (-8))) + 8), 8); x[0] = (uint64_t)t; }
  x[15] = x[15] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  if (!fz) goto L_53a178;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  if (fz) goto L_53a1cc;
L_53a1ac:;
  x[14] = x[8] + (1728);
L_53a1b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[12] << 3))), 8); x[15] = (uint64_t)t; }
  x[12] = x[12] + (1);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 8); x[15] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a1b0;
L_53a1cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53a2e0;
L_53a1d4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6604))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53ab04;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53ab04;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53ab04;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[12]);
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[9]);
  if ((uint32_t)x[10] == 0) goto L_53a5b4;
  if ((uint32_t)x[9] == 0) goto L_53ab04;
  x[9] = (uint32_t)(0x1a0bULL);
  x[9] = x[8] + x[9];
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (15))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (6594))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527d58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Check_PartyDistancei
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x4ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6646))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6920))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[11] = (uint32_t)((uint32_t)x[9] & 0x8000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6646))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[11] >> 15));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6648))), &t, 2); }
  if ((fn != fv)) goto L_53a29c;
  x[20] = 0ULL;
L_53a278:;
  x[8] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52085cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11StatusCheckP11CHAR_ACTIONi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[20] = x[20] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a278;
L_53a29c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5373f0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5373f0
  if ((uint32_t)x[0] == 0) goto L_53a84c;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53a8dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b49ULL);
  x[8] = 0ULL;
  x[11] = x[9] + x[10];
  x[10] = (uint32_t)(0xbaULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (2568))), &t, 1); }
L_53a2c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[8] << 0))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_53a854;
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x7fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (176);
  if (!fz) goto L_53a2c4;
  goto L_53a8dc;
L_53a2e0:;
  x[10] = (uint32_t)(0x1b49ULL);
  x[9] = 0ULL;
  x[11] = x[8] + x[10];
  x[10] = (uint32_t)(0xc4ULL);
L_53a2f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_53a30c;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x7fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (176);
  if (!fz) goto L_53a2f0;
  goto L_53af08;
L_53a30c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[11] = (uint32_t)(0x1b49ULL);
  x[12] = (uint32_t)(0xffULL);
  x[8] = x[8] + x[10];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (140))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (124))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (108))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (92))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (60))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (44))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (28))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (12))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-4))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-20))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x14ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + x[9];
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (x[11] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (-12))), &t, 1); }
  if (fz) goto L_53af08;
  x[10] = (uint32_t)(0x3cULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (-11))), &t, 2); }
  { uint64_t t = (uint64_t)(0x547a0cULL); memcpy((void *)((x[8] + (-20))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6ULL);
  x[10] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2500))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1476))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_53a3b0;
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x100ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
L_53a3b0:;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x400ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5274cUL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1476))), &t, 2); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_53af08;
L_53a3c4:;
  x[10] = (uint32_t)(0x1b49ULL);
  x[9] = 0ULL;
  x[10] = x[8] + x[10];
  x[20] = (uint32_t)(0xc4ULL);
L_53a3d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_53a3f0;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x7fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[20] + (176);
  if (!fz) goto L_53a3d4;
  goto L_53a56c;
L_53a3f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[24] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[10] = (uint32_t)(0x1b49ULL);
  x[11] = (uint32_t)(0xffULL);
  x[21] = x[24] + x[20];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (140))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (124))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (108))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (92))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (60))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (44))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (28))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (12))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (-4))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (-20))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x14ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (-12))), &t, 1); }
  if (fz) goto L_53a56c;
  x[8] = (uint32_t)(0x3cULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (-11))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2304))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a4fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a51c;
  x[25] = 0ULL;
  x[26] = (uint32_t)(0x18ULL);
  goto L_53a494;
L_53a480:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[25] = x[25] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53a51c;
L_53a494:;
  x[27] = (uint32_t)(0x60ULL);
  goto L_53a4b8;
L_53a49c:;
  x[0] = x[0] + x[10] * x[26];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
L_53a4a8:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
L_53a4ac:;
  x[27] = x[27] + (8);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0x90ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53a480;
L_53a4b8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15LazyFreeManager8instanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[25] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[8] = (uint64_t)t; }
  x[19] = x[8] + x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_53a4ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); x[10] = (uint64_t)t; }
  x[9] = x[0] + x[10] * x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (8)), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53a49c;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  x[11] = x[11] + (8);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  goto L_53a4a8;
L_53a4fc:;
  x[8] = x[24] + x[20];
  { uint64_t t = (uint64_t)(0x547214ULL); memcpy((void *)((x[8] + (-20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2500))), &t, 4); }
  goto L_53a56c;
L_53a51c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1c60UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc564UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CCommonMemory17getScenarioBufferEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1654))), 1); x[8] = (uint64_t)t; }
  x[9] = x[24] + x[20];
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (1654))), &t, 1); }
  { uint64_t t = (uint64_t)(0x546fb4ULL); memcpy((void *)((x[9] + (-20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6ULL);
  x[10] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2500))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (-11))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-11))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5274cUL)), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_53a56c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53af08;
  x[19] = 0ULL;
  goto L_53a594;
L_53a584:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53af08;
L_53a594:;
  x[9] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a584;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5270d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z22Get_CurrentHomePostionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  goto L_53a584;
L_53a5b4:;
  if ((uint32_t)x[9] == 0) goto L_53ab04;
  x[9] = (uint32_t)(0xffffULL);
  x[10] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2580))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6594))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527d58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Check_PartyDistancei
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x4ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6646))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6920))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[9] & 0x8000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6646))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] >> 15));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6648))), &t, 2); }
  if ((fn != fv)) goto L_53a634;
  x[20] = 0ULL;
L_53a610:;
  x[8] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52085cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11StatusCheckP11CHAR_ACTIONi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[20] = x[20] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a610;
L_53a634:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a734;
  x[21] = 0ULL;
  x[28] = (uint32_t)(0x1ULL);
  goto L_53a664;
L_53a64c:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2339))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53a734;
L_53a664:;
  x[9] = x[8] + (x[21] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (2258))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a714;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a690;
  x[10] = 0ULL;
  x[11] = (uint32_t)(0ULL);
  goto L_53a6d8;
L_53a690:;
  x[10] = x[9] & 0xfffffffffffffffeULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = x[8] + (1736);
  x[14] = x[10];
L_53a6a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[13] + (-8))) + 0), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[13] + (-8))) + 8), 8); x[16] = (uint64_t)t; }
  x[13] = x[13] + (16);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (2016))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (2016))), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  if (!fz) goto L_53a6a4;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  if (fz) goto L_53a6fc;
L_53a6d8:;
  x[9] = x[9] - x[10];
  x[10] = x[8] + (x[10] << 3);
  x[10] = x[10] + (1728);
L_53a6e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  x[10] = x[10] + (8);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (!fz) goto L_53a6e4;
L_53a6fc:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_53a714;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (422))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a714;
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[20] + (2258))), &t, 1); }
L_53a714:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2339))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_53a64c;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512500UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Judge_BreakWeponP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2339))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  goto L_53a64c;
L_53a734:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a7ec;
  x[20] = 0ULL;
L_53a744:;
  x[8] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (423))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (428))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (425))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (2190))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (429))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (1998))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (415))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51de74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_SkillEnableFlagP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[20] = x[20] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a744;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a7ec;
  x[21] = (uint32_t)(0xdcULL);
  x[20] = (uint32_t)(0x1ULL);
  goto L_53a7c4;
L_53a7b0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = x[21] + (-219);
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53a7ec;
L_53a7c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 3))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a7b0;
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 3))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5270d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z22Get_CurrentHomePostionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  goto L_53a7b0;
L_53a7ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a0bULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[8] + x[10];
  if ((fn != fv)) goto L_53a840;
  x[10] = 0ULL;
  x[11] = x[8] + (1728);
  x[12] = (uint32_t)(0x1ULL);
L_53a80c:;
  x[13] = x[10] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[14] + (415))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[14] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (2115))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[13] << 0))), 8); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (2116))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a80c;
L_53a840:;
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x1eULL);
  goto L_53aaec;
L_53a84c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x531e90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_AutoSkilli
  goto L_53a8dc;
L_53a854:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1480))), 8); x[9] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[11] = (uint32_t)(0x1b49ULL);
  x[12] = (uint32_t)(0xffULL);
  x[9] = x[9] + x[10];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (150))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (134))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (118))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (102))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (86))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (70))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (54))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (38))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (22))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (6))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (-10))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + x[8];
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (x[11] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (-2))), &t, 1); }
  if (fz) goto L_53a8dc;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (-1))), &t, 2); }
  { uint64_t t = (uint64_t)(0x546e90ULL); memcpy((void *)((x[9] + (-10))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2564))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (2560))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
L_53a8dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53aa68;
  x[20] = 0ULL;
  goto L_53a944;
L_53a8f4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (423))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (428))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (425))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (2190))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (429))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (1998))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (415))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51de74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_SkillEnableFlagP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[20] = x[20] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53a964;
L_53a944:;
  x[8] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2054))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_53a8f4;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2054))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  goto L_53a8f4;
L_53a964:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53aa68;
  x[24] = 0ULL;
  x[26] = (uint32_t)(0xaULL);
  goto L_53a9a8;
L_53a978:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2060))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53aa4c;
L_53a984:;
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_53a98c:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5270d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z22Get_CurrentHomePostionP11CHAR_ACTION
L_53a994:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[24] = x[24] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53aa68;
L_53a9a8:;
  x[8] = x[8] + (x[24] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1f9ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Check_EquipItemP11CHAR_ACTIONi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(0x1faULL);
  x[0] = x[20];
  x[21] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[26]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Check_EquipItemP11CHAR_ACTIONi
  x[8] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)((uint32_t)x[21] | (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[8]));
  if ((uint32_t)x[8] == 0) goto L_53aa2c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53aa2c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2020))), 4); x[9] = (uint64_t)t; }
  x[0] = x[20];
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0x851fULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[21] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3e14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Recovery_DmeP11CHAR_ACTIONi
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x515fb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_UpDownDmeP11CHAR_ACTIONii
L_53aa2c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53a994;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2094))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53a984;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2054))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53a978;
L_53aa4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2273))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53a984;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2274))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53a984;
  goto L_53a98c;
L_53aa68:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a0bULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[8] + x[10];
  if ((fn != fv)) goto L_53aae4;
  x[10] = 0ULL;
  x[11] = x[8] + (1760);
  x[12] = (uint32_t)(0x1ULL);
  x[13] = (uint32_t)(0x6cULL);
  goto L_53aaa0;
L_53aa90:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[14] = (uint64_t)(int64_t)t; }
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53aae4;
L_53aaa0:;
  x[14] = x[10] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[14] << 0))), 8); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[15] + (415))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[14] << 0))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[15] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[14] << 0))), 8); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (2115))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[14] << 0))), 8); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (2116))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[14] << 0))), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2058))), 1); x[15] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)((uint32_t)x[13]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_53aa90;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[14] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 3))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[14] + (16))), &t, 8); }
  goto L_53aa90;
L_53aae4:;
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0xfULL);
L_53aaec:;
  x[12] = (uint32_t)(0x18ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6598))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6602))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6640))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (6))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
L_53ab04:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6598))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) == 0) goto L_53ab90;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53aba0;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[21] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[27]);
  x[11] = sp + (8);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_53ab34;
L_53ab24:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[11] = x[11] + (8);
  if (fz) goto L_53aba4;
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_53ab24;
L_53ab34:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffffffeULL);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53ab24;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6598))), &t, 2); }
  if ((uint32_t)x[9] != 0) goto L_53ab64;
  x[9] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6642))), &t, 2); }
L_53ab64:;
  x[9] = (uint32_t)(0x19c8ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53ab80;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52780UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_53ab80:;
  x[9] = (uint32_t)(0x2ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6604))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53abac;
  goto L_53ac74;
L_53ab90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[21] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6604))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53abac;
  goto L_53ac74;
L_53aba0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[21] = (uint64_t)t; }
L_53aba4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6604))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53ac74;
L_53abac:;
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_53ac74;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6596))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[19] != 0) goto L_53abc8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_53abc8;
  x[9] = (uint32_t)((uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6596))), &t, 2); }
L_53abc8:;
  if ((uint32_t)x[25] != 0) goto L_53ac74;
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_53ac74;
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6598))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(sp), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527d58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Check_PartyDistancei
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53ac30;
  x[20] = 0ULL;
  goto L_53ac10;
L_53ac00:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53ac30;
L_53ac10:;
  x[9] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53ac00;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5270d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z22Get_CurrentHomePostionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  goto L_53ac00;
L_53ac30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53ac74;
  x[20] = 0ULL;
  goto L_53ac54;
L_53ac44:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53ac74;
L_53ac54:;
  x[9] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53ac44;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5270d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z22Get_CurrentHomePostionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  goto L_53ac44;
L_53ac74:;
  if ((uint32_t)x[25] != 0) goto L_53ace8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_53ace8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6598))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53ace8;
  x[9] = (uint32_t)(0x23f2ULL);
  x[9] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1a0bULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[8] + x[11];
  if (!fz) goto L_53acb0;
  x[11] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
L_53acb0:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[10]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2564))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_53ace8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0670UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_53ace8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2560))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_53ace8;
  x[9] = (uint32_t)(0x5ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2500))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2560))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (2564))), &t, 4); }
L_53ace8:;
  if ((uint32_t)x[19] != 0) goto L_53acfc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6640))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_53acfc;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6640))), &t, 2); }
L_53acfc:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53ad30;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6598))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53ad30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (7928))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6852))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6868))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 4); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (7936))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6848))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6872))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6860))), &t, 4); }
L_53ad30:;
  if ((uint32_t)x[19] != 0) goto L_53addc;
  x[9] = (uint32_t)(0x1a00ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53ad4c;
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
L_53ad4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53ad5c;
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
L_53ad5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53ad6c;
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
L_53ad6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53ad7c;
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
L_53ad7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53ad8c;
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
L_53ad8c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53ad9c;
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
L_53ad9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53adac;
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
L_53adac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (7))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53adc0;
  x[10] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
  goto L_53adc8;
L_53adc0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53af38;
L_53adc8:;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x8ULL);
L_53add8:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
L_53addc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53af08;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  if (!fz) goto L_53ae00;
  x[11] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  goto L_53ae88;
L_53ae00:;
  x[11] = x[10] & 0xfffffffffffffffeULL;
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = x[8] + (1768);
  x[15] = x[11];
  goto L_53ae54;
L_53ae18:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  x[16] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[0]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[17] & (uint32_t)x[1]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[16]);
  x[14] = x[14] + (16);
  if (fz) goto L_53ae7c;
L_53ae54:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 8), 8); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (2258))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2258))), 1); x[17] = (uint64_t)t; }
  if ((uint32_t)x[16] == 0) goto L_53ae6c;
  if ((uint32_t)x[17] != 0) goto L_53ae18;
  goto L_53ae74;
L_53ae6c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (2016))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[17] != 0) goto L_53ae18;
L_53ae74:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (2016))), 4); x[2] = (uint64_t)t; }
  goto L_53ae18;
L_53ae7c:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  if (fz) goto L_53aeb8;
L_53ae88:;
  x[13] = x[8] + (1760);
  goto L_53ae9c;
L_53ae90:;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53aeb8;
L_53ae9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[11] << 3))), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2258))), 1); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] != 0) goto L_53ae90;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2016))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  goto L_53ae90;
L_53aeb8:;
  if ((uint32_t)x[12] != 0) goto L_53af08;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53af08;
  x[10] = 0ULL;
  x[11] = x[8] + (1760);
  goto L_53aedc;
L_53aed0:;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53af08;
L_53aedc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 3))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2258))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53aed0;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[12] + (2258))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 3))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (244))), 4); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (40));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (244))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  goto L_53aed0;
L_53af08:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53af44;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_53af38:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffff7ULL);
  goto L_53add8;
L_53af44:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_539c14(0x539c14UL, (void *)&asm_539c14);
