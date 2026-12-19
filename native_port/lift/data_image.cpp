#include "native_port/lift/data_image.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

unsigned char* lift_data_base = nullptr;

namespace {

// Reads a whole file into a malloc'd buffer. Returns nullptr on failure and sets *size_out on success.
unsigned char* read_whole_file(const char* path, std::size_t* size_out) {
    std::FILE* f = std::fopen(path, "rb");
    if (!f) return nullptr;
    if (std::fseek(f, 0, SEEK_END) != 0) {
        std::fclose(f);
        return nullptr;
    }
    long size = std::ftell(f);
    if (size <= 0 || std::fseek(f, 0, SEEK_SET) != 0) {
        std::fclose(f);
        return nullptr;
    }
    unsigned char* buf = static_cast<unsigned char*>(std::malloc(static_cast<std::size_t>(size)));
    if (!buf) {
        std::fclose(f);
        return nullptr;
    }
    bool ok = std::fread(buf, 1, static_cast<std::size_t>(size), f) == static_cast<std::size_t>(size);
    std::fclose(f);
    if (!ok) {
        std::free(buf);
        return nullptr;
    }
    *size_out = static_cast<std::size_t>(size);
    return buf;
}

}  // namespace

int lift_data_load(const char* path) {
    std::size_t size = 0;
    unsigned char* buf = read_whole_file(path, &size);
    if (!buf) return -1;

    // The sidecar lists byte offsets of 8-byte words that hold an original data vaddr. Each is rewritten to
    // the host address of that data. Code vaddrs are not listed and keep resolving through lift_resolve.
    std::string relocs_path = std::string(path) + ".relocs";
    std::size_t relocs_size = 0;
    unsigned char* relocs = read_whole_file(relocs_path.c_str(), &relocs_size);
    if (!relocs) {
        std::fprintf(stderr, "lift_data_load: missing relocation sidecar %s\n", relocs_path.c_str());
        std::free(buf);
        return -1;
    }
    if (relocs_size % 4 != 0) {
        std::fprintf(stderr, "lift_data_load: malformed relocation sidecar %s\n", relocs_path.c_str());
        std::free(relocs);
        std::free(buf);
        return -1;
    }
    for (std::size_t i = 0; i < relocs_size; i += 4) {
        std::uint32_t off = 0;
        std::memcpy(&off, relocs + i, 4);
        if (static_cast<std::size_t>(off) + 8 > size) {
            std::fprintf(stderr, "lift_data_load: relocation offset 0x%x out of range\n", static_cast<unsigned>(off));
            std::free(relocs);
            std::free(buf);
            return -1;
        }
        std::uint64_t vaddr = 0;
        std::memcpy(&vaddr, buf + off, 8);
        if (vaddr < LIFT_DATA_IMAGE_LO || vaddr - LIFT_DATA_IMAGE_LO >= size) {
            std::fprintf(stderr, "lift_data_load: target 0x%llx at offset 0x%x is outside the image\n",
                         static_cast<unsigned long long>(vaddr), static_cast<unsigned>(off));
            std::free(relocs);
            std::free(buf);
            return -1;
        }
        std::uintptr_t host = reinterpret_cast<std::uintptr_t>(buf + (vaddr - LIFT_DATA_IMAGE_LO));
        std::memcpy(buf + off, &host, 8);
    }
    std::free(relocs);

    lift_data_base = buf;
    lift_fixup_cxx_import_slots();
    lift_fixup_static_colors();
    lift_fixup_static_lists();
    lift_fixup_static_strings();
    return 0;
}
