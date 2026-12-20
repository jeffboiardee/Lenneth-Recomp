#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN3CCD15copy_voice_dataEPA2_s @ 0x3fa82c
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

static lift_x01 asm_3fa82c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3fa874;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
L_3fa874:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3234b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase29setIsResetBattleVoiceCnvTableEb
  x[23] = 0ULL;
  x[27] = (uint32_t)(0x24ULL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x8f6bf0UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0x8fdf00UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc47000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc47000UL);
  goto L_3fa8b0;
L_3fa8a4:;
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3faf0c;
L_3fa8b0:;
  x[25] = 0ULL;
L_3fa8b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[23] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[25] << 1))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x329ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3fa8f8;
  x[9] = (uint32_t)((uint32_t)x[8] + (-618));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xa8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fae7c;
  x[10] = 0x3fa8f0ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8f6a5cUL) + (x[9] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[22] = 0ULL;
  x[12] = (uint64_t)&LIFT_DATA_AT(0x8f6a5cUL);
  switch (x[10]) { case 0x3fa8f0ULL: goto L_3fa8f0; case 0x3fa964ULL: goto L_3fa964; case 0x3fa96cULL: goto L_3fa96c; case 0x3fa974ULL: goto L_3fa974; case 0x3fa97cULL: goto L_3fa97c; case 0x3fa984ULL: goto L_3fa984; case 0x3fa98cULL: goto L_3fa98c; case 0x3fa994ULL: goto L_3fa994; case 0x3fa99cULL: goto L_3fa99c; case 0x3fa9a4ULL: goto L_3fa9a4; case 0x3fa9acULL: goto L_3fa9ac; case 0x3fa9b4ULL: goto L_3fa9b4; case 0x3fa9bcULL: goto L_3fa9bc; case 0x3fa9c4ULL: goto L_3fa9c4; case 0x3fa9ccULL: goto L_3fa9cc; case 0x3fa9d4ULL: goto L_3fa9d4; case 0x3fa9dcULL: goto L_3fa9dc; case 0x3fa9f0ULL: goto L_3fa9f0; case 0x3fae7cULL: goto L_3fae7c; default: abort(); }  // jump table
L_3fa8f0:;
  x[22] = (uint32_t)(0x1ULL);
  goto L_3fa9f0;
L_3fa8f8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x361ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3fa92c;
  x[9] = (uint32_t)((uint32_t)x[8] + (-810));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fae7c;
  x[10] = 0x3fa924ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8f6baeUL) + (x[9] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x8f6baeUL);
  switch (x[10]) { case 0x3fa924ULL: goto L_3fa924; case 0x3fa94cULL: goto L_3fa94c; case 0x3fa954ULL: goto L_3fa954; case 0x3fa95cULL: goto L_3fa95c; case 0x3fae7cULL: goto L_3fae7c; default: abort(); }  // jump table
L_3fa924:;
  x[22] = (uint32_t)(0x12ULL);
  goto L_3fa9f0;
L_3fa92c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x362ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fa9e4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x366ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fa9ec;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x37eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fae7c;
  x[22] = (uint32_t)(0x18ULL);
  goto L_3fa9f0;
L_3fa94c:;
  x[22] = (uint32_t)(0x13ULL);
  goto L_3fa9f0;
L_3fa954:;
  x[22] = (uint32_t)(0x14ULL);
  goto L_3fa9f0;
L_3fa95c:;
  x[22] = (uint32_t)(0x15ULL);
  goto L_3fa9f0;
L_3fa964:;
  x[22] = (uint32_t)(0x6ULL);
  goto L_3fa9f0;
L_3fa96c:;
  x[22] = (uint32_t)(0x8ULL);
  goto L_3fa9f0;
L_3fa974:;
  x[22] = (uint32_t)(0x9ULL);
  goto L_3fa9f0;
L_3fa97c:;
  x[22] = (uint32_t)(0xeULL);
  goto L_3fa9f0;
L_3fa984:;
  x[22] = (uint32_t)(0x2ULL);
  goto L_3fa9f0;
L_3fa98c:;
  x[22] = (uint32_t)(0x3ULL);
  goto L_3fa9f0;
L_3fa994:;
  x[22] = (uint32_t)(0x4ULL);
  goto L_3fa9f0;
L_3fa99c:;
  x[22] = (uint32_t)(0x7ULL);
  goto L_3fa9f0;
L_3fa9a4:;
  x[22] = (uint32_t)(0xaULL);
  goto L_3fa9f0;
L_3fa9ac:;
  x[22] = (uint32_t)(0x5ULL);
  goto L_3fa9f0;
L_3fa9b4:;
  x[22] = (uint32_t)(0xcULL);
  goto L_3fa9f0;
L_3fa9bc:;
  x[22] = (uint32_t)(0xdULL);
  goto L_3fa9f0;
L_3fa9c4:;
  x[22] = (uint32_t)(0xfULL);
  goto L_3fa9f0;
L_3fa9cc:;
  x[22] = (uint32_t)(0xbULL);
  goto L_3fa9f0;
L_3fa9d4:;
  x[22] = (uint32_t)(0x10ULL);
  goto L_3fa9f0;
L_3fa9dc:;
  x[22] = (uint32_t)(0x11ULL);
  goto L_3fa9f0;
L_3fa9e4:;
  x[22] = (uint32_t)(0x16ULL);
  goto L_3fa9f0;
L_3fa9ec:;
  x[22] = (uint32_t)(0x17ULL);
L_3fa9f0:;
  x[8] = x[19] + x[22] * x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[20] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3faa20;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3faa20;
  x[8] = (uint32_t)(0x270fULL);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fac7c;
L_3faa20:;
  x[8] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3faa2c:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[19] + x[22] * x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[20] = (uint64_t)t; }
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (1812))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[20] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3faa70;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3faa70;
  x[8] = (uint32_t)(0x270fULL);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3facb0;
L_3faa70:;
  x[8] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3faa7c:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[19] + x[22] * x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[20] = (uint64_t)t; }
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (1816))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[20] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3faac0;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3faac0;
  x[8] = (uint32_t)(0x270fULL);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3face4;
L_3faac0:;
  x[8] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3faacc:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[19] + x[22] * x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[20] = (uint64_t)t; }
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (1820))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[20] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fab10;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3fab10;
  x[8] = (uint32_t)(0x270fULL);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fad18;
L_3fab10:;
  x[8] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3fab1c:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[19] + x[22] * x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[20] = (uint64_t)t; }
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (1824))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[20] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fab60;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3fab60;
  x[8] = (uint32_t)(0x270fULL);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fad4c;
L_3fab60:;
  x[8] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3fab6c:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[19] + x[22] * x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); x[20] = (uint64_t)t; }
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (1828))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[20] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fabb0;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3fabb0;
  x[8] = (uint32_t)(0x270fULL);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fad80;
L_3fabb0:;
  x[8] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3fabbc:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[19] + x[22] * x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[20] = (uint64_t)t; }
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (1832))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[20] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fac00;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3fac00;
  x[8] = (uint32_t)(0x270fULL);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fadb4;
L_3fac00:;
  x[8] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3fac0c:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[19] + x[22] * x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[20] = (uint64_t)t; }
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (1836))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[20] >> 1);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fac50;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3fac50;
  x[8] = (uint32_t)(0x270fULL);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fade8;
L_3fac50:;
  x[8] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3fac5c:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (1840))), &t, 4); }
L_3fac6c:;
  x[25] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fa8b4;
  goto L_3fa8a4;
L_3fac7c:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3faa2c;
  x[8] = 0ULL;
L_3fac90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fae1c;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fac90;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3faa2c;
L_3facb0:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3faa7c;
  x[8] = 0ULL;
L_3facc4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fae28;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3facc4;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3faa7c;
L_3face4:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3faacc;
  x[8] = 0ULL;
L_3facf8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fae34;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3facf8;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3faacc;
L_3fad18:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3fab1c;
  x[8] = 0ULL;
L_3fad2c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fae40;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fad2c;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3fab1c;
L_3fad4c:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3fab6c;
  x[8] = 0ULL;
L_3fad60:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fae4c;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fad60;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3fab6c;
L_3fad80:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3fabbc;
  x[8] = 0ULL;
L_3fad94:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fae58;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fad94;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3fabbc;
L_3fadb4:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3fac0c;
  x[8] = 0ULL;
L_3fadc8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fae64;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fadc8;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3fac0c;
L_3fade8:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3fac5c;
  x[8] = 0ULL;
L_3fadfc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fae70;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fadfc;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3fac5c;
L_3fae1c:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[21] = (uint64_t)t; }
  goto L_3faa2c;
L_3fae28:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[21] = (uint64_t)t; }
  goto L_3faa7c;
L_3fae34:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[21] = (uint64_t)t; }
  goto L_3faacc;
L_3fae40:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[21] = (uint64_t)t; }
  goto L_3fab1c;
L_3fae4c:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[21] = (uint64_t)t; }
  goto L_3fab6c;
L_3fae58:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[21] = (uint64_t)t; }
  goto L_3fabbc;
L_3fae64:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[21] = (uint64_t)t; }
  goto L_3fac0c;
L_3fae70:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[21] = (uint64_t)t; }
  goto L_3fac5c;
L_3fae7c:;
  x[20] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)(((uint32_t)x[20] >> 1) & 0x7fffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9e1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3faea4;
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19fileNoToSoundCpkIdxEi
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_3faea4;
  x[8] = (uint32_t)(0x270fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3faecc;
L_3faea4:;
  x[8] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (3000))), &t, 1); }
L_3faeb0:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (3004))), &t, 4); }
  x[20] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(~0ULL));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  x[8] = x[0] + x[23] * x[27];
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (1808))), &t, 4); }
  goto L_3fac6c;
L_3faecc:;
  x[8] = (uint32_t)(0x22b8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (3000))), &t, 1); }
  if (!fz) goto L_3faeb0;
  x[8] = 0ULL;
L_3faee0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3faf00;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x280ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3faee0;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3faeb0;
L_3faf00:;
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[0] = (uint64_t)t; }
  goto L_3faeb0;
L_3faf0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3fa82c(0x3fa82cUL, (void *)&asm_3fa82c);
