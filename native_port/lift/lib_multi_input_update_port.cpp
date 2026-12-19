#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"

namespace {

// Lib_MultiInput::update() (ELF 0x3d815c). Makes no calls and works only on fields of this.
// Offsets: 0x20 int slot states, 0x38 pointer-sized array, 0x50 uint64 bitmask, 0x98 int counters,
// 0xb0/0xb8 vector begin/end, 0xc8/0xe0 float[4] pointers, 0xf8 float accumulator, 0xfc flag byte,
// 0x100 float previous distance.
void lib_multi_input_update(void *self) {
    auto *p = static_cast<unsigned char *>(self);
    constexpr float kFive = 5.0f;
    constexpr float kNeg1200 = -1200.0f;
    constexpr float kPos1200 = 1200.0f;

    for (int i = 0; i < 5; ++i) {
        int *slots = *reinterpret_cast<int **>(p + 0x20);
        if (slots[i] == 3) {
            int *counters = *reinterpret_cast<int **>(p + 0x98);
            counters[i] += 1;
            if (counters[i] >= 2) {
                slots[i] = 0;
                *reinterpret_cast<uint64_t *>(*reinterpret_cast<unsigned char **>(p + 0x50)) &= ~(uint64_t{1} << i);
                reinterpret_cast<uint64_t *>(*reinterpret_cast<unsigned char **>(p + 0x38))[i] = 0;
                counters[i] = 0;
            }
        }

        if (p[0xfc] == 0) {
            continue;
        }

        auto *begin = *reinterpret_cast<unsigned char **>(p + 0xb0);
        auto *end = *reinterpret_cast<unsigned char **>(p + 0xb8);
        if (((end - begin) >> 2) < 2) {
            *reinterpret_cast<float *>(p + 0xf8) = 1.0f;
            continue;
        }

        float *pos = *reinterpret_cast<float **>(p + 0xe0);
        float *copy = *reinterpret_cast<float **>(p + 0xc8);

        float dx = pos[0] - pos[2];
        float dy = pos[1] - pos[3];
        float dist = std::sqrt(dx * dx + dy * dy);
        float prev = *reinterpret_cast<float *>(p + 0x100);
        float delta = prev - dist;
        float s4 = std::sqrt(delta * delta);

        if (s4 < kFive) {
            std::memcpy(copy, pos, 4 * sizeof(float));
            s4 = 0.0f;
        } else {
            float cx = copy[0] - copy[2];
            float cy = copy[1] - copy[3];
            float len = std::sqrt(cx * cx + cy * cy);
            if (len > dist) {
                s4 = (len - dist) / kNeg1200;
            } else {
                s4 = 0.0f;
                if (len < dist) {
                    s4 = (dist - len) / kPos1200;
                }
            }
            *reinterpret_cast<float *>(p + 0x100) = dist;
        }

        *reinterpret_cast<float *>(p + 0xf8) = s4 + *reinterpret_cast<float *>(p + 0xf8);
    }
}

lift_fn_register lift_reg_lib_multi_input_update(0x3d815cUL, reinterpret_cast<void *>(&lib_multi_input_update));

}  // namespace
