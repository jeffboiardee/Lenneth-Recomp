#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap15SeqEventScanSubEPNS_8MAINWORKEii @ 0x4d4870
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

static lift_x01 asm_4d4870(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[8] = (uint32_t)(0x40aeULL);
  { int8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[8] << 0))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4d4b58;
  x[9] = (uint32_t)(0x409eULL);
  x[21] = x[0] + x[9];
  x[9] = 0x4d48b8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9116c3UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[9] = x[9] + (x[11] << 2);
  x[19] = x[0];
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x9116c3UL);
  switch (x[9]) { case 0x4d48b8ULL: goto L_4d48b8; case 0x4d48d0ULL: goto L_4d48d0; case 0x4d48f4ULL: goto L_4d48f4; case 0x4d490cULL: goto L_4d490c; case 0x4d4914ULL: goto L_4d4914; case 0x4d4920ULL: goto L_4d4920; case 0x4d4924ULL: goto L_4d4924; case 0x4d4950ULL: goto L_4d4950; case 0x4d4960ULL: goto L_4d4960; case 0x4d4974ULL: goto L_4d4974; case 0x4d4988ULL: goto L_4d4988; case 0x4d4990ULL: goto L_4d4990; case 0x4d49b0ULL: goto L_4d49b0; case 0x4d49bcULL: goto L_4d49bc; case 0x4d49d4ULL: goto L_4d49d4; case 0x4d49f0ULL: goto L_4d49f0; case 0x4d4a00ULL: goto L_4d4a00; case 0x4d4a0cULL: goto L_4d4a0c; case 0x4d4a1cULL: goto L_4d4a1c; case 0x4d4a3cULL: goto L_4d4a3c; case 0x4d4a74ULL: goto L_4d4a74; case 0x4d4a7cULL: goto L_4d4a7c; case 0x4d4ab0ULL: goto L_4d4ab0; case 0x4d4ae4ULL: goto L_4d4ae4; case 0x4d4b64ULL: goto L_4d4b64; default: abort(); }  // jump table
L_4d48b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (33))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cefdcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap12GetScanMusicEi
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[21]), &t, 2); }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xffffULL);
  x[1] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e07a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11ReqFileReadEiNS_11WM_READTYPEE
L_4d48d0:;
  x[0] = (uint32_t)(0x12c0ULL);
  x[1] = (uint32_t)(0x3ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e07a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11ReqFileReadEiNS_11WM_READTYPEE
  x[0] = (uint32_t)(0x12c1ULL);
  x[1] = (uint32_t)(0x3ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e07a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11ReqFileReadEiNS_11WM_READTYPEE
  x[0] = (uint32_t)(0x5aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0158UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap12MusicFadeOutEi
  goto L_4d4a9c;
L_4d48f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (899))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4d4b58;
  if ((uint32_t)x[2] == 0) goto L_4d4918;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d3840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap13ReqCameraMoveEv
  x[8] = (uint32_t)(0x380ULL);
  x[9] = (uint32_t)(0x10ULL);
L_4d490c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (870))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (882))), &t, 2); }
L_4d4914:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[8] = (uint64_t)t; }
L_4d4918:;
  x[0] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (22))), &t, 2); }
L_4d4920:;
  goto L_4d4aa4;
L_4d4924:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (899))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4d4b58;
  x[20] = (uint32_t)((uint32_t)x[1]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0170UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap13ChkExistMusicEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4d4b58;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16520))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4df840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap7ReqMoveEPNS_8CHARWORKEs
L_4d4950:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (18))), &t, 1); }
  goto L_4d4aa4;
L_4d4960:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4d4b58;
  x[0] = (uint32_t)(0x12c2ULL);
  x[1] = (uint32_t)(0x3ULL);
L_4d4974:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e07a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11ReqFileReadEiNS_11WM_READTYPEE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (33))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e1354UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap12ReqScanVoiceEi
  x[8] = (uint32_t)(0xfdULL);
  x[0] = (uint32_t)(0ULL);
L_4d4988:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (896))), &t, 1); }
  goto L_4d4aa0;
L_4d4990:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4d4b58;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e08f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11ChgReadTypeEiNS_11WM_READTYPEE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
L_4d49b0:;
  x[0] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (4))), &t, 2); }
  goto L_4d4aa4;
L_4d49bc:;
  x[0] = (uint32_t)(0x3030ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x300000ULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x30ULL);
  x[3] = (uint32_t)(0x702ULL);
  goto L_4d4a34;
L_4d49d4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d1f80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap9ChkFadeOKEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4d4b58;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e13a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap14StartScanVoiceEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (17))), &t, 1); }
  goto L_4d4aa4;
L_4d49f0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d46b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap15SeqValkyrieDispEPNS_8MAINWORKE
  if ((uint32_t)x[0] != 0) goto L_4d4a9c;
  goto L_4d4b5c;
L_4d4a00:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e13c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap16ChkScanVoiceReadEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4d4a9c;
  goto L_4d4b58;
L_4d4a0c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d47e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap15SeqWorldMapReadEPNS_8MAINWORKE
  if ((uint32_t)x[0] != 0) goto L_4d4a9c;
  goto L_4d4b5c;
L_4d4a1c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e13dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap16ChkScanVoicePlayEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4d4b58;
  x[0] = (uint32_t)(0xffffffULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x20ULL);
  x[3] = (uint32_t)(0x705ULL);
L_4d4a34:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d1e68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap13ReqFadeNormalEjiii
  goto L_4d4a9c;
L_4d4a3c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d1f80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap9ChkFadeOKEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4d4b58;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d22e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap7EndFadeEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (33))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4d4a60;
  x[0] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0xbULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4df740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap8CharMakeENS_5WM_CDENS_5WM_CMEi
L_4d4a60:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (896))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[0] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (24))), &t, 2); }
L_4d4a74:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (18))), &t, 1); }
  goto L_4d4aa4;
L_4d4a7c:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4d4a90;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (33))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4d4b58;
L_4d4a90:;
  x[0] = (uint32_t)(0x12bfULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e07a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11ReqFileReadEiNS_11WM_READTYPEE
L_4d4a9c:;
  x[0] = (uint32_t)(0ULL);
L_4d4aa0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[8] = (uint64_t)t; }
L_4d4aa4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4d4aa8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 1); }
  goto L_4d4b5c;
L_4d4ab0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (33))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4d4ad0;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d1d98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap15CtrlInput_MsgGoEi
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0ULL);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4d4b5c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[8] = (uint64_t)t; }
L_4d4ad0:;
  x[9] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (18))), &t, 1); }
  goto L_4d4aa8;
L_4d4ae4:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4d4af8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (33))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4d4b58;
L_4d4af8:;
  x[0] = (uint32_t)(0x12bfULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e09c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap9ChkReadOKEi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4d4b58;
  x[0] = (uint32_t)(0x5aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0158UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap12MusicFadeOutEi
  x[0] = (uint32_t)(0x12bfULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0c1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11GetReadAddrEii
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e2c38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap15DockingFileLoadEPKvj
  x[0] = (uint32_t)(0x12bfULL);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0d90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11EndFileReadEii
  x[8] = (uint32_t)(0x7ULL);
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (18))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (896))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (33))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4d4b4c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cf990UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap8EventIncEi
L_4d4b4c:;
  x[0] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (16))), &t, 1); }
  goto L_4d4b5c;
L_4d4b58:;
  x[0] = (uint32_t)(0ULL);
L_4d4b5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
L_4d4b64:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4d4870(0x4d4870UL, (void *)&asm_4d4870);
