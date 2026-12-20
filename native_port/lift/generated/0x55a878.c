#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field11CBackConsol20initDrawBackMessagesEv @ 0x45a878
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

static lift_x01 asm_45a878(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  sp = sp + (-4096);
  sp = sp + (-32);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[0] = (uint32_t)(0x108ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  x[8] = (uint32_t)(0x6000ULL);
  x[10] = (uint32_t)(0xc000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x442c0000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x44750000ULL);
  x[11] = (uint32_t)(0x441f0000ULL);
  x[1] = (uint32_t)(0x3e8ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[2] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3d40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModuleC1EffiffPN7cocos2d4NodeE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2984))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (3008))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (3072))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_45a990;
  x[9] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x903aa7UL);
L_45a918:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((0xffcULL << 12)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[15] = x[13] + (4);
  if (!fc) goto L_45a974;
  x[14] = (uint32_t)((uint32_t)x[14] + (16760832));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_45a978;
  x[16] = 0x45a940ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[14] << 0))), 1); x[17] = (uint64_t)t; }
  x[16] = x[16] + (x[17] << 2);
  switch (x[16]) { case 0x45a940ULL: goto L_45a940; case 0x45a964ULL: goto L_45a964; case 0x45a968ULL: goto L_45a968; case 0x45a970ULL: goto L_45a970; case 0x45a978ULL: goto L_45a978; default: abort(); }  // jump table
L_45a940:;
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (3072))), &t, 4); }
L_45a948:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13] + (4)), 4); x[14] = (uint64_t)t; }
  x[13] = x[13] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_45a948;
  x[12] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (42));
  if ((uint32_t)x[14] != 0) goto L_45a918;
  goto L_45a984;
L_45a964:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 4); x[10] = (uint64_t)t; }
L_45a968:;
  x[15] = x[13] + (8);
  goto L_45a978;
L_45a970:;
  x[15] = x[13] + (8);
L_45a974:;
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
L_45a978:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[14] = (uint64_t)t; }
  x[13] = x[15];
  if ((uint32_t)x[14] != 0) goto L_45a918;
L_45a984:;
  if ((uint32_t)x[12] == 0) goto L_45a994;
  x[9] = (uint32_t)(0x2aULL);
  goto L_45a998;
L_45a990:;
  x[8] = (uint32_t)(0ULL);
L_45a994:;
  x[9] = (uint32_t)(0ULL);
L_45a998:;
  x[25] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4604UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule19setScrollAreaHeightEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2984))), 8); x[28] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b349cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager19convFontShadowColorEi
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = sp + (16);
  x[2] = (uint32_t)(0x1000ULL);
  x[1] = (uint32_t)(0ULL);
  x[23] = sp + (16);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_45ab70;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (4))), &t, 4); }
  x[27] = 0ULL;
  x[22] = (uint32_t)(0xffffffULL);
  x[24] = (uint32_t)(0x2aULL);
  x[26] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (8))), &t, 8); }
  x[25] = (uint64_t)&LIFT_DATA_AT(0x903ab6UL);
  goto L_45aa20;
L_45a9f8:;
  x[1] = x[23] + x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess9toUtf8StrEjPc
  x[0] = sp + (16);
  x[1] = (uint32_t)(0x1000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd880UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // __strlen_chk
  x[27] = x[0];
  x[26] = (uint32_t)(0ULL);
L_45aa14:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[0] = (uint64_t)t; }
  x[28] = x[20];
  if ((uint32_t)x[0] == 0) goto L_45ab44;
L_45aa20:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((0xffcULL << 12)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[20] = x[28] + (4);
  if (!fc) goto L_45aa78;
  x[8] = (uint32_t)((uint32_t)x[0] + (16760832));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_45aa14;
  x[9] = 0x45aa14ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x45aa14ULL: goto L_45aa14; case 0x45aa48ULL: goto L_45aa48; case 0x45aa90ULL: goto L_45aa90; case 0x45aaacULL: goto L_45aaac; case 0x45aaf4ULL: goto L_45aaf4; case 0x45ab18ULL: goto L_45ab18; default: abort(); }  // jump table
L_45aa48:;
  x[8] = (uint32_t)(0x43500000ULL);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  x[3] = sp + (16);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45b1fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11CBackConsol12createFLabelEffjjPKc
  x[27] = 0ULL;
  x[24] = (uint32_t)((uint32_t)x[24] + (42));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (16))), &t, 1); }
  goto L_45aa14;
L_45aa78:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[26] & (uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_45a9f8;
  x[26] = (uint32_t)(0x1ULL);
  goto L_45aa14;
L_45aa90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 4); x[3] = (uint64_t)t; }
  x[20] = x[28] + (8);
  x[0] = x[23] + x[27];
  x[1] = 0xffffffffffffffffULL;
  x[2] = (uint64_t)&LIFT_DATA_AT(0x903affUL);
  goto L_45ab0c;
L_45aaac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[20] = x[28] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3404UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager13convFontColorEib
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b349cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager19convFontShadowColorEi
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[23] + x[27];
  x[1] = 0xffffffffffffffffULL;
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x903b0fUL);
  goto L_45ab0c;
L_45aaf4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 4); x[3] = (uint64_t)t; }
  x[20] = x[28] + (8);
  x[0] = x[23] + x[27];
  x[1] = 0xffffffffffffffffULL;
  x[2] = (uint64_t)&LIFT_DATA_AT(0x903b07UL);
L_45ab0c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45932cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_45932c
  x[27] = x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0);
  goto L_45aa14;
L_45ab18:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[0] = x[23] + x[27];
  x[1] = 0xffffffffffffffffULL;
  x[8] = x[19] + (x[8] << 5);
  x[3] = x[8] + (91);
  x[20] = x[28] + (8);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45932cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_45932c
  x[27] = x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0);
  goto L_45aa14;
L_45ab44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[25] = (uint64_t)t; }
  if (x[27] == 0) goto L_45ab70;
  x[8] = (uint32_t)(0x43500000ULL);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  x[3] = sp + (16);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45b1fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11CBackConsol12createFLabelEffjjPKc
L_45ab70:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (3008))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[25]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b5260UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule14setForceScrollEf
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_45abb0;
  sp = sp + (4096);
  sp = sp + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_45abb0:;
  abort();
  x[19] = x[0];
  x[0] = x[21];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_45a878(0x45a878UL, (void *)&asm_45a878);
