// AArch64 NEON helpers that the generated libpng row filters and other lifted bodies call.
// Lanes are esize bytes wide and little-endian. The uint64_t forms are the 64-bit (D register)
// arrangement; they compute on the zero-extended 128-bit form and return its low 8 bytes.
#include "native_port/lift/ghidra_shim.h"

#include <cstdint>
#include <cstring>
#include <type_traits>

namespace {

uint64_t low64(lift_vreg v) {
    uint64_t r;
    std::memcpy(&r, v.bytes, 8);
    return r;
}

// Shifts one lane left when count >= 0, otherwise right. Counts at or past the lane width saturate
// the way AArch64 does: zero for a logical shift, and sign bits for an arithmetic one.
template <typename T>
T shift_lane(T v, int8_t count) {
    using U = std::make_unsigned_t<T>;
    const int bits = static_cast<int>(sizeof(T) * 8);
    if (count >= 0) {
        return count >= bits ? static_cast<T>(0) : static_cast<T>(static_cast<U>(v) << count);
    }
    int r = -static_cast<int>(count);
    if (r >= bits) {
        return static_cast<T>(std::is_signed<T>::value && v < 0 ? -1 : 0);
    }
    return static_cast<T>(v >> r);
}

template <typename T>
lift_vreg shift_lanes(lift_vreg a, lift_vreg b) {
    lift_vreg out = {};
    for (int off = 0; off < 16; off += static_cast<int>(sizeof(T))) {
        T v, r;
        std::memcpy(&v, a.bytes + off, sizeof(T));
        r = shift_lane<T>(v, static_cast<int8_t>(b.bytes[off]));
        std::memcpy(out.bytes + off, &r, sizeof(T));
    }
    return out;
}

}  // namespace

uint64_t NEON_ext(uint64_t a, uint64_t b, int index, int esize) {
    unsigned char bytes[16];
    std::memcpy(bytes, &a, 8);
    std::memcpy(bytes + 8, &b, 8);
    unsigned char out[8] = {};
    for (int j = 0; j < 8; j++) {
        int idx = index * esize + j;
        out[j] = idx < 16 ? bytes[idx] : 0;
    }
    uint64_t result;
    std::memcpy(&result, out, 8);
    return result;
}

uint64_t NEON_uhadd(uint64_t a, uint64_t b, int esize) {
    lift_vreg x = ZEXT816(a), y = ZEXT816(b), out = {};
    for (int off = 0; off < 8; off += esize) {
        switch (esize) {
            case 1: LIFT_LANE(out, off, 1) = (uint8_t)((LIFT_LANE(x, off, 1) + LIFT_LANE(y, off, 1)) >> 1); break;
            case 2: LIFT_LANE(out, off, 2) = (uint16_t)((LIFT_LANE(x, off, 2) + LIFT_LANE(y, off, 2)) >> 1); break;
            case 4: LIFT_LANE(out, off, 4) = (uint32_t)((LIFT_LANE(x, off, 4) + LIFT_LANE(y, off, 4)) >> 1); break;
        }
    }
    return low64(out);
}

lift_vreg NEON_uabd(lift_vreg a, lift_vreg b, int esize) {
    lift_vreg out = {};
    for (int off = 0; off < 16; off += esize) {
        switch (esize) {
            case 1: { int d = (int)LIFT_LANE(a, off, 1) - (int)LIFT_LANE(b, off, 1); LIFT_LANE(out, off, 1) = (uint8_t)(d < 0 ? -d : d); break; }
            case 2: { int d = (int)LIFT_LANE(a, off, 2) - (int)LIFT_LANE(b, off, 2); LIFT_LANE(out, off, 2) = (uint16_t)(d < 0 ? -d : d); break; }
            case 4: { int64_t d = (int64_t)LIFT_LANE(a, off, 4) - (int64_t)LIFT_LANE(b, off, 4); LIFT_LANE(out, off, 4) = (uint32_t)(d < 0 ? -d : d); break; }
        }
    }
    return out;
}

// Each signed lane of a shifts by the signed low byte of the matching lane of b.
lift_vreg NEON_sshl(lift_vreg a, lift_vreg b, int esize) {
    switch (esize) {
        case 1: return shift_lanes<int8_t>(a, b);
        case 2: return shift_lanes<int16_t>(a, b);
        case 4: return shift_lanes<int32_t>(a, b);
    }
    return {};
}

uint64_t NEON_sshl(uint64_t a, uint64_t b, int esize) {
    return low64(NEON_sshl(ZEXT816(a), ZEXT816(b), esize));
}

// Same as NEON_sshl, with unsigned lanes.
lift_vreg NEON_ushl(lift_vreg a, lift_vreg b, int esize) {
    switch (esize) {
        case 1: return shift_lanes<uint8_t>(a, b);
        case 2: return shift_lanes<uint16_t>(a, b);
        case 4: return shift_lanes<uint32_t>(a, b);
    }
    return {};
}

uint64_t NEON_ushl(uint64_t a, uint64_t b, int esize) {
    return low64(NEON_ushl(ZEXT816(a), ZEXT816(b), esize));
}

// Unsigned add across the lanes of a 64-bit vector, widened to 64 bits.
uint64_t NEON_uaddlv(uint64_t a, int esize) {
    uint64_t sum = 0;
    for (int off = 0; off < 8; off += esize) {
        uint64_t lane = 0;
        std::memcpy(&lane, reinterpret_cast<unsigned char *>(&a) + off, esize);
        sum += lane;
    }
    return sum;
}

// rev64 reverses the order of the esize-byte lanes within the 64-bit doubleword (rev64 v, v.Ns).
uint64_t NEON_rev64(uint64_t a, int esize) {
    unsigned char in[8], out[8] = {};
    std::memcpy(in, &a, 8);
    int lanes = esize ? 8 / esize : 1;
    for (int i = 0; i < lanes; i++) {
        std::memcpy(out + i * esize, in + (lanes - 1 - i) * esize, esize);
    }
    uint64_t r = 0;
    std::memcpy(&r, out, 8);
    return r;
}

// Replicates the low esize bytes of imm across a 64-bit vector.
uint64_t NEON_fmov(uint64_t imm, int esize) {
    if (esize >= 8) return imm;
    uint64_t lane = imm & ((1ULL << (esize * 8)) - 1);
    uint64_t result = 0;
    for (int off = 0; off < 8; off += esize) result |= lane << (off * 8);
    return result;
}

namespace {

template <bool Signed>
lift_vreg cvtf_lanes(lift_vreg a, int esize) {
    lift_vreg out = {};
    for (int off = 0; off < 16; off += esize) {
        if (esize == 8) {
            uint64_t bits;
            std::memcpy(&bits, a.bytes + off, 8);
            double d = Signed ? static_cast<double>(static_cast<int64_t>(bits)) : static_cast<double>(bits);
            std::memcpy(out.bytes + off, &d, 8);
        } else {
            uint32_t bits;
            std::memcpy(&bits, a.bytes + off, 4);
            float f = Signed ? static_cast<float>(static_cast<int32_t>(bits)) : static_cast<float>(bits);
            std::memcpy(out.bytes + off, &f, 4);
        }
    }
    return out;
}

lift_vreg from_low64(uint64_t a) {
    lift_vreg v = {};
    std::memcpy(v.bytes, &a, 8);
    return v;
}

}  // namespace

lift_vreg NEON_scvtf(lift_vreg a, int esize) { return cvtf_lanes<true>(a, esize); }
uint64_t NEON_scvtf(uint64_t a, int esize) { return low64(cvtf_lanes<true>(from_low64(a), esize)); }
lift_vreg NEON_ucvtf(lift_vreg a, int esize) { return cvtf_lanes<false>(a, esize); }
uint64_t NEON_ucvtf(uint64_t a, int esize) { return low64(cvtf_lanes<false>(from_low64(a), esize)); }
