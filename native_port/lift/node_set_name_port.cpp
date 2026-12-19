#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

#include <cstddef>
#include <cstdint>

// Node::setName(std::string const&), Ghidra 0x7ff538 (vaddr 0x6ff538). Copies the name into +0x190
// and stores its hash at +0x1a8.
// libc++ __murmur2_or_cityhash<unsigned long, 64>::operator(), Ghidra 0x803714 (vaddr 0x703714).
// Ported from the libc++ decompile, not the standard CityHash64 layout. The result matches the
// host std::hash<std::string> for the same bytes.
namespace {

const uint64_t kK0 = 0xc3a5c85c97cb3127ULL;
const uint64_t kK1 = 0xb492b66fbe98f273ULL;
const uint64_t kK2 = 0x9ae16a3b2f90404fULL;
const uint64_t kK3 = 0xc949d7c7509e6557ULL;
const uint64_t kMul = 0x9ddfea08eb382d69ULL;

uint64_t fetch64(const unsigned char *p) {
    uint64_t v;
    __builtin_memcpy(&v, p, sizeof v);
    return v;
}

uint32_t fetch32(const unsigned char *p) {
    uint32_t v;
    __builtin_memcpy(&v, p, sizeof v);
    return v;
}

uint64_t rotr(uint64_t x, unsigned n) {
    n &= 63;
    return n == 0 ? x : ((x >> n) | (x << (64 - n)));
}

uint64_t hash_len_0_to_16(const unsigned char *s, size_t len) {
    if (len > 8) {
        uint64_t a = fetch64(s + len - 8) + len;
        uint64_t b = rotr(a, static_cast<unsigned>(len));
        uint64_t c = (b ^ fetch64(s)) * kMul;
        c = (c ^ b ^ (c >> 47)) * kMul;
        return ((c ^ (c >> 47)) * kMul) ^ fetch64(s + len - 8);
    }
    if (len > 3) {
        uint64_t a = static_cast<uint32_t>(fetch32(s) << 3) + len;
        uint64_t b = (a ^ fetch32(s + len - 4)) * kMul;
        b = (b ^ fetch32(s + len - 4) ^ (b >> 47)) * kMul;
        return (b ^ (b >> 47)) * kMul;
    }
    if (len == 0) {
        return kK2;
    }
    uint64_t a = (static_cast<uint64_t>(static_cast<uint32_t>(len + s[len - 1] * 4)) * kK3) ^
                 ((static_cast<uint64_t>(s[len >> 1]) << 8 | s[0]) * kK2);
    return (a ^ (a >> 47)) * kK2;
}

uint64_t hash_len_17_to_32(const unsigned char *s, size_t len) {
    uint64_t b = fetch64(s + len - 8);
    uint64_t a = fetch64(s) * kK1 + len - b * kK2 + rotr(fetch64(s + 8) ^ kK3, 20);
    uint64_t c = (rotr(fetch64(s) * kK1 - fetch64(s + 8), 43) + fetch64(s + len - 16) * kK0 +
                  rotr(b * kK2, 30)) ^
                 a;
    c = c * kMul;
    c = (c ^ a ^ (c >> 47)) * kMul;
    return (c ^ (c >> 47)) * kMul;
}

uint64_t hash_len_33_to_64(const unsigned char *s, size_t len) {
    uint64_t lVar14 = fetch64(s + len - 16);
    uint64_t lVar2 = fetch64(s + 24);
    uint64_t uVar11 = fetch64(s) + (lVar14 + len) * kK0;
    uint64_t uVar6 = uVar11 + fetch64(s + 8);
    uint64_t uVar7 = fetch64(s + len - 32) + fetch64(s + 16);
    uint64_t uVar10 = uVar6 + fetch64(s + 16);
    uint64_t lVar3 = fetch64(s + len - 8) + lVar2;
    uint64_t uVar12 = lVar3 + uVar7;
    uint64_t uVar9 = fetch64(s + len - 24) + uVar7;
    uint64_t uVar13 = uVar9 + lVar14;
    lVar14 = rotr(uVar6, 7) + rotr(uVar11, 37) + rotr(uVar11 + lVar2, 52) + rotr(uVar10, 31);
    uVar6 = (uVar13 + lVar3 + lVar14) * kK0 +
            (uVar10 + lVar2 + rotr(uVar7, 37) + rotr(uVar9, 7) + rotr(uVar12, 52) + rotr(uVar13, 31)) * kK2;
    uVar6 = lVar14 + (uVar6 ^ (uVar6 >> 47)) * kK0;
    return (uVar6 ^ (uVar6 >> 47)) * kK2;
}

uint64_t hash_len_over_64(const unsigned char *s, size_t len) {
    uint64_t lVar14 = fetch64(s + len - 48);
    uint64_t lVar2 = fetch64(s + len - 40);
    uint64_t lVar15 = fetch64(s + len - 56);
    uint64_t uVar13 = fetch64(s + len - 24);
    uint64_t lVar5 = fetch64(s + len - 16);
    uint64_t lVar3 = fetch64(s + len - 64) + len;
    uint64_t uVar11 = (uVar13 ^ (lVar14 + len)) * kMul;
    uint64_t uVar6 = lVar3 + lVar15 + lVar14;
    uint64_t lVar8 = fetch64(s + len - 8);
    uint64_t uVar7 = lVar15 + lVar5;
    lVar14 = uVar7 + fetch64(s + len - 32) + kK1;
    uint64_t uVar10 = lVar14 + uVar13 + lVar5;
    uint64_t uVar12 = lVar14 + lVar2 + lVar8;
    const uint64_t *plVar4 = reinterpret_cast<const uint64_t *>(s + 32);
    lVar15 = fetch64(s);
    uint64_t uVar9 = uVar10 + lVar8;
    uVar10 = rotr(uVar10, 44) + lVar14 + rotr(uVar12, 21);
    uVar12 = uVar6 + lVar2;
    lVar14 = lVar15 + lVar2 * kK1;
    uVar13 = (uVar11 ^ uVar13 ^ (uVar11 >> 47)) * kMul;
    uVar11 = (uVar13 ^ (uVar13 >> 47)) * kMul;
    uVar13 = lVar2 + lVar3 + uVar11;
    uVar6 = rotr(uVar6, 44) + lVar3 + rotr(uVar13, 21);
    // Counts up to zero, one 64-byte block per iteration.
    uint64_t counter = -static_cast<uint64_t>((len - 1) & ~static_cast<size_t>(63));
    while (true) {
        counter += 64;
        lVar15 = lVar15 + uVar6 * kK1;
        lVar2 = lVar14 + uVar12 + uVar7;
        lVar14 = rotr(uVar11 + uVar9, 33) * kK1;
        lVar5 = lVar14 + uVar10 + plVar4[0];
        uVar6 = uVar7 + uVar6 + plVar4[2];
        uVar7 = plVar4[1] + uVar12 + rotr(uVar6, 42) * kK1;
        lVar8 = lVar15 + uVar9;
        uVar13 = lVar5 + plVar4[1] + plVar4[2];
        uVar6 = lVar2 + plVar4[-3];
        uint64_t uVar1 = lVar15 + plVar4[-3] + plVar4[-2];
        uVar12 = uVar1 + plVar4[-1];
        uVar11 = (rotr(uVar6, 37) * kK1) ^ uVar10;
        uVar9 = uVar13 + plVar4[3];
        uVar6 = lVar8 + plVar4[-1] + uVar11;
        uVar10 = uVar7 + plVar4[-2] + lVar5 + plVar4[3];
        uVar6 = rotr(uVar1, 44) + lVar15 + rotr(uVar6, 21);
        uVar10 = rotr(uVar13, 44) + lVar5 + rotr(uVar10, 21);
        if (counter == 0) {
            break;
        }
        lVar15 = plVar4[4];
        plVar4 += 8;
    }
    uVar13 = (uVar9 ^ uVar12) * kMul;
    uVar12 = (uVar10 ^ uVar6) * kMul;
    uVar6 = (uVar13 ^ uVar9 ^ (uVar13 >> 47)) * kMul;
    uVar10 = (uVar12 ^ uVar10 ^ (uVar12 >> 47)) * kMul;
    uVar10 = lVar14 + (uVar10 ^ (uVar10 >> 47)) * kMul;
    uVar6 = (uVar10 ^ (uVar11 + ((uVar7 ^ (uVar7 >> 47)) * kK1) + ((uVar6 ^ (uVar6 >> 47)) * kMul))) * kMul;
    uVar6 = (uVar6 ^ uVar10 ^ (uVar6 >> 47)) * kMul;
    return (uVar6 ^ (uVar6 >> 47)) * kMul;
}

uint64_t cityhash_libcxx(const unsigned char *s, size_t len) {
    if (len > 64) {
        return hash_len_over_64(s, len);
    }
    if (len > 32) {
        return hash_len_33_to_64(s, len);
    }
    if (len > 16) {
        return hash_len_17_to_32(s, len);
    }
    return hash_len_0_to_16(s, len);
}

// Returns the bytes of a libc++ std::string (short or long layout) and its length.
void unpack_libcxx_string(const unsigned char *str, const unsigned char **data, size_t *len) {
    if ((str[0] & 1) == 0) {
        *data = str + 1;
        *len = str[0] >> 1;
    } else {
        *len = fetch64(str + 8);
        *data = *reinterpret_cast<const unsigned char *const *>(str + 16);
    }
}

uint64_t cityhash_operator(void *self, const void *data, uint64_t len) {
    (void)self;
    return cityhash_libcxx(static_cast<const unsigned char *>(data), static_cast<size_t>(len));
}

void cocos2d_Node_setName(Node *self, const lift_string *name) {
    unsigned char *node = reinterpret_cast<unsigned char *>(self);
    const unsigned char *src = reinterpret_cast<const unsigned char *>(name);
    const unsigned char *data;
    size_t len;
    unpack_libcxx_string(src, &data, &len);
    if (src != node + 0x190) {
        lift_string_assign(reinterpret_cast<lift_string *>(node + 0x190), reinterpret_cast<const char *>(data), len);
    }
    *reinterpret_cast<uint64_t *>(node + 0x1a8) = cityhash_libcxx(data, len);
}

static lift_fn_register lift_reg_node_set_name(0x6ff538UL, reinterpret_cast<void *>(&cocos2d_Node_setName));
static lift_fn_register lift_reg_cityhash_operator(0x703714UL, reinterpret_cast<void *>(&cityhash_operator));

}  // namespace
