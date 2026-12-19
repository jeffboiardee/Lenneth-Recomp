#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of WindowManager::getInstance() (ELF 0x3af550), WindowManager::setLayer(Node*) (ELF 0x3af95c), and
// SpriteNumberManager::setLayer(Node*) (ELF 0x3b0d60).
// Layout: WindowManager is a vector<WINDOW_DATA> at +0x0 (begin, end, cap), the layer at +0x18, and a count at +0x20.
// WINDOW_DATA is 0x140 bytes and is constructed in place by WINDOW_DATA::WINDOW_DATA(int, Node*) (ELF 0x3ae4a8, TEMP no-op).
// Divergences:
//   - The singleton lives on the heap instead of in .bss, and its guard is a static bool. Process-lifetime
//     singletons are not destroyed, matching the other ports.
//   - WindowManager::setLayer reserves 11 entries with std::vector::reserve (libc++ internal, unavailable on host).
//     The buffer is allocated directly. setLayer only runs on an empty vector (Lib_SceneManager::init calls it once),
//     so the existing elements are not moved.

namespace {

constexpr unsigned long kWindowDataBytes = 0x140;
constexpr std::size_t kWindowDataCount = 11;
constexpr unsigned long kWindowManagerBytes = 0x38;

template <typename T>
void put(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

template <typename T>
T get(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

void *window_manager_get_instance() {
    static void *instance = nullptr;
    if (instance == nullptr) {
        instance = std::calloc(1, kWindowManagerBytes);
    }
    return instance;
}

void window_manager_set_layer(void *self, void *layer) {
    put<void *>(self, 0x18, layer);
    if (get<void *>(self, 0) == nullptr) {
        auto *storage = static_cast<unsigned char *>(std::calloc(kWindowDataCount, kWindowDataBytes));
        put<void *>(self, 0, storage);
        put<void *>(self, 8, storage);
        put<void *>(self, 0x10, storage + kWindowDataCount * kWindowDataBytes);
    }
    for (std::size_t i = 0; i < kWindowDataCount; ++i) {
        void *end = get<void *>(self, 8);
        lift_fcall(0x3ae4a8UL, end, static_cast<int>(i), layer);
        put<void *>(self, 8, static_cast<unsigned char *>(end) + kWindowDataBytes);
    }
    put<std::int32_t>(self, 0x20, 0);
}

void sprite_number_manager_set_layer(void *self, void *layer) {
    put<void *>(self, 0, layer);
    put<std::uint64_t>(self, 0x8, 0);
    put<std::int32_t>(self, 0x10, 0);
    put<std::uint64_t>(self, 0x18, 0);
    put<std::uint64_t>(self, 0x20, 0);
    put<std::uint64_t>(self, 0x28, 0);
}

// TEMP: no-op stub. The real ctor (ELF 0x3ae4a8, 980 bytes) builds the window's UI parts (PARTS_DATA::init, initBG,
// ScrollModule, ButtonDataMgr). Those are not ported yet, so each WINDOW_DATA stays zeroed.
void window_data_ctor_stub(void *, int, void *) {}

}  // namespace

static lift_fn_register lift_reg_window_data_ctor_stub(0x3ae4a8UL,
                                                       reinterpret_cast<void *>(&window_data_ctor_stub));

static lift_fn_register lift_reg_window_manager_get_instance(0x3af550UL,
                                                             reinterpret_cast<void *>(&window_manager_get_instance));
static lift_fn_register lift_reg_window_manager_set_layer(0x3af95cUL,
                                                          reinterpret_cast<void *>(&window_manager_set_layer));
static lift_fn_register lift_reg_sprite_number_manager_set_layer(0x3b0d60UL,
                                                                 reinterpret_cast<void *>(&sprite_number_manager_set_layer));
