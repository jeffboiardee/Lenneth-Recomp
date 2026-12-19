#include "native_port/lift/ghidra_shim.h"

#include <cstdlib>
#include <cstring>
#include <string>
// The lifted code keeps std::string objects as raw 24-byte blobs and inspects them with the Android
// NDK libc++ layout: bit 0 of byte 0 is the long flag. Short strings keep their size in byte0 >> 1
// with the data at offset 1. Long strings keep {capacity|1, size, data} in the three words. The
// host libc++ layout differs (its short size is in the last byte), so these shims write the NDK
// layout directly rather than calling the host std::string.
static_assert(sizeof(lift_string) == 24, "lift_string must be the 24-byte libc++ string object");

namespace {

constexpr unsigned long kShortMax = 22;

}  // namespace

void lift_string_assign(lift_string* self, const char* text, unsigned long length) {
    unsigned char* b = self->lift_bytes;
    if (b[0] & 1) {
        void* old_data;
        std::memcpy(&old_data, b + 16, sizeof old_data);
        std::free(old_data);
    }
    if (length <= kShortMax) {
        b[0] = static_cast<unsigned char>(length << 1);
        std::memcpy(b + 1, text, length);
        b[1 + length] = 0;
        return;
    }
    char* data = static_cast<char*>(std::calloc(1, length + 1));
    std::memcpy(data, text, length);
    unsigned long cap_word = (length + 1) | 1;
    unsigned long size_word = length;
    std::memcpy(b, &cap_word, sizeof cap_word);
    std::memcpy(b + 8, &size_word, sizeof size_word);
    std::memcpy(b + 16, &data, sizeof data);
}

void lift_string_lift_string(lift_string* self, const char* text) {
    std::memset(self->lift_bytes, 0, sizeof self->lift_bytes);
    lift_string_assign(self, text, std::strlen(text));
}

void lift_string_basic_string(void* self, const void* src) {
    const unsigned char* s = static_cast<const unsigned char*>(src);
    unsigned long size;
    const char* data;
    if (s[0] & 1) {
        std::memcpy(&size, s + 8, sizeof size);
        std::memcpy(&data, s + 16, sizeof data);
    } else {
        size = s[0] >> 1;
        data = reinterpret_cast<const char*>(s + 1);
    }
    lift_string* dst = static_cast<lift_string*>(self);
    std::memset(dst->lift_bytes, 0, sizeof dst->lift_bytes);
    lift_string_assign(dst, data, size);
}

// Copies a lifted string blob into a host std::string. Hand ports use this to read string payloads.
std::string lift_string_to_std(const void* blob) {
    if (blob == nullptr) {
        return std::string();
    }
    const unsigned char* b = static_cast<const unsigned char*>(blob);
    if (b[0] & 1) {
        unsigned long size_word;
        const char* data;
        std::memcpy(&size_word, b + 8, sizeof size_word);
        std::memcpy(&data, b + 16, sizeof data);
        return std::string(data, size_word);
    }
    return std::string(reinterpret_cast<const char*>(b + 1), b[0] >> 1);
}

void lift_string_append(void* self, const char* text, unsigned long length) {
    lift_string* dst = static_cast<lift_string*>(self);
    std::string current = lift_string_to_std(dst);
    current.append(text, length);
    lift_string_assign(dst, current.data(), current.size());
}

void lift_vector_string_emplace_range(void* vec, const char* first, const char* last) {
    unsigned char** v = static_cast<unsigned char**>(vec);
    unsigned long size = (unsigned long)(v[1] - v[0]) / 24, cap = (unsigned long)(v[2] - v[0]) / 24;
    if (size == cap) {
        unsigned long ncap = cap ? cap * 2 : 1;
        unsigned char* nb = static_cast<unsigned char*>(::operator new(ncap * 24));
        if (size) std::memcpy(nb, v[0], size * 24);  // libc++ strings relocate bitwise
        if (v[0]) ::operator delete(v[0]);
        v[0] = nb; v[1] = nb + size * 24; v[2] = nb + ncap * 24;
    }
    lift_string* slot = reinterpret_cast<lift_string*>(v[1]);
    std::memset(slot->lift_bytes, 0, sizeof slot->lift_bytes);
    lift_string_assign(slot, first, (unsigned long)(last - first));
    v[1] += 24;
}

// Host stand-ins for the NDK libc++ ostringstream calls in code translated by matching/loop/asm2c.py: the stream's
// text is kept in a side table keyed by the ostringstream object (whose inline-constructed internals are unused).
#include <map>
#include <string>
static std::map<uint64_t, std::string> &lift_ostringstreams() {
    static std::map<uint64_t, std::string> m;
    return m;
}
void lift_ostringstream_reset(uint64_t stream) { lift_ostringstreams()[stream].clear(); }
void lift_ostringstream_put_int(uint64_t stream, int value) { lift_ostringstreams()[stream] += std::to_string(value); }
void lift_ostringstream_str(uint64_t stream, void *result) {
    const std::string &text = lift_ostringstreams()[stream];
    lift_string *out = static_cast<lift_string *>(result);
    std::memset(out->lift_bytes, 0, sizeof out->lift_bytes);
    lift_string_assign(out, text.data(), text.size());
}
