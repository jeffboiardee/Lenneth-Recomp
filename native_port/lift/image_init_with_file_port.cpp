#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Image::initWithImageFile(std::string const&), 0x72e8c0.
//
// The FileUtils slot 0x40 target is the hand port at 0x726560, which takes and returns host std::string,
// so the name is converted with lift_string_to_std. The slot 0x20 call returns a Data through the
// caller's return slot. It is called through a 24-byte struct so the compiler passes x8 as the return
// pointer; only the first 16 bytes (the Data) are read.

std::string lift_string_to_std(const void *blob);

namespace {

constexpr unsigned long kFullPathSlot = 0x40;
constexpr unsigned long kFileDataSlot = 0x20;
constexpr unsigned long kPathOffset = 0x140;
constexpr unsigned long kPathSizeOffset = 0x148;
constexpr unsigned long kPathDataOffset = 0x150;

struct DataReturn {
    unsigned char bytes[24];
};

unsigned char *bytes(void *p) {
    return reinterpret_cast<unsigned char *>(p);
}

std::uint64_t vtable_entry(void *obj, unsigned long offset) {
    return *reinterpret_cast<std::uint64_t *>(*reinterpret_cast<std::uint64_t *>(obj) + offset);
}

// Image::initWithImageFile. Returns 1 on success, 0 on failure.
long image_init_with_image_file(void *self, const void *name) {
    void *fileUtils = reinterpret_cast<void *>(lift_fcall(0x2c0320UL));

    const std::string host_name = lift_string_to_std(name);
    using FullPathFn = std::string (*)(const void *, const std::string &);
    const std::string full_path =
        reinterpret_cast<FullPathFn>(lift_resolve(vtable_entry(fileUtils, kFullPathSlot)))(fileUtils, host_name);

    // Replace the cached path at self+0x140. The old long buffer is freed, as the binary does.
    unsigned char *path = bytes(self) + kPathOffset;
    if ((path[0] & 1) == 0) {
        *reinterpret_cast<std::uint16_t *>(path) = 0;
    } else {
        unsigned char *old_data = *reinterpret_cast<unsigned char **>(bytes(self) + kPathDataOffset);
        old_data[0] = 0;
        *reinterpret_cast<std::uint64_t *>(bytes(self) + kPathSizeOffset) = 0;
        ::operator delete(old_data);
        *reinterpret_cast<std::uint64_t *>(path) = 0;
    }
    lift_string full_path_blob{};
    lift_string_assign(&full_path_blob, full_path.data(), full_path.size());
    std::memcpy(path, &full_path_blob, sizeof full_path_blob);

    using FileDataFn = DataReturn (*)(const void *, const void *);
    const DataReturn data_ret =
        reinterpret_cast<FileDataFn>(lift_resolve(vtable_entry(fileUtils, kFileDataSlot)))(fileUtils, path);

    std::uint64_t data_bytes = 0;
    std::uint64_t data_size = 0;
    std::memcpy(&data_bytes, data_ret.bytes, sizeof data_bytes);
    std::memcpy(&data_size, data_ret.bytes + 8, sizeof data_size);

    long result = 0;
    if (data_bytes != 0 && data_size != 0) {
        result = lift_fcall(0x72e9e0UL, self, reinterpret_cast<void *>(data_bytes), data_size);
    }
    // Data::~Data releases the file buffer.
    std::free(reinterpret_cast<void *>(data_bytes));
    return result & 1;
}

}  // namespace

static lift_fn_register lift_reg_image_init_with_image_file(0x72e8c0UL,
                                                            reinterpret_cast<void *>(&image_init_with_image_file));
