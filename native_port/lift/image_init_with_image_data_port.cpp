#include <cstdlib>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Image::initWithImageData(unsigned char const*, long), 0x72e9e0, replacing the
// generated body. That body called ZipUtils and Image helpers through variadic, namespace-scoped
// prototypes with no definitions, so the link bound them to trap stubs. Each callee is called here
// by its ELF address instead.
namespace {

constexpr unsigned long kIsCCZBuffer = 0x75c970UL;
constexpr unsigned long kIsGZipBuffer = 0x75caccUL;
constexpr unsigned long kInflateMemory = 0x75c620UL;
constexpr unsigned long kInflateCCZBuffer = 0x75caf8UL;
constexpr unsigned long kTgaLoadBuffer = 0x75c030UL;
constexpr unsigned long kDetectFormat = 0x72ecc0UL;
constexpr unsigned long kInitWithJpgData = 0x72f1f8UL;
constexpr unsigned long kInitWithPngData = 0x72eddcUL;
constexpr unsigned long kInitWithTGAData = 0x72fb94UL;
constexpr unsigned long kInitWithPVRv2Data = 0x73008cUL;
constexpr unsigned long kInitWithPVRv3Data = 0x7304e0UL;
constexpr unsigned long kInitWithETCData = 0x72f3e0UL;
constexpr unsigned long kInitWithS3TCData = 0x72f4e4UL;
constexpr unsigned long kInitWithATITCData = 0x72f844UL;

unsigned int init_with_image_data(void *self, const unsigned char *data, long size) {
    unsigned int result = 0;
    if (data == nullptr || size <= 0) {
        return result;
    }

    unsigned char *buffer = nullptr;
    if (lift_fcall(kIsCCZBuffer, data, size) & 1) {
        size = static_cast<int>(lift_fcall(kInflateCCZBuffer, data, size, &buffer));
    } else if (lift_fcall(kIsGZipBuffer, data, size) & 1) {
        size = lift_fcall(kInflateMemory, data, size, &buffer);
    } else {
        buffer = const_cast<unsigned char *>(data);
    }

    const int format = static_cast<int>(lift_fcall(kDetectFormat, self, buffer, size));
    *reinterpret_cast<int *>(static_cast<unsigned char *>(self) + 0x2c) = format;
    switch (format) {
    case 0:
        result = static_cast<unsigned int>(lift_fcall(kInitWithJpgData, buffer, size));
        break;
    case 1:
        result = static_cast<unsigned int>(lift_fcall(kInitWithPngData, self, buffer, size));
        break;
    case 4:
        if ((lift_fcall(kInitWithPVRv2Data, self, buffer, size) & 1) == 0) {
            result = static_cast<unsigned int>(lift_fcall(kInitWithPVRv3Data, self, buffer, size));
        } else {
            result = 1;
        }
        break;
    case 5:
        result = static_cast<unsigned int>(lift_fcall(kInitWithETCData, self, buffer, size));
        break;
    case 6:
        lift_fcall(kInitWithS3TCData, self, buffer, size);
        result = 1;
        break;
    case 7:
        lift_fcall(kInitWithATITCData, self, buffer, size);
        result = 1;
        break;
    default: {
        int *tga = reinterpret_cast<int *>(lift_fcall(kTgaLoadBuffer, buffer, size));
        if (tga == nullptr || *tga != 0) {
            result = 0;
        } else {
            result = static_cast<unsigned int>(lift_fcall(kInitWithTGAData, self, tga));
        }
        std::free(tga);
        break;
    }
    }
    if (buffer != data) {
        std::free(buffer);
    }
    return result & 1;
}

}  // namespace

static lift_fn_register lift_reg_image_init_with_image_data(
    0x72e9e0UL, reinterpret_cast<void *>(&init_with_image_data));
