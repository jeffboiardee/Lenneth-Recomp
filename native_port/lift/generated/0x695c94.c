#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18Draw_IgniteJavelinP14IGNITE_JAVELIN @ 0x595c94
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

static lift_x01 asm_595c94(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[1] = sp + (84);
  x[2] = sp + (80);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (104))), 1); x[0] = (uint64_t)t; }
  x[3] = sp + (76);
  x[4] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_596180;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (44))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[26] = (uint64_t)t; }
  x[24] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[20] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (48))), &t, 8); }
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + (168);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  goto L_595d4c;
L_595d34:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (20))) + 0), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (20))) + 4), 4); x[20] = (uint64_t)t; }
L_595d38:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  x[26] = x[26] + (52);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_596178;
L_595d4c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (14))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (12))), &t, 2); }
  if (!fz) goto L_595de4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[26] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x917e74UL) + (x[8] << 1))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (14))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (16))), &t, 1); }
  if (!fz) goto L_595dac;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xbcULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 1); x[8] = (uint64_t)t; }
L_595dac:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_595de4;
  if ((uint32_t)x[20] == 0) goto L_595dcc;
  x[0] = (uint32_t)(0x12ULL);
  x[1] = (uint32_t)(0x14ULL);
  x[2] = (uint32_t)(0ULL);
  goto L_595de0;
L_595dcc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x12ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 3);
  x[1] = (uint32_t)((uint32_t)x[8] + (20));
L_595de0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
L_595de4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_595d38;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  if ((fc && !fz)) goto L_595ec0;
  x[9] = 0x595d38ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x917e70UL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x917e70UL);
  switch (x[9]) { case 0x595d38ULL: goto L_595d38; case 0x595e14ULL: goto L_595e14; case 0x595e40ULL: goto L_595e40; case 0x595e8cULL: goto L_595e8c; default: abort(); }  // jump table
L_595e14:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((sp + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (20))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (14))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[19] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (44))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[24] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  goto L_595ecc;
L_595e40:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((sp + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (20))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (14))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[13]) : 0);
  x[11] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[13]) : 0);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (40))) + 4), &t, 4); }
  x[19] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[24] = (uint32_t)(0x80ULL);
  goto L_595ecc;
L_595e8c:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((sp + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (20))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (14))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 2); x[19] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (44))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  x[9] = (uint32_t)(0xffffffffffffff80ULL);
  x[24] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  goto L_595ecc;
L_595ec0:;
  x[19] = (uint32_t)((uint32_t)x[23]);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((sp + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (20))) + 4), &t, 4); }
L_595ecc:;
  x[25] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[23] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[27] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[28] = 0ULL;
  x[20] = (uint32_t)((uint32_t)x[27] + ((uint64_t)(uint8_t)(uint32_t)x[24] << 2));
  x[22] = (uint32_t)((uint32_t)x[23] + ((uint64_t)(uint8_t)(uint32_t)x[24] << 2));
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (28))), &t, 4); }
  x[24] = (uint32_t)((uint32_t)x[25] + ((uint64_t)(uint8_t)(uint32_t)x[24] << 2));
  goto L_595fcc;
L_595ef0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[3] = sp + (68);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[28]);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 4), 4); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[28]);
  x[10] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[11] - (uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[1] = (uint32_t)((uint32_t)x[19] - (uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[4] = sp + (64);
  x[5] = sp + (60);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[10] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[24] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[22] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[12] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 33);
  x[13] = x[9] >> 63;
  x[9] = x[9] >> 33;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 8));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[20] * (int64_t)(int32_t)(uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (64))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + (x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (60))), 2); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  x[12] = x[10] >> 63;
  x[10] = x[10] >> 33;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  x[7] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] << 16));
  x[5] = x[9] + (20);
  x[4] = (uint32_t)(0x80ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[28] = x[28] + (1);
  x[20] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[27]);
  x[22] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[23]);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[25]);
  if (fz) goto L_596018;
L_595fcc:;
  x[21] = x[26] + x[28];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (36))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  if (!fz) goto L_595ef0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (20))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (105))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8] + 1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (20))), &t, 1); }
  x[8] = x[11] + ((uint64_t)(uint8_t)(uint32_t)x[8] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  goto L_595ef0;
L_596018:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 4), 4); x[2] = (uint64_t)t; }
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xff00ULL) | (((uint32_t)x[23] << 8) & 0xff00ULL));
  x[3] = sp + (68);
  x[4] = sp + (64);
  x[5] = sp + (60);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[19]);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xff0000ULL) | (((uint32_t)x[27] << 16) & 0xff0000ULL));
  x[23] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[20]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 8); x[5] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[5] + (20)), &t, 1); }
  x[5] = x[5] + (20);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (64))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (60))), 2); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)(0x480ULL);
  x[7] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (18))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_595d34;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[8] & 0xfffULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0xffffffffffffffecULL);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 12);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb10e4aUL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb10e4cUL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 8), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xb10e44UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (20))) + 0), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (20))) + 4), 4); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_595d38;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[24] = (uint64_t)t; }
  x[0] = (uint32_t)(0x99ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffcULL);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[2] = (uint32_t)((uint32_t)x[24]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[24] = (uint64_t)t; }
  x[0] = (uint32_t)(0xb3ULL);
  x[3] = (uint32_t)(0x38ULL);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (18))), &t, 1); }
  goto L_595d38;
L_596178:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[20] = (uint64_t)t; }
  if ((uint32_t)x[21] != 0) goto L_5961b4;
L_596180:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2329))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5961a4;
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x917e7cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
L_5961a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5961b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5961e4;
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
L_5961e4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_595c94(0x595c94UL, (void *)&asm_595c94);
