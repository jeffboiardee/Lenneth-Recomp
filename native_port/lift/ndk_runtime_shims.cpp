// Host stand-ins for a few NDK libc++ imports that translated code calls through their PLT vaddrs. They work on the
// NDK objects in game memory, with the libc++ field layout, and are bound by name in host_symbols.cpp.
#include <cstdint>
#include <cstdlib>
#include <cstring>
#if defined(__linux__)
#include <sys/random.h>
#include <sys/types.h>
#endif
#include "native_port/lift/fn_table.h"

extern "C" {

// std::__ndk1::ios_base::clear(unsigned): rdstate (+0x20) = state, plus badbit when there is no rdbuf (+0x28).
// The stream's exception mask is not honoured: the game never enables stream exceptions.
void lift_ndk_ios_base_clear(void *self, unsigned state) {
    auto *base = static_cast<unsigned char *>(self);
    void *rdbuf = nullptr;
    std::memcpy(&rdbuf, base + 0x28, sizeof rdbuf);
    const uint32_t rdstate = state | (rdbuf == nullptr ? 1u : 0u);
    std::memcpy(base + 0x20, &rdstate, sizeof rdstate);
}

// std::__ndk1::random_device(const string &token): the NDK object holds only a file descriptor; the host keeps none.
void lift_ndk_random_device_ctor(void *self, const void *) {
    const int fd = -1;
    std::memcpy(self, &fd, sizeof fd);
}

// std::__ndk1::random_device::operator()(): 32 random bits.
#if defined(__GLIBC__)
#if !__GLIBC_PREREQ(2, 36)  // glibc has arc4random from 2.36
#define LIFT_NO_ARC4RANDOM 1
#endif
#endif
#if defined(LIFT_NO_ARC4RANDOM)
unsigned lift_ndk_random_device_call(void *) {
    unsigned v = 0;
    if (getrandom(&v, sizeof v, 0) != static_cast<ssize_t>(sizeof v)) v = static_cast<unsigned>(std::rand());
    return v;
}
#else
unsigned lift_ndk_random_device_call(void *) { return arc4random(); }
#endif

}  // extern "C"

// std::__ndk1::basic_ostream<char>::flush() (vaddr 0x3565ec), reached from an istream sentry through the stream's
// tie(). The game ties no stream to a stringstream and its streams have nothing to sync, so it only returns *this.
static void *lift_ndk_ostream_flush(void *self) { return self; }
static lift_fn_register lift_reg_ndk_ostream_flush(0x3565ecUL, reinterpret_cast<void *>(&lift_ndk_ostream_flush));

// std::__ndk1::ios_base::init(void *sb) on a stream in game memory (libc++ layout): rdbuf (+0x28) = sb, tie (+0x88)
// = null, flags (+0x08) = skipws | dec, precision (+0x10) = 6, width (+0x18) = 0, rdstate (+0x20) = badbit when sb
// is null, exceptions (+0x24) = 0, the callback / iword / pword arrays (+0x38..+0x80) empty, fill (+0x90) unset
// (EOF). The locale (+0x30) is left alone: the host keeps no locale state. asm2c emits this beside its ostringstream
// stand-in, so streams the game reads back (a stringstream split with std::getline) have their buffer.
void lift_ndk_ios_base_init(uint64_t ios, uint64_t sb) {
    auto *base = reinterpret_cast<unsigned char *>(ios);
    const uint32_t flags = 0x1002, rdstate = sb == 0 ? 1u : 0u, zero32 = 0;
    const int64_t precision = 6, zero64 = 0;
    const int32_t fill_eof = -1;
    std::memcpy(base + 0x08, &flags, 4);
    std::memcpy(base + 0x10, &precision, 8);
    std::memcpy(base + 0x18, &zero64, 8);
    std::memcpy(base + 0x20, &rdstate, 4);
    std::memcpy(base + 0x24, &zero32, 4);
    std::memcpy(base + 0x28, &sb, 8);
    std::memset(base + 0x38, 0, 0x88 - 0x38);
    std::memcpy(base + 0x88, &zero64, 8);
    std::memcpy(base + 0x90, &fill_eof, 4);
}
