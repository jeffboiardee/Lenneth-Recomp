#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi @ 0x5247a4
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

static lift_x01 asm_5247a4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  if (x[0] == 0) goto L_5248e4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (272))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (256))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0xffffffffffffffffULL);
  x[13] = (uint32_t)((uint32_t)x[1] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  x[12] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (430))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (266))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (268))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (436))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (270))), &t, 2); }
  if ((fc && !fz)) goto L_5248d8;
  x[13] = x[20] & 0xffULL;
  x[15] = 0x52482cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913c90UL) + (x[13] << 0))), 1); x[16] = (uint64_t)t; }
  x[15] = x[15] + (x[16] << 2);
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0x913c90UL);
  switch (x[15]) { case 0x52482cULL: goto L_52482c; case 0x524830ULL: goto L_524830; case 0x524834ULL: goto L_524834; case 0x524838ULL: goto L_524838; case 0x524840ULL: goto L_524840; case 0x524844ULL: goto L_524844; case 0x524848ULL: goto L_524848; case 0x52484cULL: goto L_52484c; case 0x524850ULL: goto L_524850; case 0x524854ULL: goto L_524854; case 0x52485cULL: goto L_52485c; case 0x524864ULL: goto L_524864; case 0x52486cULL: goto L_52486c; case 0x524870ULL: goto L_524870; case 0x524888ULL: goto L_524888; case 0x52488cULL: goto L_52488c; case 0x524898ULL: goto L_524898; case 0x52489cULL: goto L_52489c; case 0x5248a0ULL: goto L_5248a0; case 0x5248a4ULL: goto L_5248a4; case 0x5248acULL: goto L_5248ac; case 0x5248b4ULL: goto L_5248b4; case 0x5248bcULL: goto L_5248bc; case 0x5248d8ULL: goto L_5248d8; case 0x5248f4ULL: goto L_5248f4; case 0x524904ULL: goto L_524904; case 0x524918ULL: goto L_524918; case 0x524928ULL: goto L_524928; case 0x52492cULL: goto L_52492c; case 0x52493cULL: goto L_52493c; case 0x52495cULL: goto L_52495c; case 0x5249b0ULL: goto L_5249b0; case 0x524a14ULL: goto L_524a14; case 0x524a18ULL: goto L_524a18; case 0x524a28ULL: goto L_524a28; case 0x524a48ULL: goto L_524a48; case 0x524a68ULL: goto L_524a68; case 0x524a84ULL: goto L_524a84; case 0x524ac0ULL: goto L_524ac0; case 0x524ad0ULL: goto L_524ad0; case 0x524ae0ULL: goto L_524ae0; case 0x524af0ULL: goto L_524af0; case 0x524b00ULL: goto L_524b00; case 0x524b10ULL: goto L_524b10; case 0x524b20ULL: goto L_524b20; case 0x524b30ULL: goto L_524b30; case 0x524b40ULL: goto L_524b40; case 0x524b50ULL: goto L_524b50; case 0x524b60ULL: goto L_524b60; case 0x524b70ULL: goto L_524b70; case 0x524b7cULL: goto L_524b7c; case 0x524b80ULL: goto L_524b80; case 0x524b90ULL: goto L_524b90; case 0x524ba0ULL: goto L_524ba0; case 0x524bacULL: goto L_524bac; case 0x524bb0ULL: goto L_524bb0; case 0x524bb8ULL: goto L_524bb8; case 0x524bbcULL: goto L_524bbc; case 0x524bc0ULL: goto L_524bc0; case 0x524bccULL: goto L_524bcc; case 0x524bd0ULL: goto L_524bd0; case 0x524be0ULL: goto L_524be0; case 0x524becULL: goto L_524bec; case 0x524bf0ULL: goto L_524bf0; case 0x524c00ULL: goto L_524c00; case 0x524c08ULL: goto L_524c08; case 0x524c10ULL: goto L_524c10; case 0x524c14ULL: goto L_524c14; case 0x524c20ULL: goto L_524c20; case 0x524c24ULL: goto L_524c24; case 0x524c28ULL: goto L_524c28; default: abort(); }  // jump table
L_52482c:;
  x[8] = x[19] + (282);
L_524830:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (8))), &t, 4); }
L_524834:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
L_524838:;
  if ((((uint32_t)x[20] >> 15) & 1) != 0) goto L_5248dc;
  goto L_5248e4;
L_524840:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 2); x[13] = (uint32_t)(int32_t)t; }
L_524844:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[14] = (uint32_t)(int32_t)t; }
L_524848:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[12] = (uint32_t)(int32_t)t; }
L_52484c:;
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
L_524850:;
  x[9] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
L_524854:;
  x[8] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[8]);
  if ((uint32_t)x[12] == 0) goto L_524c18;
L_52485c:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
L_524864:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
L_52486c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_524870:;
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_524c80;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[14]);
  if ((fn != fv)) goto L_524c88;
L_524888:;
  goto L_524c8c;
L_52488c:;
  x[8] = (uint32_t)((uint32_t)x[12] << 8);
  x[9] = (uint32_t)(-((uint32_t)x[12] << 6));
  goto L_5248c4;
L_524898:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0x913000UL);
L_52489c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (3128))), 8); v[0] = (u128)t; }
L_5248a0:;
  x[8] = x[19] + (282);
L_5248a4:;
  x[9] = x[19] + (290);
  x[10] = (uint32_t)(0xffecULL);
L_5248ac:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[8]), &t, 8); }
L_5248b4:;
  if ((((uint32_t)x[20] >> 15) & 1) != 0) goto L_5248dc;
  goto L_5248e4;
L_5248bc:;
  x[8] = (uint32_t)((uint32_t)x[12] << 7);
  x[9] = (uint32_t)((uint32_t)x[12] << 5);
L_5248c4:;
  x[10] = x[19] + (290);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (284))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (288))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[10]), &t, 4); }
L_5248d8:;
  if ((((uint32_t)x[20] >> 15) & 1) == 0) goto L_5248e4;
L_5248dc:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2003))), &t, 1); }
L_5248e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
L_5248f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_524904:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[12] = (uint32_t)(0x1ULL);
  x[22] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
L_524918:;
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffffffc0ULL) | (((uint32_t)x[8] << 6) & 0xffffffc0ULL));
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
L_524928:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
L_52492c:;
  x[23] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[10] = x[19] + (284);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x8bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_52493c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (8))), &t, 2); }
  if ((fz || fn != fv)) goto L_524d60;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x117ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_524d5c;
  x[22] = (uint32_t)(0x2ULL);
  goto L_524d60;
L_52495c:;
  x[12] = (uint32_t)(0x1ULL);
  x[13] = x[19] + (284);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[13]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[13] + (8))), &t, 2); }
  if ((((uint32_t)x[2] >> 31) & 1) != 0) goto L_524c20;
  x[12] = 0ULL;
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[2] + (1));
  x[14] = x[3] + (4);
  x[15] = x[19] + (324);
  goto L_5249b4;
L_52498c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 2); x[16] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (-2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[16] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[8]);
L_5249a0:;
  x[12] = x[12] + (1);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)(x[15]), &t, 2); }
  x[15] = x[15] + (8);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[14] + (8);
L_5249b0:;
  if (fz) goto L_524c24;
L_5249b4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (-4))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[16]);
  x[17] = (uint32_t)((uint32_t)x[16] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[16] >> 8));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (-4))), &t, 2); }
  if ((uint32_t)x[2] == 0) goto L_52498c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 2); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[10]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[12]);
  x[16] = (uint32_t)(((uint32_t)x[2]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[2]) : 0);
  x[16] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (-2))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[8]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[12]);
  x[16] = (uint32_t)(((uint32_t)x[2]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[2]) : 0);
  x[16] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
  goto L_5249a0;
L_524a14:;
  x[13] = (uint32_t)(0x1ULL);
L_524a18:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
L_524a28:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (430))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  x[14] = (uint32_t)(0xffffffffffec0000ULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (288))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (282))), &t, 2); }
L_524a48:;
  if ((uint32_t)x[4] == 0) goto L_524b90;
  if ((uint32_t)x[13] == 0) goto L_524bd0;
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)(0x4ULL);
  if (fz) goto L_524a78;
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[9] << 6);
L_524a68:;
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  x[12] = (uint32_t)(((uint32_t)x[13]) ? ((uint32_t)x[12] / (uint32_t)x[13]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
L_524a78:;
  x[12] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[4] << 1));
  x[11] = (uint32_t)(-(uint32_t)x[11]);
  x[11] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[11]) : 0);
L_524a84:;
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (284))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (290))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_524c10;
L_524a94:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[12] = (uint32_t)(0x40ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  goto L_524cc4;
L_524ac0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
L_524ad0:;
  x[9] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[8]);
  if ((uint32_t)x[12] == 0) goto L_524b3c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_524ae0:;
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_524af0:;
  if ((fz || fn != fv)) goto L_524b04;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_524b00:;
  if ((!fz && fn == fv)) goto L_524b2c;
L_524b04:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_524b20;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_524b10:;
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[13]);
  if ((!fz && fn == fv)) goto L_524b2c;
L_524b20:;
  x[10] = (uint32_t)(-(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
L_524b2c:;
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
L_524b30:;
  x[10] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[12]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_524cd4;
L_524b3c:;
  x[10] = (uint32_t)((uint32_t)x[11] << 12);
L_524b40:;
  x[11] = (uint32_t)(0xaaabULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[10] >> 63;
L_524b50:;
  x[10] = x[10] >> 32;
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[10] = (uint32_t)(0x6ULL);
L_524b5c:;
  x[9] = (uint32_t)((uint32_t)x[9] << 12);
L_524b60:;
  x[8] = (uint32_t)((uint32_t)x[8] << 12);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (282))), &t, 2); }
  x[11] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
L_524b70:;
  x[8] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (292))), &t, 2); }
L_524b7c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (284))), &t, 2); }
L_524b80:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (286))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (430))), &t, 1); }
  if ((((uint32_t)x[20] >> 15) & 1) != 0) goto L_5248dc;
  goto L_5248e4;
L_524b90:;
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_524d44;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_524ba0:;
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 1));
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[9] << 6));
L_524bac:;
  x[11] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[11]) : 0);
L_524bb0:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
L_524bb8:;
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 2));
L_524bbc:;
  x[11] = (uint32_t)((uint32_t)x[11] << 1);
L_524bc0:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (284))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_524a94;
L_524bcc:;
  goto L_524c10;
L_524bd0:;
  x[10] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[11] = (uint32_t)((uint32_t)x[4] + (9));
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[4] * (int64_t)(int32_t)(uint32_t)x[10]);
L_524be0:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x13ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 34);
L_524bec:;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
L_524bf0:;
  x[13] = (uint32_t)((uint32_t)x[9] << 6);
  x[10] = (uint32_t)((fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  x[10] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[10]) : 0);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
L_524c00:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (284))), &t, 2); }
L_524c08:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_524a94;
L_524c10:;
  x[8] = (uint32_t)(0ULL);
L_524c14:;
  goto L_524cc4;
L_524c18:;
  x[10] = (uint32_t)(0x3ULL);
  goto L_524ca0;
L_524c20:;
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
L_524c24:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[9] = (uint32_t)(int32_t)t; }
L_524c28:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[8] = (uint32_t)(0x14ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[19] + (384))), &t, 2); }
  if ((uint32_t)x[9] == 0) goto L_524c64;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0x1eULL);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[9] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
L_524c64:;
  if ((uint32_t)x[2] == 0) goto L_524c70;
  x[8] = (uint32_t)(((uint32_t)x[2]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[2]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[2]);
L_524c70:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (386))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (388))), &t, 2); }
  if ((((uint32_t)x[20] >> 15) & 1) != 0) goto L_5248dc;
  goto L_5248e4;
L_524c80:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_524c8c;
L_524c88:;
  x[10] = (uint32_t)((uint32_t)x[13]);
L_524c8c:;
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[10] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[12]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
L_524ca0:;
  x[11] = (uint32_t)((uint32_t)x[11] << 12);
  x[9] = (uint32_t)((uint32_t)x[9] << 12);
  x[8] = (uint32_t)((uint32_t)x[8] << 12);
  x[11] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[10]) : 0);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 4); }
  x[8] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (284))), &t, 2); }
L_524cc4:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (286))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (292))), &t, 2); }
  if ((((uint32_t)x[20] >> 15) & 1) != 0) goto L_5248dc;
  goto L_5248e4;
L_524cd4:;
  x[11] = (uint32_t)((uint32_t)x[11] << 12);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[10]) : 0);
  if ((fz || fn != fv)) goto L_524b5c;
  x[9] = (uint32_t)((uint32_t)x[9] << 12);
  x[8] = (uint32_t)((uint32_t)x[8] << 12);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (294))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (296))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (298))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] << 6);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[12] = x[19] + (282);
  x[11] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[10]) : 0);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[12]), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (286))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (288))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (300))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (290))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (292))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (302))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (304))), &t, 2); }
  if ((((uint32_t)x[20] >> 15) & 1) != 0) goto L_5248dc;
  goto L_5248e4;
L_524d44:;
  x[11] = x[19] + (282);
  x[10] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[11]), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_524a94;
  goto L_524c10;
L_524d5c:;
  x[22] = (uint32_t)(0x3ULL);
L_524d60:;
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[19] + (390))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[21] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (14));
  x[25] = (uint32_t)((uint32_t)x[22] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[8] = (uint32_t)(((uint32_t)x[25]) ? ((uint32_t)x[8] / (uint32_t)x[25]) : 0);
  x[24] = 0ULL;
  x[21] = (uint32_t)((uint32_t)x[21] & 0x1ULL);
  x[26] = x[22] << 1;
  x[27] = (uint32_t)((uint32_t)x[8] >> 4);
  x[28] = (uint32_t)(0x20ULL);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (8))), &t, 8); }
L_524d9c:;
  x[22] = x[19] + x[24];
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[22] + (392))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[9] = (uint32_t)(0xffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[0] >> 0) & 0xfULL));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (400))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (14));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[24] = x[24] + (2);
  x[8] = (uint32_t)(((uint32_t)x[25]) ? ((uint32_t)x[8] / (uint32_t)x[25]) : 0);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[8] >> 4));
  x[21] = (uint32_t)((uint32_t)x[21] ^ 0x1ULL);
  if (!fz) goto L_524d9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x6ULL);
  x[8] = x[19] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1);
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[8] + (392))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (400))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (391))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5157a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_CharZanzoP11CHAR_ACTIONiii
  if ((((uint32_t)x[20] >> 15) & 1) != 0) goto L_5248dc;
  goto L_5248e4;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5247a4(0x5247a4UL, (void *)&asm_5247a4);
