#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// BtlAtEfc_initvars_init @ 0x50a110: translated instruction by instruction from the disassembly by matching/loop/asm2c.py
// (static data initialiser; the Ghidra decompile of it did not compile).
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x60a110(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

extern "C" void BtlAtEfc_initvars_init(void) LIFT_C_LABEL("BtlAtEfc_initvars_init");
extern "C" void BtlAtEfc_initvars_init(void) {
  uint64_t x[31] = {0}; u128 v[32] = {0}; alignas(16) unsigned char stack[0x400];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  x[14] = 0x280fULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9129f0UL)), 8); v[0] = (u128)t; }
  x[14] = (x[14] & ~0xffff0000ULL) | 0x18050000ULL;
  x[14] = (x[14] & ~0xffff00000000ULL) | 0x10100000000ULL;
  x[14] = (x[14] & ~0xffff000000000000ULL) | 0x80000000000000ULL;
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f95fUL)), &t, 8); }
  x[14] = 0x280fULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f94aUL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9129f8UL)), 8); v[0] = (u128)t; }
  x[11] = (uint32_t)(0x1000ULL);
  x[14] = (x[14] & ~0xffff0000ULL) | 0x3060000ULL;
  x[9] = (uint32_t)(0x400ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x1d480000ULL);
  x[12] = (uint32_t)(0xc050ULL);
  x[13] = (uint32_t)(0x70ULL);
  x[15] = (uint32_t)(0x78ULL);
  x[14] = (x[14] & ~0xffff00000000ULL) | 0x40100000000ULL;
  x[14] = (x[14] & ~0xffff000000000000ULL) | 0x80000000000000ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f948UL)), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f952UL)), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f956UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f958UL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f959UL)), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f95dUL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f967UL)), &t, 2); }
  x[8] = (uint32_t)(0x64ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f96cUL)), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f976UL)), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f97aUL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f97cUL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f97dUL)), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f981UL)), &t, 2); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f983UL)), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f98bUL)), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f96eUL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x912a00UL)), 8); v[0] = (u128)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9afUL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f990UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9b4UL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f90UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f992UL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x912a08UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[19] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f99aUL)), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f99eUL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9a0UL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9a1UL)), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9a5UL)), &t, 2); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9a7UL)), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9beUL)), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9c2UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9c4UL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9c5UL)), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9c9UL)), &t, 2); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9cbUL)), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9b6UL)), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0f9d3UL)), &t, 2); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xb0f990UL);
  x[16] = (uint64_t)&LIFT_DATA_AT(0xb0f9b4UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0x912000UL);
  if (x[19] == 0) goto L_50a248;
  x[0] = x[19];
  x[0] = (uint64_t)lift_fcall(0x3f7f3cUL, x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN9XpPictureD1Ev
  x[0] = x[19];
  lift_delete((void *)x[0]);
L_50a248:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return;
}

static lift_fn_register lift_reg_BtlAtEfc_initvars_init(0x50a110UL, (void *)static_cast<void (*)()>(&BtlAtEfc_initvars_init));
