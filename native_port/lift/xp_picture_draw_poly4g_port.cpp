// Hand ports of two functions asm2c cannot translate:
//
//   0x3f8dc8  XpPicture::drawPoly4G(unsigned long *ot, unsigned char *&buf, float x16, unsigned u0..u3, int mode)
//             Mixes integer and float stack arguments (eight of its floats arrive on the stack, then nothing else: the
//             four unsigned and the int are in w3..w7). Written from the disassembly: with the picture's draw-filter
//             flag (+0x55) set, xpSetPrimDrawFilter(ot, buf, 0) before and (ot, buf, 1) after; the primitive comes
//             from xpSetPrimPolyGT4F(ot, buf, width (+0x38), height (+0x3a), u0..u3, the 16 floats, mode), and gets
//             the picture's texture (+0x0, and +0x18 when the format byte +0x54 is 8), its texture offsets (+0x44 /
//             +0x48 -> prim +0x60 / +0x62) and flag bits in prim +0xc (0x40 always, 0x48 with +0x56, 0x10 with +0x57,
//             0x04 with +0x58). Returns the primitive, or null when ot or *buf is null.
//   0x34247c  CMemCardAccessBase::~CMemCardAccessBase() (deleting): a lone `brk #1` (the class is never deleted
//             through this entry), so it stops the game with a message, as the trap would.
//
// No caller is known for either (they are kept so every game function has a body).
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/fn_table.h"

extern "C" uint64_t lift_sp_pass;  // an asm2c caller's emulated sp: its outgoing stack arguments
extern "C" uint64_t lift_x8_pass;

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);

constexpr unsigned long kSetPrimDrawFilter = 0x3ebb0cUL;  // xpSetPrimDrawFilter(unsigned long*, unsigned char*&, int)
constexpr unsigned long kSetPrimPolyGT4F = 0x3eafecUL;    // xpSetPrimPolyGT4F(ot, buf, u x6, float x16, int)

lift_x01 call(unsigned long vaddr, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3 = 0, uint64_t a4 = 0,
              uint64_t a5 = 0, uint64_t a6 = 0, uint64_t a7 = 0, const double *d = nullptr) {
    static const double zero[8] = {};
    if (d == nullptr) d = zero;
    lift_x8_pass = 0;
    return reinterpret_cast<RegFn>(lift_resolve(vaddr))(a0, a1, a2, a3, a4, a5, a6, a7, d[0], d[1], d[2], d[3], d[4],
                                                        d[5], d[6], d[7]);
}

template <typename T>
T at(const unsigned char *p, unsigned off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

lift_x01 draw_poly4g(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                     uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                     double d7) {
    // The eight stack floats (8-byte slots at the caller's sp + 0 .. + 0x38).
    unsigned char in_stack[0x80] = {};
    if (lift_sp_pass != 0) {
        std::memcpy(in_stack, reinterpret_cast<const void *>(lift_sp_pass), sizeof in_stack);
        lift_sp_pass = 0;
    }
    auto *self = reinterpret_cast<unsigned char *>(a0);
    const uint64_t ot = a1, buf = a2;
    if (ot == 0 || buf == 0 || *reinterpret_cast<uint64_t *>(buf) == 0) return lift_x01{0, a1};

    const bool filter = self[0x55] != 0;
    if (filter) call(kSetPrimDrawFilter, ot, buf, 0);

    // Outgoing stack: the 8 stack floats in the same slots, then the int at +0x40.
    alignas(16) unsigned char out_stack[0x80] = {};
    std::memcpy(out_stack, in_stack, 0x40);
    const uint32_t mode = static_cast<uint32_t>(a7);
    std::memcpy(out_stack + 0x40, &mode, 4);
    const double d[8] = {d0, d1, d2, d3, d4, d5, d6, d7};
    lift_sp_pass = reinterpret_cast<uint64_t>(out_stack);
    const uint64_t prim_addr =
        call(kSetPrimPolyGT4F, ot, buf, at<uint16_t>(self, 0x38), at<uint16_t>(self, 0x3a), a3 & 0xffffffffu,
             a4 & 0xffffffffu, a5 & 0xffffffffu, a6 & 0xffffffffu, d)
            .a;
    lift_sp_pass = 0;
    auto *prim = reinterpret_cast<unsigned char *>(prim_addr);

    const uint64_t tex = at<uint64_t>(self, 0x0);
    const uint64_t tex2 = self[0x54] == 8 ? at<uint64_t>(self, 0x18) : 0;
    std::memcpy(prim + 0x68, &tex, 8);
    std::memcpy(prim + 0x70, &tex2, 8);
    const uint16_t u = static_cast<uint16_t>(at<uint32_t>(self, 0x44));
    const uint16_t v = static_cast<uint16_t>(at<uint32_t>(self, 0x48));
    std::memcpy(prim + 0x60, &u, 2);
    std::memcpy(prim + 0x62, &v, 2);
    const uint16_t flags0 = at<uint16_t>(prim, 0xc);
    uint16_t flags = flags0 | 0x40;
    if (self[0x56] != 0) flags = flags0 | 0x48;
    if (self[0x57] != 0) flags |= 0x10;
    if (self[0x58] != 0) flags |= 0x04;
    std::memcpy(prim + 0xc, &flags, 2);

    if (filter) call(kSetPrimDrawFilter, ot, buf, 1);
    return lift_x01{prim_addr, ot};
}

lift_x01 mem_card_access_base_deleting_dtor(uint64_t a0, uint64_t a1, uint64_t, uint64_t, uint64_t, uint64_t,
                                            uint64_t, uint64_t, double, double, double, double, double, double,
                                            double, double) {
    std::fprintf(stderr, "CMemCardAccessBase deleting destructor (0x34247c) reached: the original traps here (brk #1)\n");
    std::abort();
    return lift_x01{a0, a1};
}

}  // namespace

static lift_fn_register lift_reg_xp_picture_draw_poly4g(0x3f8dc8UL, reinterpret_cast<void *>(&draw_poly4g));
static lift_fn_register lift_reg_mem_card_access_base_d0(0x34247cUL,
                                                         reinterpret_cast<void *>(&mem_card_access_base_deleting_dtor));
