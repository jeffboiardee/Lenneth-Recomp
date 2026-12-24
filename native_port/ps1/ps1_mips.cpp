#include "native_port/ps1/ps1_mips.h"

#include <cstdio>
#include <string>

namespace valkyrie::ps1 {
namespace {

constexpr std::uint32_t kMagic = 0x80ffff00u;  // return address of a call() from outside

std::int32_t s32(std::uint32_t x) { return static_cast<std::int32_t>(x); }
std::int32_t s16(std::uint32_t x) { return static_cast<std::int16_t>(x & 0xffff); }
std::int32_t s8(std::uint32_t x) { return static_cast<std::int8_t>(x & 0xff); }

[[noreturn]] void fail(const char *what, std::uint32_t value, std::uint32_t pc) {
    char buf[96];
    std::snprintf(buf, sizeof buf, "MIPS: %s %u at %08x", what, value, pc);
    throw std::runtime_error(buf);
}

}  // namespace

Mips::Mips() : ram(0x200000, 0), spuram(0x80000, 0) {}

void Mips::hook(std::uint32_t pc, Hook fn) {
    for (auto &h : hooks_) {
        if (h.first == pc) {
            h.second = std::move(fn);
            return;
        }
    }
    hooks_.emplace_back(pc, std::move(fn));
    const std::uint32_t bit = (pc >> 2) & 4095;
    hook_filter_[bit >> 6] |= std::uint64_t{1} << (bit & 63);
}

std::uint32_t Mips::rd(std::uint32_t a, int n) const {
    const std::uint32_t p = a & 0x1fffffffu;
    if (p < 0x800000) {
        std::uint32_t v = 0;
        for (int i = 0; i < n; ++i) v |= static_cast<std::uint32_t>(ram[(p + i) & 0x1fffff]) << (8 * i);
        return v;
    }
    if (p >= 0x1f800000 && p < 0x1f800400) {
        std::uint32_t v = 0;
        for (int i = 0; i < n; ++i) v |= static_cast<std::uint32_t>(scratch_[(p - 0x1f800000 + i) & 1023]) << (8 * i);
        return v;
    }
    if (p >= 0x1f801c00 && p < 0x1f801e00) {
        const std::uint32_t o = (p - 0x1f801c00) >> 1;
        std::uint32_t v = spu[o];
        if (o == (0x1ae >> 1)) v = spu[0x1aa >> 1] & 0x3f;  // SPUSTAT mirrors SPUCNT
        if (n == 4 && o + 1 < 256) v |= static_cast<std::uint32_t>(spu[o + 1]) << 16;
        return v;
    }
    return 0;
}

void Mips::wr(std::uint32_t a, int n, std::uint32_t v) {
    const std::uint32_t p = a & 0x1fffffffu;
    if (p < 0x800000) {
        for (int i = 0; i < n; ++i) ram[(p + i) & 0x1fffff] = static_cast<std::uint8_t>(v >> (8 * i));
        return;
    }
    if (p >= 0x1f800000 && p < 0x1f800400) {
        for (int i = 0; i < n; ++i) scratch_[(p - 0x1f800000 + i) & 1023] = static_cast<std::uint8_t>(v >> (8 * i));
        return;
    }
    if (p >= 0x1f801c00 && p < 0x1f801e00) {
        const std::uint32_t o = p - 0x1f801c00;
        for (int k = 0; k < (n > 2 ? n : 2); k += 2) {
            const std::uint16_t hv = static_cast<std::uint16_t>((static_cast<std::uint64_t>(v) >> (8 * k)) & 0xffff);
            const std::uint32_t oo = o + static_cast<std::uint32_t>(k);
            if ((oo >> 1) >= 256) break;
            spu[oo >> 1] = hv;
            log.push_back({tick, static_cast<std::uint16_t>(oo), hv});
            if (oo == 0x1a6) xfer_ = static_cast<std::uint32_t>(hv) * 8;
            if (oo == 0x1a8) {  // manual transfer FIFO
                spuram[xfer_ & 0x7ffff] = static_cast<std::uint8_t>(hv & 0xff);
                spuram[(xfer_ + 1) & 0x7ffff] = static_cast<std::uint8_t>(hv >> 8);
                xfer_ += 2;
            }
        }
    }
}

std::uint32_t Mips::call(std::uint32_t entry, std::initializer_list<std::uint32_t> args, long long limit) {
    int i = 0;
    for (std::uint32_t a : args) r[4 + i++] = a;
    r[31] = kMagic;
    if (r[29] == 0) r[29] = 0x801ffe00u;
    std::uint32_t pc = entry, npc = pc + 4;
    long long count = 0;
    while (pc != kMagic) {
        if (++count > limit) fail("step limit", 0, pc);
        switch (pc) {
        case 0xa0: case 0xb0: case 0xc0: case 0x800000a0: case 0x800000b0: case 0x800000c0:
            r[2] = 0;  // BIOS call
            pc = r[31];
            npc = pc + 4;
            continue;
        default: break;
        }
        const std::uint32_t bit = (pc >> 2) & 4095;
        if (hook_filter_[bit >> 6] >> (bit & 63) & 1) {
            bool hooked = false;
            for (auto &h : hooks_) {
                if (h.first == pc) {
                    r[2] = h.second(*this);
                    hooked = true;
                    break;
                }
            }
            if (hooked) {
                pc = r[31];
                npc = pc + 4;
                continue;
            }
        }
        const std::uint32_t ins = rd(pc, 4);
        const std::uint32_t cpc = pc;
        pc = npc;
        npc = pc + 4;
        const std::uint32_t op = ins >> 26, rs = (ins >> 21) & 31, rt = (ins >> 16) & 31, imm = ins & 0xffff;
        std::uint32_t v = 0;
        if (op == 0) {
            const std::uint32_t rdn = (ins >> 11) & 31, sh = (ins >> 6) & 31, f = ins & 63;
            switch (f) {
            case 0: v = r[rt] << sh; break;
            case 2: v = r[rt] >> sh; break;
            case 3: v = static_cast<std::uint32_t>(s32(r[rt]) >> sh); break;
            case 4: v = r[rt] << (r[rs] & 31); break;
            case 6: v = r[rt] >> (r[rs] & 31); break;
            case 7: v = static_cast<std::uint32_t>(s32(r[rt]) >> (r[rs] & 31)); break;
            case 8: npc = r[rs]; continue;  // jr
            case 9: {                       // jalr
                const std::uint32_t t = r[rs];
                r[rdn] = cpc + 8;
                npc = t;
                r[0] = 0;
                continue;
            }
            case 12: case 13: continue;  // syscall, break
            case 16: v = hi; break;
            case 17: hi = r[rs]; continue;
            case 18: v = lo; break;
            case 19: lo = r[rs]; continue;
            case 24: {
                const std::int64_t p = static_cast<std::int64_t>(s32(r[rs])) * s32(r[rt]);
                lo = static_cast<std::uint32_t>(p);
                hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32);
                continue;
            }
            case 25: {
                const std::uint64_t p = static_cast<std::uint64_t>(r[rs]) * r[rt];
                lo = static_cast<std::uint32_t>(p);
                hi = static_cast<std::uint32_t>(p >> 32);
                continue;
            }
            case 26: {
                const std::int64_t a = s32(r[rs]), b = s32(r[rt]);
                if (b == 0) {
                    lo = a < 0 ? 1u : 0xffffffffu;
                    hi = static_cast<std::uint32_t>(a);
                } else {
                    const std::int64_t q = a / b;  // truncates toward zero, as the hardware does
                    lo = static_cast<std::uint32_t>(q);
                    hi = static_cast<std::uint32_t>(a - q * b);
                }
                continue;
            }
            case 27: {
                const std::uint32_t a = r[rs], b = r[rt];
                if (b == 0) {
                    lo = 0xffffffffu;
                    hi = a;
                } else {
                    lo = a / b;
                    hi = a % b;
                }
                continue;
            }
            case 32: case 33: v = r[rs] + r[rt]; break;
            case 34: case 35: v = r[rs] - r[rt]; break;
            case 36: v = r[rs] & r[rt]; break;
            case 37: v = r[rs] | r[rt]; break;
            case 38: v = r[rs] ^ r[rt]; break;
            case 39: v = ~(r[rs] | r[rt]); break;
            case 42: v = s32(r[rs]) < s32(r[rt]) ? 1 : 0; break;
            case 43: v = r[rs] < r[rt] ? 1 : 0; break;
            default: fail("special", f, cpc);
            }
            if (rdn) r[rdn] = v;
            continue;
        }
        if (op == 1) {  // bltz / bgez / bltzal / bgezal
            const bool c = (rt & 1) == 0 ? s32(r[rs]) < 0 : s32(r[rs]) >= 0;
            if (rt & 0x10) r[31] = cpc + 8;
            if (c) npc = pc + (static_cast<std::uint32_t>(s16(imm)) << 2);
            continue;
        }
        if (op == 2) {
            npc = (pc & 0xf0000000u) | ((ins & 0x3ffffff) << 2);
            continue;
        }
        if (op == 3) {
            r[31] = cpc + 8;
            npc = (pc & 0xf0000000u) | ((ins & 0x3ffffff) << 2);
            continue;
        }
        if (op >= 4 && op <= 7) {
            const std::uint32_t a = r[rs];
            const bool c = op == 4 ? a == r[rt] : op == 5 ? a != r[rt] : op == 6 ? s32(a) <= 0 : s32(a) > 0;
            if (c) npc = pc + (static_cast<std::uint32_t>(s16(imm)) << 2);
            continue;
        }
        switch (op) {
        case 8: case 9: v = r[rs] + static_cast<std::uint32_t>(s16(imm)); break;
        case 10: v = s32(r[rs]) < s16(imm) ? 1 : 0; break;
        case 11: v = r[rs] < static_cast<std::uint32_t>(s16(imm)) ? 1 : 0; break;
        case 12: v = r[rs] & imm; break;
        case 13: v = r[rs] | imm; break;
        case 14: v = r[rs] ^ imm; break;
        case 15: v = imm << 16; break;
        case 16:  // COP0: mfc0 (status reads as 0x10000000); the rest is ignored
            if (rs != 0) continue;
            v = ((ins >> 11) & 31) == 12 ? 0x10000000u : 0;
            break;
        default:
            if (op < 32) fail("op", op, cpc);
            {
                const std::uint32_t a = r[rs] + static_cast<std::uint32_t>(s16(imm));
                const std::uint32_t k = a & 3;
                switch (op) {
                case 32: v = static_cast<std::uint32_t>(s8(rd(a, 1))); break;
                case 33: v = static_cast<std::uint32_t>(s16(rd(a, 2))); break;
                case 35: v = rd(a, 4); break;
                case 36: v = rd(a, 1); break;
                case 37: v = rd(a, 2); break;
                case 34: {  // lwl
                    const std::uint32_t w = rd(a & ~3u, 4);
                    v = (r[rt] & (0x00ffffffu >> (8 * k))) | (w << (24 - 8 * k));
                    break;
                }
                case 38: {  // lwr
                    const std::uint32_t w = rd(a & ~3u, 4);
                    const std::uint32_t keep = k ? static_cast<std::uint32_t>(0xffffff00ull << (24 - 8 * k)) : 0u;
                    v = (r[rt] & keep) | (w >> (8 * k));
                    break;
                }
                case 40: wr(a, 1, r[rt]); continue;
                case 41: wr(a, 2, r[rt]); continue;
                case 43: wr(a, 4, r[rt]); continue;
                case 42: {  // swl
                    const std::uint32_t w = rd(a & ~3u, 4);
                    wr(a & ~3u, 4, (w & static_cast<std::uint32_t>(0xffffff00ull << (8 * k))) | (r[rt] >> (24 - 8 * k)));
                    continue;
                }
                case 46: {  // swr
                    const std::uint32_t w = rd(a & ~3u, 4);
                    const std::uint32_t keep = k ? (0x00ffffffu >> (24 - 8 * k)) : 0u;
                    wr(a & ~3u, 4, (w & keep) | (r[rt] << (8 * k)));
                    continue;
                }
                case 50: case 58: continue;  // lwc2 / swc2
                default: fail("op", op, cpc);
                }
            }
        }
        if (rt) r[rt] = v;
    }
    return r[2];
}

}  // namespace valkyrie::ps1
