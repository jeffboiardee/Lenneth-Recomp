// Checks the hand-ported png_create_png_struct with the libpng helpers faked. The data image is a zeroed buffer
// with the zalloc and zfree slots filled in.

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Same asm label as lift/png_create_struct.cpp, so the test links against the bound C symbol.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

extern "C" void *lift_c_png_create_png_struct(const char *user_png_ver, void *error_ptr, void *error_fn,
                                              void *warn_fn, void *mem_ptr, void *malloc_fn, void *free_fn)
    LIFT_C_LABEL("png_create_png_struct");

// Matches LIFT_DATA_IMAGE_LO in native_port/lift/data_image.h. The port reads the slots at vaddrs 0xac0c80,
// 0xac0390, and 0xac5a28, so the buffer covers them.
static const std::uintptr_t kImageLo = 0x2d8820;
static unsigned char g_image[0x900000];
unsigned char *lift_data_base = g_image;

static const std::uintptr_t kZallocVaddr = 0xac0390;
static const std::uintptr_t kZfreeVaddr = 0xac5a28;
static const std::uintptr_t kFakeZalloc = 0x1111;
static const std::uintptr_t kFakeZfree = 0x2222;

static int g_version_ok = 1;
static int g_malloc_ok = 1;
static void *g_seen_png = nullptr;
static void *g_mem_ptr = nullptr;
static void *g_error_ptr = nullptr;
static std::uint32_t g_width_at_set_error = 0;
static std::size_t g_malloc_size = 0;
static void *g_malloc_result = nullptr;
static unsigned char g_fake_result[0x560];

static int g_failures = 0;
#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) {                                                 \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                              \
        }                                                              \
    } while (0)

extern "C" {
void png_set_mem_fn(void *png, void *mem_ptr, void *, void *) {
    g_seen_png = png;
    g_mem_ptr = mem_ptr;
}
void png_set_error_fn(void *png, void *error_ptr, void *, void *) {
    g_seen_png = png;
    g_error_ptr = error_ptr;
    g_width_at_set_error = *reinterpret_cast<std::uint32_t *>(static_cast<unsigned char *>(png) + 0x494);
}
void png_user_version_check(void *png, const char *) {
    if (!g_version_ok) *reinterpret_cast<std::uint32_t *>(static_cast<unsigned char *>(png) + 0x168) |= 0x20000;
}
void *png_malloc_warn(void *, std::size_t n) {
    g_malloc_size = n;
    if (!g_malloc_ok) return nullptr;
    g_malloc_result = g_fake_result;
    std::memset(g_fake_result, 0xcc, sizeof g_fake_result);
    return g_malloc_result;
}
}

static void reset_fakes() {
    g_version_ok = 1;
    g_malloc_ok = 1;
    g_malloc_result = nullptr;
    g_malloc_size = 0;
    std::memset(g_fake_result, 0xcc, sizeof g_fake_result);
}

int main() {
    std::uintptr_t zalloc_value = kFakeZalloc;
    std::uintptr_t zfree_value = kFakeZfree;
    std::memcpy(&g_image[kZallocVaddr - kImageLo], &zalloc_value, sizeof zalloc_value);
    std::memcpy(&g_image[kZfreeVaddr - kImageLo], &zfree_value, sizeof zfree_value);

    // Success path: the returned struct is the 0x560-byte malloc result, filled from the temp struct.
    reset_fakes();
    int mem_marker = 0;
    int err_marker = 0;
    void *result = lift_c_png_create_png_struct("1.6.37", &err_marker, nullptr, nullptr, &mem_marker, nullptr,
                                                nullptr);
    CHECK(result == g_fake_result);
    CHECK(g_malloc_size == 0x560);
    CHECK(g_mem_ptr == &mem_marker);
    CHECK(g_error_ptr == &err_marker);
    CHECK(g_width_at_set_error == 0x7fffffff);

    auto *bytes = static_cast<unsigned char *>(result);
    std::uintptr_t got_zalloc, got_zfree, got_opaque, got_longjmp, got_jmp_ptr, got_jmp_size;
    std::memcpy(&got_zalloc, bytes + 0x1b8, sizeof got_zalloc);
    std::memcpy(&got_zfree, bytes + 0x1c0, sizeof got_zfree);
    std::memcpy(&got_opaque, bytes + 0x1c8, sizeof got_opaque);
    std::memcpy(&got_longjmp, bytes + 0x100, sizeof got_longjmp);
    std::memcpy(&got_jmp_ptr, bytes + 0x108, sizeof got_jmp_ptr);
    std::memcpy(&got_jmp_size, bytes + 0x110, sizeof got_jmp_size);
    CHECK(got_zalloc == kFakeZalloc);
    CHECK(got_zfree == kFakeZfree);
    CHECK(got_opaque == reinterpret_cast<std::uintptr_t>(result));
    CHECK(got_longjmp == 0);
    CHECK(got_jmp_ptr == 0);
    CHECK(got_jmp_size == 0);
    std::uint32_t user_w, user_h;
    std::memcpy(&user_w, bytes + 0x494, sizeof user_w);
    std::memcpy(&user_h, bytes + 0x498, sizeof user_h);
    CHECK(user_w == 0x7fffffff);
    CHECK(user_h == 0x7fffffff);

    // Version check failure returns NULL and does not allocate.
    reset_fakes();
    g_version_ok = 0;
    CHECK(lift_c_png_create_png_struct("bad", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr) == nullptr);
    CHECK(g_malloc_size == 0);

    // Allocation failure returns NULL.
    reset_fakes();
    g_malloc_ok = 0;
    CHECK(lift_c_png_create_png_struct("1.6.37", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr) == nullptr);
    CHECK(g_malloc_size == 0x560);

    if (g_failures == 0) std::printf("png_create_struct_test: all checks passed\n");
    return g_failures == 0 ? 0 : 1;
}
