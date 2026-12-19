#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "native_port/lift/ndk_umap.h"

// Layouts shared by the GLProgram slot tables and the GLProgramState tables (libc++ unordered_map backed).
// The lifted GLProgramState code reads these entries directly, so the sizes below must match the Ghidra bodies.
namespace valk_gl {

// Program uniform and attribute table value: location, size, type, then the name.
struct SlotValue {
    int location;
    int size;
    int type;
    int pad;
    std::string name;
};
static_assert(sizeof(SlotValue) == 0x28, "slot value size must match the lifted sink");
static_assert(offsetof(SlotValue, name) == 0x10, "slot name offset must match the lifted sink");

// GLProgramState location map value (int -> UniformValue), stored inline in the node at +0x18.
struct UniformValue {
    SlotValue *uniform;
    void *program;
    int kind;
    int pad;
    float payload[4];
    unsigned char tail[0x30];
};
static_assert(sizeof(UniformValue) == 0x58, "uniform value size must match the lifted sink");
static_assert(offsetof(UniformValue, kind) == 0x10, "uniform kind offset must match the lifted sink");
static_assert(offsetof(UniformValue, payload) == 0x18, "uniform payload offset must match the lifted sink");

// GLProgramState attribute map value (string -> VertexAttribValue), stored inline in the node at +0x28.
// The enabled byte is the high byte of the 2-byte flags field at +0x08 (node+0x31 in the lifted code).
struct VertexAttribValue {
    SlotValue *slot;
    std::uint8_t flags_low;
    std::uint8_t enabled;
    unsigned char tail[0x1e];
};
static_assert(sizeof(VertexAttribValue) == 0x28, "vertex attrib value size must match the lifted sink");

inline ndk_umap::Table &table_at(void *object, std::size_t offset) {
    return *reinterpret_cast<ndk_umap::Table *>(static_cast<unsigned char *>(object) + offset);
}

template <class E>
E *list_head(const ndk_umap::Table &t) {
    return reinterpret_cast<E *>(t.first);
}

template <class E>
E *list_next(const E *e) {
    return reinterpret_cast<E *>(e->next);
}

// Decodes a libc++ std::string (24 bytes, little-endian) that was built by lifted code.
inline std::string lift_name(const void *s) {
    const auto *bytes = static_cast<const unsigned char *>(s);
    if ((bytes[0] & 1) == 0) {
        return std::string(reinterpret_cast<const char *>(bytes + 1), bytes[0] >> 1);
    }
    std::size_t size = 0;
    const char *data = nullptr;
    std::memcpy(&size, bytes + 8, sizeof size);
    std::memcpy(&data, bytes + 16, sizeof data);
    return std::string(data, size);
}

// GLProgram::getUniform / getVertexAttrib: the node's value, or null when the name is absent.
inline SlotValue *program_slot(void *program, std::size_t table_offset, const std::string &key) {
    ndk_umap::Table &t = table_at(program, table_offset);
    auto *entry = ndk_umap::find<std::string, SlotValue>(&t, key, ndk_umap::hash_of(key));
    return entry ? &entry->value : nullptr;
}

// GLProgramState::setUniformFloat(const std::string&, float) for a C++ caller.
void set_uniform_float(void *state, const std::string &name, float value);

}  // namespace valk_gl
