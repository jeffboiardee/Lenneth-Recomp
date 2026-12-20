#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z11SeqTalkPlayPN7GodCamp8MAINWORKE @ 0x4b47f4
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

static lift_x01 asm_4b47f4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  x[8] = (uint32_t)(0x322dULL);
  x[20] = x[0] + x[8];
  { int8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (6));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x16ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4b4f9c;
  x[10] = (uint32_t)(0x31abULL);
  x[12] = 0x4b4840ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90f972UL) + (x[9] << 1))), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[19] = x[0];
  x[21] = x[0] + x[10];
  x[11] = (uint64_t)&LIFT_DATA_AT(0x90f972UL);
  switch (x[12]) { case 0x4b4840ULL: goto L_4b4840; case 0x4b4874ULL: goto L_4b4874; case 0x4b4880ULL: goto L_4b4880; case 0x4b4894ULL: goto L_4b4894; case 0x4b48c0ULL: goto L_4b48c0; case 0x4b4930ULL: goto L_4b4930; case 0x4b49acULL: goto L_4b49ac; case 0x4b49b4ULL: goto L_4b49b4; case 0x4b49dcULL: goto L_4b49dc; case 0x4b4a4cULL: goto L_4b4a4c; case 0x4b4a68ULL: goto L_4b4a68; case 0x4b4a78ULL: goto L_4b4a78; case 0x4b4a88ULL: goto L_4b4a88; case 0x4b4ae4ULL: goto L_4b4ae4; case 0x4b4b0cULL: goto L_4b4b0c; case 0x4b4b68ULL: goto L_4b4b68; case 0x4b4b94ULL: goto L_4b4b94; case 0x4b4bd4ULL: goto L_4b4bd4; case 0x4b4be4ULL: goto L_4b4be4; case 0x4b4c54ULL: goto L_4b4c54; case 0x4b4c78ULL: goto L_4b4c78; case 0x4b4cc8ULL: goto L_4b4cc8; case 0x4b4cf0ULL: goto L_4b4cf0; default: abort(); }  // jump table
L_4b4840:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ChkBackOnEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (148))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4b4868;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0c00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp13ChkExistMusicEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4b4f9c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (103))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b128cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11ChgReadTypeEii
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (148))), &t, 1); }
L_4b4868:;
  x[0] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[20]), &t, 1); }
  goto L_4b4fa0;
L_4b4874:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae23cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ReqBackOnEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4b48b8;
  goto L_4b4f9c;
L_4b4880:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae29cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ChkBackOffEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  x[0] = (uint32_t)(0x12efULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae1e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11ReqBackReadEi
  goto L_4b48b8;
L_4b4894:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aebb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ChkFaceOffEi
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0ULL);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4b4fa0;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aebb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ChkFaceOffEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae268UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqBackOffEv
L_4b48b8:;
  x[0] = (uint32_t)(0ULL);
  goto L_4b499c;
L_4b48c0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0c28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11SoundEffectEii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (103))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ecULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4b4904;
  x[0] = (uint32_t)(0x5aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0be8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12MusicFadeOutEi
  x[8] = (uint32_t)(0x8ecULL);
  x[0] = (uint32_t)(0x8ecULL);
  x[1] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (103))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b113cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11ReqFileReadEii
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (148))), &t, 1); }
L_4b4904:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aeb68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqFaceOffEi
  x[0] = (uint32_t)(0x1ULL);
  x[19] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aeb68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqFaceOffEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (130))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[21] + (132))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (130))), &t, 1); }
  goto L_4b4fa0;
L_4b4930:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12800))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12792))), 8); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x2ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[21] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4968;
  x[8] = (uint32_t)(0x40ULL);
  x[9] = (uint32_t)(0xb0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
L_4b4968:;
  x[0] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)(0xfULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4984;
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[0] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[0] + (44))) + 4), &t, 4); }
L_4b4984:;
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0c28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11SoundEffectEii
  x[8] = (uint32_t)(0x10ULL);
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12812))), &t, 4); }
L_4b499c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  goto L_4b4fa0;
L_4b49ac:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae268UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqBackOffEv
  goto L_4b4c40;
L_4b49b4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae29cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ChkBackOffEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (107))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4be90cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12PGetTalkDatai
  x[8] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (12792))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (130))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (109))), &t, 2); }
  goto L_4b4b88;
L_4b49dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12792))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (109))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] << 2;
  x[11] = (uint32_t)((uint32_t)x[8] + (1));
  x[12] = x[9] + x[10];
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[19] + (12800))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (109))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (132))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4b4f9c;
  x[12] = 0x4b4a28ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90f9a6UL) + (x[10] << 1))), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x90f9a6UL);
  switch (x[12]) { case 0x4b4a28ULL: goto L_4b4a28; case 0x4b4ee0ULL: goto L_4b4ee0; case 0x4b4eecULL: goto L_4b4eec; case 0x4b4efcULL: goto L_4b4efc; case 0x4b4f0cULL: goto L_4b4f0c; case 0x4b4f1cULL: goto L_4b4f1c; case 0x4b4f2cULL: goto L_4b4f2c; case 0x4b4f34ULL: goto L_4b4f34; case 0x4b4f48ULL: goto L_4b4f48; case 0x4b4f6cULL: goto L_4b4f6c; case 0x4b4f80ULL: goto L_4b4f80; default: abort(); }  // jump table
L_4b4a28:;
  x[0] = (uint32_t)(0x5aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0be8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12MusicFadeOutEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12800))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x4ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (103))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b113cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11ReqFileReadEii
  x[8] = (uint32_t)(0x3ULL);
  goto L_4b4f60;
L_4b4a4c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0c00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp13ChkExistMusicEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4b4f9c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (103))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b128cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11ChgReadTypeEii
  x[0] = (uint32_t)(0ULL);
  goto L_4b4b84;
L_4b4a68:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (103))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b1360UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ChkReadOKEi
  if ((uint32_t)x[0] != 0) goto L_4b4ce8;
  goto L_4b4fa0;
L_4b4a78:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9768UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8ChkMsgOKEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9780UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10EndMsgFuncEv
  goto L_4b4ce8;
L_4b4a88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12800))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[21] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4ab8;
  x[8] = (uint32_t)(0x40ULL);
  x[9] = (uint32_t)(0xc0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
L_4b4ab8:;
  x[0] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)(0xfULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4ad4;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_4b4ad4:;
  x[8] = (uint32_t)(0x10ULL);
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12812))), &t, 4); }
  goto L_4b4c44;
L_4b4ae4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x10ULL);
  x[10] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (132))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12812))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (130))), &t, 1); }
  goto L_4b4fa0;
L_4b4b0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12800))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x2ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[21] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4b3c;
  x[8] = (uint32_t)(0x30ULL);
  x[9] = (uint32_t)(0xc0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
L_4b4b3c:;
  x[0] = (uint32_t)(0xdULL);
  x[1] = (uint32_t)(0x10ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4b5c;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_4b4b5c:;
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[19] + (12812))), &t, 4); }
  goto L_4b4c44;
L_4b4b68:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (132))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12812))), &t, 4); }
L_4b4b84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (130))), 1); x[8] = (uint64_t)t; }
L_4b4b88:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (130))), &t, 1); }
  goto L_4b4fa0;
L_4b4b94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12800))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x12ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4638UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 2); x[19] = (uint64_t)t; }
  if ((uint32_t)x[19] != 0) goto L_4b4c14;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x322fULL);
  x[10] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_4b4c40;
L_4b4bd4:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (132))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4b4f9c;
  goto L_4b4c60;
L_4b4be4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12800))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[19] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4c14;
  x[8] = (uint32_t)(0x30ULL);
  x[9] = (uint32_t)(0xc0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
L_4b4c14:;
  x[0] = (uint32_t)(0xeULL);
  x[1] = (uint32_t)(0x11ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4c40;
  x[8] = (uint32_t)(0x30ULL);
  x[9] = (uint32_t)(0xc0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_4b4c40:;
  x[0] = (uint32_t)(0ULL);
L_4b4c44:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  goto L_4b4fa0;
L_4b4c54:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (132))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4b4f9c;
L_4b4c60:;
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x10ULL);
  x[9] = (uint32_t)(0x2ULL);
L_4b4c6c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12812))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 1); }
  goto L_4b4fa0;
L_4b4c78:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (131))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4b4f9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12800))), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[20] = (uint64_t)t; }
  x[11] = 0x4b4ca8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90f9a0UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[22] = x[20] + (-1);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x90f9a0UL);
  switch (x[11]) { case 0x4b4ca8ULL: goto L_4b4ca8; case 0x4b4d58ULL: goto L_4b4d58; case 0x4b4d64ULL: goto L_4b4d64; case 0x4b4e74ULL: goto L_4b4e74; case 0x4b4ec0ULL: goto L_4b4ec0; default: abort(); }  // jump table
L_4b4ca8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4638UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x12ULL);
  x[8] = x[9] + x[22] * x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae1e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11ReqBackReadEi
  if ((uint32_t)x[0] != 0) goto L_4b4eac;
  goto L_4b4fa0;
L_4b4cc8:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aebb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ChkFaceOffEi
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0ULL);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4b4fa0;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aebb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ChkFaceOffEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
L_4b4ce8:;
  x[8] = (uint32_t)(0x2ULL);
  goto L_4b4d4c;
L_4b4cf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12800))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[19] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4d20;
  x[8] = (uint32_t)(0x40ULL);
  x[9] = (uint32_t)(0xb0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
L_4b4d20:;
  x[0] = (uint32_t)(0xfULL);
  x[1] = (uint32_t)(0x12ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b4d3c;
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_4b4d3c:;
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0c28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11SoundEffectEii
  x[8] = (uint32_t)(0xfeULL);
L_4b4d4c:;
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  goto L_4b4fa0;
L_4b4d58:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae23cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ReqBackOnEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  goto L_4b4eac;
L_4b4d64:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ChkBackOnEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4638UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x12ULL);
  x[14] = x[22] * x[11];
  x[13] = (uint32_t)(0x1d16ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (x[14] << 0))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = x[21] + (4);
  x[11] = x[19] + x[13];
  x[13] = (uint32_t)(0x120ULL);
  x[14] = (uint32_t)(0x1ULL);
  x[15] = (uint32_t)(0x34ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90f9bcUL)), 1); x[17] = (uint64_t)t; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x90f9bcUL);
  x[16] = (uint64_t)&LIFT_DATA_AT(0x90f9d3UL);
  if ((uint32_t)x[17] == 0) goto L_4b4dd4;
L_4b4db4:;
  x[17] = (uint32_t)((uint32_t)x[17] + (19));
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)(x[9]), &t, 1); }
L_4b4dbc:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (1);
  x[9] = x[9] + (1);
  if (fz) goto L_4b4fb0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[17] = (uint64_t)t; }
  if ((uint32_t)x[17] != 0) goto L_4b4db4;
L_4b4dd4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x12ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  if ((!fz && fn == fv)) goto L_4b4dbc;
  x[0] = (uint32_t)((uint32_t)x[8] + (1));
  x[17] = x[11] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (-2))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_4b4e18;
  goto L_4b4e00;
L_4b4df8:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4b4e64;
L_4b4e00:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[17] + (288);
  if (fz) goto L_4b4e6c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (-2))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4b4e00;
L_4b4e18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (1))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_4b4e00;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4b4e4c;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4b4e64;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b4df8;
  x[1] = (uint32_t)((uint32_t)x[1] | 0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b4e00;
  goto L_4b4e64;
L_4b4e4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4b4e00;
  x[1] = (uint32_t)((uint32_t)x[14] << ((uint32_t)x[1] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[1]) & (uint32_t)((uint32_t)x[15]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4b4e00;
L_4b4e64:;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[9]), &t, 1); }
  goto L_4b4dbc;
L_4b4e6c:;
  x[8] = (uint32_t)(0x13ULL);
  goto L_4b4dbc;
L_4b4e74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (149))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x31afULL);
  x[10] = x[19] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4b4fd8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (150))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (149))), &t, 1); }
  x[9] = (uint32_t)(0x1193ULL);
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (150))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] << 1));
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b8e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqMsgFuncEi
L_4b4eac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (131))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (131))), &t, 1); }
  goto L_4b4fa0;
L_4b4ec0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9768UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8ChkMsgOKEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b4f9c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9780UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10EndMsgFuncEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (131))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (131))), &t, 1); }
  goto L_4b4fa0;
L_4b4ee0:;
  x[8] = x[9] + (x[8] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[0] = (uint64_t)t; }
  goto L_4b4f90;
L_4b4eec:;
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x10ULL);
  x[9] = (uint32_t)(0x6ULL);
  goto L_4b4c6c;
L_4b4efc:;
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x10ULL);
  x[9] = (uint32_t)(0xffULL);
  goto L_4b4c6c;
L_4b4f0c:;
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x10ULL);
  x[9] = (uint32_t)(0x8ULL);
  goto L_4b4c6c;
L_4b4f1c:;
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x10ULL);
  x[9] = (uint32_t)(0xcULL);
  goto L_4b4c6c;
L_4b4f2c:;
  x[8] = (uint32_t)(0xeULL);
  goto L_4b4d4c;
L_4b4f34:;
  x[8] = (uint32_t)(0x10ULL);
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12812))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  goto L_4b4fa0;
L_4b4f48:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x104fULL);
  x[0] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b8e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqMsgFuncEi
  x[8] = (uint32_t)(0x5ULL);
L_4b4f60:;
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (130))), &t, 1); }
  goto L_4b4fa0;
L_4b4f6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b4f9c;
  x[0] = (uint32_t)(0x108bULL);
  goto L_4b4f90;
L_4b4f80:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b4f9c;
  x[0] = (uint32_t)(0x10faULL);
L_4b4f90:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b8e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqMsgFuncEi
  x[8] = (uint32_t)(0x5ULL);
  goto L_4b4d4c;
L_4b4f9c:;
  x[0] = (uint32_t)(0ULL);
L_4b4fa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_4b4fb0:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (149))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (131))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (150))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] + (1));
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (131))), &t, 1); }
  goto L_4b4fa0;
L_4b4fd8:;
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (131))), &t, 1); }
  goto L_4b4b88;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4b47f4(0x4b47f4UL, (void *)&asm_4b47f4);
