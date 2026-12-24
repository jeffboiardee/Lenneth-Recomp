#pragma once

// Types and helpers used by Ghidra's C output that have no C++ equivalent.
// Included by every file generated from analysis/boot_decomp/.

#include <cstdint>
#include <type_traits>

typedef uint8_t byte;
typedef uint8_t undefined;
typedef uint8_t undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined3;
typedef uint32_t uint3;
typedef uint32_t undefined4;
typedef uint64_t undefined7;
typedef uint64_t undefined8;
typedef uint64_t ulong;
typedef uint32_t uint;
typedef uint16_t ushort;
typedef uint8_t uchar;
// Ghidra's untyped code pointer. Calls return a word, so results can be used as values.
typedef long (*code)(...);
typedef unsigned long long ulonglong;
#if defined(__APPLE__) || defined(_WIN32)
#include <pthread.h>
#elif !defined(__ANDROID__)
typedef unsigned int pthread_key_t;
#endif
// Ghidra's sized scalars that only appear as casts or stored values. int6 and undefined5 are
// widened to 8 bytes; the extra bytes are never observed where these names occur.
typedef uint64_t qword;
typedef int64_t int6;
typedef uint64_t undefined5;
// Ghidra's 6-byte scalar; widened like int6 and undefined5.
typedef uint64_t uint6;
// Opaque libc++ and Cocos internal node types; only ever used through pointers.
struct _TexParams;
struct _listEntry;
struct pair_conflict;
struct __tree_end_node;
// Opaque JNI types and the Cocos self-type placeholder; only ever used through pointers.
struct __jmp_buf_tag;
struct _jclass;
struct _jobject;
struct _jmethodID;
struct function;
struct cocos2d_Self;

// Stack protector canary base. The lifted code reads it through tpidr_el0.
extern uint64_t lift_tls_canary[32];
#define tpidr_el0 (reinterpret_cast<intptr_t>(lift_tls_canary))

// Ghidra's absolute value of a lane difference (per-lane unsigned absolute difference).
static inline int MP_INT_ABS(int x) { return x < 0 ? -x : x; }

// Ghidra pseudo-functions for partial-register and concatenation idioms.
#define CONCAT31(hi, lo) ((uint32_t)(((uint32_t)(hi) << 8) | (uint8_t)(lo)))
#define CONCAT11(hi, lo) ((uint16_t)(((uint16_t)(hi) << 8) | (uint8_t)(lo)))
// Ghidra's CONCAT is a bit concatenation. A float half (Ghidra packs Vec2/Size/scale pairs this way) must keep its
// IEEE bits; a plain integer cast would convert it by value (1.0f -> 1, read back as 1.4e-45).
template <typename T>
static inline uint32_t lift_concat_bits32(T v) {
    if constexpr (std::is_floating_point<T>::value) {
        float f = static_cast<float>(v);
        uint32_t u;
        __builtin_memcpy(&u, &f, 4);
        return u;
    } else {
        return static_cast<uint32_t>(v);
    }
}
#define CONCAT44(hi, lo) ((uint64_t)(((uint64_t)lift_concat_bits32(hi) << 32) | (uint64_t)lift_concat_bits32(lo)))
// Bit views of the halves of a 64-bit register pair as float (Ghidra prints these as (float)x / (float)(x >> 32)).
static inline float lift_f32lo(uint64_t v) { uint32_t u = (uint32_t)v; float f; __builtin_memcpy(&f, &u, 4); return f; }
static inline float lift_f32hi(uint64_t v) { return lift_f32lo(v >> 32); }
// CONCATab joins an a-byte high part with a b-byte low part into a word.
#define LIFT_CONCAT(hi, lo, bytes) \
    ((uint64_t)((((uint64_t)(hi)) << (8 * (bytes))) | ((uint64_t)(lo) & ((1ULL << (8 * (bytes))) - 1))))
#define CONCAT12(hi, lo) LIFT_CONCAT(hi, lo, 2)
#define CONCAT13(hi, lo) LIFT_CONCAT(hi, lo, 3)
#define CONCAT14(hi, lo) LIFT_CONCAT(hi, lo, 4)
#define CONCAT15(hi, lo) LIFT_CONCAT(hi, lo, 5)
#define CONCAT16(hi, lo) LIFT_CONCAT(hi, lo, 6)
#define CONCAT17(hi, lo) LIFT_CONCAT(hi, lo, 7)
#define CONCAT21(hi, lo) LIFT_CONCAT(hi, lo, 1)
#define CONCAT22(hi, lo) LIFT_CONCAT(hi, lo, 2)
#define CONCAT23(hi, lo) LIFT_CONCAT(hi, lo, 3)
#define CONCAT24(hi, lo) LIFT_CONCAT(hi, lo, 4)
#define CONCAT25(hi, lo) LIFT_CONCAT(hi, lo, 5)
#define CONCAT26(hi, lo) LIFT_CONCAT(hi, lo, 6)
#define CONCAT32(hi, lo) LIFT_CONCAT(hi, lo, 2)
#define CONCAT33(hi, lo) LIFT_CONCAT(hi, lo, 3)
#define CONCAT34(hi, lo) LIFT_CONCAT(hi, lo, 4)
#define CONCAT35(hi, lo) LIFT_CONCAT(hi, lo, 5)
#define CONCAT41(hi, lo) LIFT_CONCAT(hi, lo, 1)
#define CONCAT42(hi, lo) LIFT_CONCAT(hi, lo, 2)
#define CONCAT43(hi, lo) LIFT_CONCAT(hi, lo, 3)
#define CONCAT51(hi, lo) LIFT_CONCAT(hi, lo, 1)
#define CONCAT52(hi, lo) LIFT_CONCAT(hi, lo, 2)
#define CONCAT53(hi, lo) LIFT_CONCAT(hi, lo, 3)
#define CONCAT61(hi, lo) LIFT_CONCAT(hi, lo, 1)
#define CONCAT62(hi, lo) LIFT_CONCAT(hi, lo, 2)
#define CONCAT71(hi, lo) LIFT_CONCAT(hi, lo, 1)
#define POPCOUNT(x) ((int)__builtin_popcountll((unsigned long long)(x)))
// Ghidra's absolute-value intrinsic; works for both integer and floating operands.
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define SUB81(x, off) ((uint8_t)((uint64_t)(x) >> ((off) * 8)))
#define SUB41(x, off) ((uint8_t)((uint32_t)(x) >> ((off) * 8)))
// Thread-local stack-guard word that Ghidra prints as a register; this build has no stack guard.
#define register0x00000008 0ul

// 128-bit NEON register. Lanes are accessed by byte offset and size through LIFT_LANE.
struct lift_vreg {
    unsigned char bytes[16];
    // A NEON result used as a scalar (Ghidra's 64-bit form) reads the low 8 bytes.
    operator unsigned long long() const {
        unsigned long long v;
        __builtin_memcpy(&v, bytes, 8);
        return v;
    }
};
template <unsigned N> struct lift_lane_type;
template <> struct lift_lane_type<1> { typedef uint8_t type; };
template <> struct lift_lane_type<2> { typedef uint16_t type; };
template <> struct lift_lane_type<4> { typedef uint32_t type; };
template <> struct lift_lane_type<8> { typedef uint64_t type; };
#define LIFT_LANE(v, off, sz) (*(lift_lane_type<(sz)>::type *)((unsigned char *)&(v) + (off)))
// Writes the low sz bytes of val at byte off, for Ghidra's odd-sized partial writes such as "auVarN._9_3_ = 0".
// The destination is any byte-array register, which Ghidra declares as either lift_vreg or undefined1 [N].
template <typename D, typename T>
static inline void lift_vreg_write_part(D &v, unsigned off, unsigned sz, T val) {
    unsigned char *dst = reinterpret_cast<unsigned char *>(&v);
    const unsigned char *src = reinterpret_cast<const unsigned char *>(&val);
    for (unsigned i = 0; i < sz; i++) dst[off + i] = src[i];
}
// Reads sz (at most 8) bytes at byte off, for Ghidra's partial reads such as "auVarN._8_5_".
template <typename D>
static inline uint64_t lift_vreg_read_part(const D &v, unsigned off, unsigned sz) {
    uint64_t r = 0;
    __builtin_memcpy(&r, reinterpret_cast<const unsigned char *>(&v) + off, sz);
    return r;
}
// SUB84(x, off): the 4-byte lane at byte offset off of an 8-byte value.
static inline uint32_t SUB84(uint64_t x, int off) { return (uint32_t)(x >> (8 * off)); }
// ZEXT416 zero-extends a 32-bit scalar into a register.
static inline lift_vreg ZEXT416(uint32_t x) {
    lift_vreg v = {};
    for (int i = 0; i < 4; i++) v.bytes[i] = (unsigned char)(x >> (8 * i));
    return v;
}
// ZEXT816 zero-extends a scalar into a register.
static inline lift_vreg ZEXT816(uint64_t x) {
    lift_vreg v = {};
    for (int i = 0; i < 8; i++) v.bytes[i] = (unsigned char)(x >> (8 * i));
    return v;
}

// Two-register AArch64 TBL: indices 0-15 read the first table register, 16-31 read the second, others give zero.
static inline lift_vreg a64_TBL(lift_vreg t0, lift_vreg t1, lift_vreg idx) {
    lift_vreg out = {};
    for (int i = 0; i < 16; i++) {
        unsigned k = idx.bytes[i];
        if (k < 16) out.bytes[i] = t0.bytes[k];
        else if (k < 32) out.bytes[i] = t1.bytes[k - 16];
    }
    return out;
}

// Fixed-arity overloads of the NEON helpers the generated row filters call. The trailing argument
// is the element size in bytes. Generated files also declare these names variadically, and calls
// with these argument types bind to the overloads below.
uint64_t NEON_ext(uint64_t a, uint64_t b, int index, int esize);
uint64_t NEON_uhadd(uint64_t a, uint64_t b, int esize);
lift_vreg NEON_uabd(lift_vreg a, lift_vreg b, int esize);
lift_vreg NEON_sshl(lift_vreg a, lift_vreg b, int esize);
uint64_t NEON_sshl(uint64_t a, uint64_t b, int esize);
lift_vreg NEON_ushl(lift_vreg a, lift_vreg b, int esize);
uint64_t NEON_ushl(uint64_t a, uint64_t b, int esize);
uint64_t NEON_uaddlv(uint64_t a, int esize);
uint64_t NEON_rev64(uint64_t a, int esize);
uint64_t NEON_fmov(uint64_t imm, int esize);
// Integer -> float lane conversions. The 2-argument forms convert each esize-byte lane of the packed value
// (4: int32 -> float, 8: int64 -> double). The 1-argument forms are the scalar scvtf/ucvtf; Ghidra casts the
// result to the destination width, so a double preserves either.
lift_vreg NEON_scvtf(lift_vreg a, int esize);
uint64_t NEON_scvtf(uint64_t a, int esize);
lift_vreg NEON_ucvtf(lift_vreg a, int esize);
uint64_t NEON_ucvtf(uint64_t a, int esize);
template <class T> static inline double NEON_scvtf(T v) { return (double)(int64_t)v; }
template <class T> static inline double NEON_ucvtf(T v) { return (double)(uint64_t)v; }
static inline bool lift_isnan(double v) { return v != v; }
// Blob-typed value assignment (Size, Vec2...): the classes are byte blobs, so a copy is the assignment.
template <class T> static inline T* lift_assign_blob(T* dst, const T* src) { __builtin_memcpy(dst, src, sizeof(T)); return dst; }
// libc++abi __dynamic_cast over the guest's RTTI (defined in native_port/lift/dynamic_cast_shim.cpp).
void* lift_dynamic_cast_impl(const void* object, const void* dst_type);
template <class O, class S, class D, class L>
static inline void* lift_dynamic_cast(O object, S, D dst_type, L) {
    return lift_dynamic_cast_impl((const void*)(uintptr_t)object, (const void*)(uintptr_t)dst_type);
}
// Assigning NEON_fmov to a vector register replicates the lane across all 128 bits (fmov v.4s, #imm).
struct lift_fmov_result {
    uint64_t v;
    operator uint64_t() const { return v; }
    operator lift_vreg() const {
        lift_vreg r;
        __builtin_memcpy(r.bytes, &v, 8);
        __builtin_memcpy(r.bytes + 8, &v, 8);
        return r;
    }
};
static inline lift_fmov_result NEON_fmov_v(uint64_t imm, int esize) { return lift_fmov_result{NEON_fmov(imm, esize)}; }

// Ghidra's error path for malformed data; the lifted code never returns from it.
[[noreturn]] static inline void halt_baddata(void) { __builtin_trap(); }

// Ghidra's "name._off_len_" partial reads (n <= 8 bytes) and by-value engine writes.
#include <cstring>
static inline uint64_t lift_load(const void *base, unsigned off, unsigned n) {
    uint64_t v = 0;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, n);
    return v;
}
static inline void lift_store(void *base, uint64_t v) {
    std::memcpy(base, &v, sizeof v);
}
static inline void lift_store_n(void *base, unsigned off, unsigned n, uint64_t v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, n);
}
// The 8-byte value of a Ghidra-typed global passed as a call argument: converts to whatever pointer, arithmetic
// or enum type the typed callee declares.
#include <type_traits>
struct lift_slot_value {
    uint64_t v;
    template <class T> operator T *() const { return reinterpret_cast<T *>(static_cast<uintptr_t>(v)); }
    template <class T, class = std::enable_if_t<std::is_arithmetic<T>::value || std::is_enum<T>::value>>
    operator T() const { return static_cast<T>(v); }
};
static inline lift_slot_value lift_load_arg(const void *base) { return lift_slot_value{lift_load(base, 0, 8)}; }

// Android libm's sincosf; macOS has __sincosf, and MinGW-w64 declares sincosf itself.
#ifndef _WIN32
#if !defined(__GLIBC__)  // glibc declares its own
static inline void sincosf(float x, float *s, float *c) { *s = __builtin_sinf(x); *c = __builtin_cosf(x); }
#endif
#endif

// A float immediate the decompiler printed as its 32-bit pattern (0x44200000 -> 640.0f).
static inline float lift_f32(uint32_t bits) {
    float f;
    std::memcpy(&f, &bits, sizeof f);
    return f;
}

// Code the decompiler emits after a noreturn libc++ throw helper (exception landing pads it mis-resolved).
[[noreturn]] inline void lift_unreachable() { __builtin_trap(); }

// forceDeleteCocosNode<cocos2d::Sprite>(Sprite *&) (ELF 0x3cbf14, hand-ported in char_data_release_port.cpp); the
// generator renames the template call to this C identifier.
template <class T> inline void forceDeleteCocosNode_Sprite(T slot) { lift_fcall(0x3cbf14UL, slot); }

// libc, zlib, Android log, and GL names that Ghidra printed without declarations.
// Declared as variadic word-returning stubs until a real implementation is linked.
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <csetjmp>
#include <cmath>
#include <new>
#include <utility>
#include <stdexcept>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <chrono>
#include <functional>
#include "native_port/lift/fn_table.h"
// Ghidra's single-precision square root intrinsic; real math, not a stub.
static inline float SQRT(float x) { return std::sqrt(x); }
using std::nothrow_t;
// Ghidra-named helpers defined in one generated file each; declared here for the callers.
void *operator_new__(ulong size, nothrow_t *tag);
// Ghidra's operator_new[](n) / operator_delete[](p) (the throwing array forms).
inline void *operator_new__(ulong size) { return ::operator new[](size); }
inline void operator_delete__(void *p) { ::operator delete[](p); }
long jround_up(long a, long b);
using std::piecewise_construct_t;
// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)
// Makes symbol `alias` an exact alias of `target`, for code addresses that Ghidra labels separately.
#if defined(_WIN32)
// COFF cannot .set a name to a symbol of another object file; a weak external can.
#define LIFT_ALIAS_LABEL(alias, target) __asm__(".weak " alias "\n" alias " = " target "\n")
#elif defined(__linux__)
// Neither can ELF: CMakeLists.txt turns generated/label_aliases.c into a linker script of "alias = target;" lines.
#define LIFT_ALIAS_LABEL(alias, target)
#else
#define LIFT_ALIAS_LABEL(alias, target) \
    __asm__(".globl " LIFT_ASM_STR(__USER_LABEL_PREFIX__) alias "\n" \
            ".set " LIFT_ASM_STR(__USER_LABEL_PREFIX__) alias ", " LIFT_ASM_STR(__USER_LABEL_PREFIX__) target "\n")
#endif
// Fixed-arity C bindings to the lifted zlib symbols. Variadic declarations would use the variadic
// convention, which differs from the lifted definitions on Darwin arm64. The inline templates below
// cast each argument to long, so generated call sites compile whatever pointer type Ghidra emitted.
extern "C" {
long lift_zlib_inflate(long strm, long flush) LIFT_C_LABEL("inflate");
long lift_zlib_inflateEnd(long strm) LIFT_C_LABEL("inflateEnd");
long lift_zlib_inflateReset(long strm) LIFT_C_LABEL("inflateReset");
long lift_zlib_inflateReset2(long strm, long windowBits) LIFT_C_LABEL("inflateReset2");
long lift_zlib_inflateResetKeep(long strm) LIFT_C_LABEL("inflateResetKeep");
long lift_zlib_adler32(long adler, long buf, long len) LIFT_C_LABEL("adler32");
long lift_zlib_crc32(long crc, long buf, long len) LIFT_C_LABEL("crc32");
long lift_zlib_uncompress(long dest, long destLen, long source, long sourceLen) LIFT_C_LABEL("uncompress");
}
template <class A, class B> inline long inflate(A strm, B flush) { return lift_zlib_inflate((long)strm, (long)flush); }
template <class A> inline long inflateEnd(A strm) { return lift_zlib_inflateEnd((long)strm); }
template <class A> inline long inflateReset(A strm) { return lift_zlib_inflateReset((long)strm); }
template <class A, class B> inline long inflateReset2(A strm, B windowBits) { return lift_zlib_inflateReset2((long)strm, (long)windowBits); }
template <class A> inline long inflateResetKeep(A strm) { return lift_zlib_inflateResetKeep((long)strm); }
template <class A, class B, class C> inline long adler32(A adler, B buf, C len) { return lift_zlib_adler32((long)adler, (long)buf, (long)len); }
template <class A, class B, class C> inline long crc32(A crc, B buf, C len) { return lift_zlib_crc32((long)crc, (long)buf, (long)len); }
template <class A, class B, class C, class D> inline long uncompress(A dest, B destLen, C source, D sourceLen) { return lift_zlib_uncompress((long)dest, (long)destLen, (long)source, (long)sourceLen); }

extern "C" {
long __android_log_print(...);
long __memcpy_chk(...);
}
// Typed wrappers for the GL/zlib/libc host entry points; generated from HOST_C_PROTOTYPES in lift_boot.py.
#include "native_port/lift/host_c_bridge.h"
// __cxa_atexit as the lifted bodies call it (dtor vaddr, object, dso handle). Process-lifetime singletons are never
// destroyed in this port, so the registration is dropped; the dtor is a guest vaddr the host atexit list must not run.
template <class... A> inline long lift_cxa_atexit(A...) { return 0; }

// Ghidra's stack-protector failure hook.
extern "C" [[noreturn]] void __stack_chk_fail(void);

// libc++ std::basic_string with its 24-byte libc++ ABI size. Layout is not decoded.
struct lift_string {
    alignas(8) unsigned char lift_bytes[24];
};
// Inlined libc++ push_back slow paths on a vector object. Element copies go through the real
// vector API; the decompiled cleanup of the moved-from temporary is kept by the caller.
template <class T>
void lift_vector_push_back(void* vec, const void* value) {
    reinterpret_cast<std::vector<T>*>(vec)->push_back(*static_cast<const T*>(value));
}
// Inlined libc++ vector<T>::__append(n): grows the vector by n value-initialised elements.
template <class T>
void lift_vector_append(void* vec, unsigned long n) {
    auto* v = reinterpret_cast<std::vector<T>*>(vec);
    v->resize(v->size() + n);
}
// Inlined libc++ vector<T*>::assign(first, last) over a pointer range.
inline void lift_vector_assign_ptr(void* vec, void** first, void** last) {
    reinterpret_cast<std::vector<void*>*>(vec)->assign(first, last);
}
// Inlined libc++ __stable_sort over T* iterators. The comparator is a function pointer stored
// in an 8-byte slot, so it is read back from memory rather than passed by value.
template <class T>
void lift_stable_sort_pointers(long first, long last, const void* comp) {
    typedef bool (*cmp_t)(const T*, const T*);
    std::stable_sort(reinterpret_cast<T**>(first), reinterpret_cast<T**>(last), *static_cast<const cmp_t*>(comp));
}
// Variadic overloads so calls on the raw 24-byte locals compile. Definitions with the
// (lift_string *, ...) signature remain separate overloads.
long lift_string_basic_string(...);
// Typed overloads for the lift_string locals Ghidra declares as arrays. Defined in
// native_port/lift/lift_string_shims.cpp using the Android NDK libc++ std::string layout.
void lift_string_lift_string(lift_string* self, const char* text);
void lift_string_assign(lift_string* self, const char* text, unsigned long length);
// std::string::append(const char*, size_t) on a libc++ blob (void* so array-typed locals convert too).
void lift_string_append(void* self, const char* text, unsigned long length);
// libc++ vector<string>::__emplace_back_slow_path<const char*&, const char*&>: grows the vector at vec
// (begin/end/cap words) and appends string(first, last) in the NDK layout.
void lift_vector_string_emplace_range(void* vec, const char* first, const char* last);
// Lifted bodies address string blobs through byte pointers and raw frame arrays; those calls cast the object
// pointer. The exact lift_string* overloads above are excluded so these cannot recurse.
template <class P, class = std::enable_if_t<!std::is_same_v<P, lift_string*>>>
inline void lift_string_lift_string(P self, const char* text) {
    lift_string_lift_string((lift_string*)(uintptr_t)self, text);
}
template <class P, class = std::enable_if_t<!std::is_same_v<P, lift_string*>>>
inline void lift_string_assign(P self, const char* text, unsigned long length) {
    lift_string_assign((lift_string*)(uintptr_t)self, text, length);
}
// Copy-constructs the destination from another libc++ string blob.
void lift_string_basic_string(void* self, const void* src);
// Value::asString writes the std::string result into the caller's return slot. Defined in
// native_port/lift/value_as_string.cpp.
void cocos2d_Value_asString(void* ret, const void* self);
// JniHelper state and cacheEnv, defined in native_port/lift/jni_helper.cpp. DAT_00d53d60 holds
// the pthread key for the thread's JNIEnv*; PTR__psJavaVM_00bc0d70 points at the JavaVM* slot.
struct _JavaVM;
extern pthread_key_t DAT_00d53d60;
extern void* PTR__psJavaVM_00bc0d70;
void* cocos2d_JniHelper_cacheEnv(_JavaVM* vm);
void cocos2d_JniHelper_setJavaVM(_JavaVM* vm);
// GLProgramCache default-shader loading, defined in native_port/lift/gl_program_cache.cpp.
struct GLProgramCache;
struct GLProgram;
void cocos2d_GLProgramCache_loadDefaultGLProgram(GLProgramCache* self, GLProgram* p, int id);
void cocos2d_GLProgramCache_reloadDefaultGLPrograms(GLProgramCache* self);
void cocos2d_GLProgramCache_loadDefaultGLPrograms(GLProgramCache* self);
// Configuration::init, hand-ported in native_port/lift/configuration_gpu_info.cpp.
struct Configuration;
long cocos2d_Configuration_init(Configuration* self);
// GLProgram attribute and uniform tables, hand-ported in native_port/lift/gl_program_slots.cpp.
void cocos2d_GLProgram_parseVertexAttribs(GLProgram* self);
void cocos2d_GLProgram_parseUniforms(GLProgram* self);
// ZipFile::setFilter, hand-ported in native_port/lift/zip_file.cpp.
struct ZipFile;
void cocos2d_ZipFile_setFilter(ZipFile* self, void* param_1);
// unzGetCurrentFileInfo64 (Ghidra 0x896b48), hand-ported in native_port/lift/unz_reader.cpp.
// Generated callers pass pointers and literal 0s, so the forwarder converts each one to a word.
long unz_current_file_info(unsigned long f, unsigned long info, unsigned long offset_out,
                           unsigned long name, unsigned long name_cap, unsigned long extra,
                           unsigned long extra_cap, unsigned long comment, unsigned long comment_cap);
template <class T> unsigned long unz_word(T* p) { return reinterpret_cast<unsigned long>(p); }
template <class T> unsigned long unz_word(T v) { return static_cast<unsigned long>(v); }
template <class... A> long FUN_00896b48(A... a) { return unz_current_file_info(unz_word(a)...); }
// Sort-by-count helpers, hand-ported in native_port/lift/sort_by_count.cpp.
int FUN_00848134(long *p1, long *p2, long *p3, long *p4);
int FUN_008483f0(long *p1, long *p2, long *p3, long *p4, long *p5);
int FUN_00848628(long *p1, long *p2, long *p3, long *p4, long *p5, long *p6) LIFT_C_LABEL("FUN_00848628");
// Hand-ported in native_port/lift/gl_program.cpp. The generated body returned nothing, but callers read the bool.
bool cocos2d_GLProgram_updateUniformLocation(GLProgram* self, int location, void* data, unsigned int bytes);
long cocos2d_GLProgram_getUniformLocation(GLProgram* self, void* name);
// Typed libc declarations, so generated callers convert their results without a variadic long.
void* pthread_getspecific(pthread_key_t key);
int pthread_setspecific(pthread_key_t key, void* value);

// Calls the function pointer stored at `slot`. The slot holds an original vaddr, which is
// resolved through the function table. Ghidra's signatures are unknown, so the
// callee is typed from the arguments as printed. The result is returned as a word, which
// covers integer and pointer results printed as scalar assignments.
// Ghidra prints float constants and float arithmetic mixed with them as double, so a float parameter often
// arrives as a double argument. AArch64 passes both in the same register (s0 is the low half of d0), so the
// callee would read the low bits of the double. lift_call_args passes each double as float unless the original
// function takes a double (lift_takes_double, from the list in double_param_fns.cpp).
bool lift_takes_double(unsigned long vaddr);
template <class T> struct lift_demote { typedef T type; };
template <> struct lift_demote<double> { typedef float type; };
// Integer arguments past the eighth go on the stack (AAPCS64, one 8-byte slot each). An asm2c-translated callee
// reads them from its caller's emulated stack through lift_sp_pass, not from the host stack, so a C++ caller with
// more than eight integer arguments (setTexClut's texture height, for one) also writes them to a slot buffer and
// points lift_sp_pass at it. The callee copies the buffer at entry and clears the pointer; it is cleared again after
// the call in case the callee is a hand port that never reads it.
extern "C" std::uint64_t lift_sp_pass;
template <class T> static inline std::uint64_t lift_slot_word(T v) {
    if constexpr (std::is_pointer<T>::value) return reinterpret_cast<std::uint64_t>(v);
    else if constexpr (std::is_enum<T>::value) return static_cast<std::uint64_t>(static_cast<long>(v));
    else if constexpr (std::is_integral<T>::value) return static_cast<std::uint64_t>(v);
    else return 0;
}
struct lift_stack_spill_guard {
    std::uint64_t *buf = nullptr;
    ~lift_stack_spill_guard() { if (buf && lift_sp_pass == reinterpret_cast<std::uint64_t>(buf)) lift_sp_pass = 0; }
};
template <typename... A>
static inline void lift_stack_spill(lift_stack_spill_guard &g, A... args) {
    constexpr int nint = ((std::is_floating_point<A>::value ? 0 : 1) + ... + 0);
    if constexpr (nint > 8) {
        static thread_local std::uint64_t buf[16];
        int i = 0, k = 0;
        auto put = [&](auto a) {
            if constexpr (!std::is_floating_point<decltype(a)>::value) {
                if (i >= 8 && k < 16) buf[k++] = lift_slot_word(a);
                ++i;
            }
        };
        (put(args), ...);
        lift_sp_pass = reinterpret_cast<std::uint64_t>(buf);
        g.buf = buf;
    }
}
#if defined(__aarch64__)
extern "C" void *lift_tramp_target;
extern "C" void lift_x8_tramp();
#endif
template <class R, typename... A>
static inline R lift_call_args(unsigned long target, A... args) {
    void *fn = lift_resolve(target);
#if defined(__aarch64__)
    // An asm2c call site (16-byte x0:x1 result): give the callee the caller's x8 (see lift_x8_tramp). C++ callers
    // with a larger result type set x8 themselves and keep the direct call.
    if constexpr (std::is_class<R>::value && std::is_trivially_copyable<R>::value && sizeof(R) == 16) {
        lift_tramp_target = fn;
        fn = reinterpret_cast<void *>(&lift_x8_tramp);
    }
#endif
    // asm2c call sites (the 16-byte x0:x1 result) pass d0-d7 as raw register bits (lift_f64 of the emulated v
    // register: a float argument is its low 32 bits), never as double values: no demotion there.
    constexpr bool raw_ = std::is_class<R>::value && std::is_trivially_copyable<R>::value && sizeof(R) == 16;
    // An asm2c call site has already pointed lift_sp_pass at its whole emulated stack. Its explicit arguments past the
    // eighth are only the slots asm2c guessed, and the callee may read more (vector<BUTTON_DATA>::
    // __emplace_back_slow_path, ELF 0x3b044c, reads three where two are passed), so the stack is not replaced then.
    lift_stack_spill_guard spill_guard_;
    if (!raw_ || lift_sp_pass == 0) lift_stack_spill(spill_guard_, args...);
    if constexpr (!raw_ && (std::is_same<A, double>::value || ...)) {
        if (!lift_takes_double(target)) {
            return reinterpret_cast<R (*)(typename lift_demote<A>::type...)>(fn)(
                static_cast<typename lift_demote<A>::type>(args)...);
        }
    }
    return reinterpret_cast<R (*)(A...)>(fn)(args...);
}

template <typename... A>
static inline long lift_icall(void *slot, A... args) {
    unsigned long target = *reinterpret_cast<unsigned long *>(slot);
    return lift_call_args<long>(target, args...);
}

// lift_icall with an explicit result type, for virtuals whose result is not an integer word (a float comes back in
// s0, which lift_icall would never read). Hand fixes use it where Ghidra lost the float result.
template <typename R, typename... A>
static inline R lift_icall_r(void *slot, A... args) {
    unsigned long target = *reinterpret_cast<unsigned long *>(slot);
    return lift_call_args<R>(target, args...);
}

// Calls the function at original vaddr `fn`, as read from a vtable or other stored value.
template <typename... A>
static inline long lift_fcall(unsigned long fn, A... args) {
    return lift_call_args<long>(fn, args...);
}

// A code address used as a value (jump-table or state-machine target). Converts to whatever
// pointer or integer type the assignment target has, so it works in both slot kinds.
struct lift_code_addr_t {
    const void *p;
    template <typename T>
    operator T() const {
        return (T)(unsigned long)p;
    }
};

static inline lift_code_addr_t lift_code_addr(const void *p) {
    return lift_code_addr_t{p};
}

// libc++ std::map<std::string, T*> layout helpers (needs lift_string and the typed lift_string_assign above).
#include "native_port/lift/ndk_map.h"

// A pushed lift_string is deep-copied, as vector<string>::push_back(const string&) does: the caller still frees the
// source's heap buffer afterwards, so sharing it (the bitwise copy of the generic helper) would leave the element
// dangling. The bytes are staged first so a source that lives inside the vector survives reallocation.
template <>
inline void lift_vector_push_back<lift_string>(void* vec, const void* value) {
    std::size_t len;
    const unsigned char* data = lift_string_data(static_cast<const lift_string*>(value), &len);
    const std::string staged(reinterpret_cast<const char*>(data), len);
    auto* v = reinterpret_cast<std::vector<lift_string>*>(vec);
    lift_string& slot = v->emplace_back();
    std::memset(&slot, 0, sizeof slot);
    lift_string_assign(&slot, staged.data(), staged.size());
}

// Inlined "std::string(lit) + str" building a log message: writes the concatenation into the sret blob.
inline void lift_string_concat_cstr(void *out, const char *lhs, const void *rhs_blob) {
    const unsigned char *b = static_cast<const unsigned char *>(rhs_blob);
    std::size_t rlen;
    const char *rdata;
    if (b[0] & 1) {
        std::memcpy(&rlen, b + 8, sizeof rlen);
        std::memcpy(&rdata, b + 16, sizeof rdata);
    } else {
        rlen = b[0] >> 1;
        rdata = reinterpret_cast<const char *>(b + 1);
    }
    std::string joined(lhs);
    joined.append(rdata, rlen);
    auto *dst = static_cast<lift_string *>(out);
    std::memset(dst->lift_bytes, 0, sizeof dst->lift_bytes);
    lift_string_assign(dst, joined.data(), joined.size());
}
