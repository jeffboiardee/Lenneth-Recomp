#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// BtlAct_initvars_init @ 0x52d9e4: translated instruction by instruction from the disassembly by matching/loop/asm2c.py
// (static data initialiser; the Ghidra decompile of it did not compile).
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x62d9e4(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

extern "C" void BtlAct_initvars_init(void) LIFT_C_LABEL("BtlAct_initvars_init");
extern "C" void BtlAct_initvars_init(void) {
  uint64_t x[31] = {0}; u128 v[32] = {0}; alignas(16) unsigned char stack[0x400];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe30UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913c50UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913c58UL)), 8); v[1] = (u128)t; }
  x[13] = (uint32_t)(0x800ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x1fa00000ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd02UL)), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fcfaUL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913c60UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd06UL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913c68UL)), 8); v[1] = (u128)t; }
  x[13] = 0x3c0fULL;
  x[13] = (x[13] & ~0xffff0000ULL) | 0xc800000ULL;
  x[11] = (uint32_t)(0x400ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52660UL)), &t, 4); }
  x[9] = (uint32_t)(0x6410ULL);
  x[13] = (x[13] & ~0xffff00000000ULL) | 0x10100000000ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd16UL)), &t, 2); }
  x[13] = (x[13] & ~0xffff000000000000ULL) | 0xc8a0000000000000ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fcf8UL)), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd18UL)), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd0eUL)), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd33UL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x913c70UL)), 8); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x1000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x20000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd4aUL)), &t, 4); }
  x[10] = 0x1e10ULL;
  x[10] = (x[10] & ~0xffff0000ULL) | 0xc800000ULL;
  x[10] = (x[10] & ~0xffff00000000ULL) | 0x10100000000ULL;
  x[10] = (x[10] & ~0xffff000000000000ULL) | 0x508e000000000000ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd57UL)), &t, 8); }
  x[10] = (uint32_t)(0x46ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd5fUL)), &t, 2); }
  x[14] = (uint32_t)(0x10001000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd26UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd6eUL)), &t, 4); }
  x[14] = 0x3c0fULL;
  x[14] = (x[14] & ~0xffff0000ULL) | 0xc800000ULL;
  x[14] = (x[14] & ~0xffff00000000ULL) | 0x10100000000ULL;
  x[8] = (uint32_t)(0x4040ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd1cUL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd40UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd64UL)), &t, 2); }
  x[11] = (uint32_t)(0x6eULL);
  x[14] = (x[14] & ~0xffff000000000000ULL) | 0x96a0000000000000ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd2aUL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd2cUL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd2dUL)), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd31UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd3bUL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd4eUL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd50UL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd51UL)), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd55UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd72UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd74UL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd75UL)), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd79UL)), &t, 2); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd7bUL)), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd1eUL)), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd42UL)), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd66UL)), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd83UL)), &t, 2); }
  return;
}

static lift_fn_register lift_reg_BtlAct_initvars_init(0x52d9e4UL, (void *)static_cast<void (*)()>(&BtlAct_initvars_init));
