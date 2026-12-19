#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

constexpr unsigned long kRenderCommandInit = 0x77aefcUL;

constexpr uint32_t kXxhPrime1 = 2654435761U;
constexpr uint32_t kXxhPrime2 = 2246822519U;
constexpr uint32_t kXxhPrime3 = 3266489917U;

uint32_t rotl32(uint32_t x, int r) { return (x << r) | (x >> (32 - r)); }

// XXH32 with seed 0 over the 16-byte input the engine hashes here: one full stripe, no tail.
uint32_t xxh32_16(const uint32_t lanes[4]) {
    uint32_t v[4] = {kXxhPrime1 + kXxhPrime2, kXxhPrime2, 0U, 0U - kXxhPrime1};
    for (int i = 0; i < 4; ++i) {
        v[i] = rotl32(v[i] + lanes[i] * kXxhPrime2, 13) * kXxhPrime1;
    }
    uint32_t h = rotl32(v[0], 1) + rotl32(v[1], 7) + rotl32(v[2], 12) + rotl32(v[3], 18);
    h += 16U;
    h ^= h >> 15;
    h *= kXxhPrime2;
    h ^= h >> 13;
    h *= kXxhPrime3;
    h ^= h >> 16;
    return h;
}

// Hand port of cocos2d::TrianglesCommand::init(float, unsigned, GLProgramState*, BlendFunc, Triangles const&,
// Mat4 const&, unsigned) (vaddr 0x78be88). Takes the resolved GL texture name. Field offsets follow the
// original: +0x18 material ID, +0x1c texture, +0x20 state, +0x28 state's inner pointer, +0x30 blend,
// +0x38 Triangles, +0x50 Mat4, +0x11 uniform flag.
void triangles_command_init_gl(void *self, float z, uint32_t texture_id, void *state, uint64_t blend,
                               const void *triangles, const void *mat, unsigned int flags) {
    auto *cmd = static_cast<unsigned char *>(self);
    auto *src_tri = static_cast<const unsigned char *>(triangles);
    auto *state_bytes = static_cast<unsigned char *>(state);

    lift_fcall(kRenderCommandInit, self, z, mat, flags);

    std::memcpy(cmd + 0x38, src_tri, 16);
    std::memcpy(cmd + 0x48, src_tri + 0x10, 8);
    int32_t index_count = 0;
    std::memcpy(&index_count, cmd + 0x4c, sizeof(index_count));
    if (index_count % 3 != 0) {
        index_count -= index_count % 3;
        std::memcpy(cmd + 0x4c, &index_count, sizeof(index_count));
    }
    std::memcpy(cmd + 0x50, mat, 64);

    uint32_t blend_src = static_cast<uint32_t>(blend);
    uint32_t blend_dst = static_cast<uint32_t>(blend >> 32);
    void *state_inner = nullptr;
    std::memcpy(&state_inner, state_bytes + 0xb8, sizeof(state_inner));

    uint32_t cur_texture = 0;
    uint32_t cur_src = 0;
    uint32_t cur_dst = 0;
    void *cur_state = nullptr;
    void *cur_state_inner = nullptr;
    std::memcpy(&cur_texture, cmd + 0x1c, 4);
    std::memcpy(&cur_src, cmd + 0x30, 4);
    std::memcpy(&cur_dst, cmd + 0x34, 4);
    std::memcpy(&cur_state, cmd + 0x20, sizeof(cur_state));
    std::memcpy(&cur_state_inner, cmd + 0x28, sizeof(cur_state_inner));
    if (cur_texture == texture_id && cur_src == blend_src && cur_dst == blend_dst && cur_state == state &&
        cur_state_inner == state_inner) {
        return;
    }

    std::memcpy(cmd + 0x1c, &texture_id, 4);
    std::memcpy(cmd + 0x30, &blend_src, 4);
    std::memcpy(cmd + 0x34, &blend_dst, 4);
    std::memcpy(cmd + 0x20, &state, sizeof(state));
    std::memcpy(cmd + 0x28, &state_inner, sizeof(state_inner));

    int64_t uniform_count = 0;
    std::memcpy(&uniform_count, state_bytes + 0x50, sizeof(uniform_count));
    uint32_t material_id = 0;
    if (uniform_count >= 1) {
        cmd[0x11] = 1;
    } else {
        uint32_t lanes[4];
        std::memcpy(&lanes[0], static_cast<unsigned char *>(state_inner) + 0xc, 4);
        lanes[1] = texture_id;
        lanes[2] = blend_src;
        lanes[3] = blend_dst;
        material_id = xxh32_16(lanes);
    }
    std::memcpy(cmd + 0x18, &material_id, 4);
}

}  // namespace

static lift_fn_register lift_reg_triangles_command_init_gl(0x78be88UL,
                                                           reinterpret_cast<void *>(&triangles_command_init_gl));
