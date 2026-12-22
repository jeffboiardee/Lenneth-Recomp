#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <unordered_map>
#include <vector>

#include "native_port/lift/cpk_archive.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of fine_lib::Lib_CPKManager::loadFileIDsub(int archive, int id, void **out, bool async)
// (vaddr 0x3033c0). The original asks the criFs binder for the file size, callocs size + 0x10 bytes,
// starts a criFsLoader load and (when !async) pumps criFs_ExecuteMain until the load completes.
// On the host the archive slot (self + archive*0x10) holds a valkyrie::cpk::Archive* (see
// lib_cpk_manager_bind_port.cpp), so the file is read synchronously; the async flag only affects when
// the data lands, and synchronous delivery is always valid for callers that poll for completion.
//
// Layout (from the decompile): self+0x58 = file size (written, returned as int), self+0x88 = loader
// handle (left 0 here: no loader exists), self+0x90 = loader status (left untouched).

// The soundData.cpk IDs of the music buffers handed out (HCA files over 64 KiB), so the sound manager can tell which
// track it is asked to play (custom soundtrack, audio/custom_ost.h). Sound Mode plays the loaded buffer itself, but the
// game's own music goes through the PSP At3 driver (CSoundDriver::SendMusicWaveDeley -> pspAt3Thread), which plays a
// copy: so a buffer is also known by its size and a hash of its first bytes.
namespace {
std::mutex g_loaded_mu;
struct Loaded {
    const void *buffer;
    std::size_t size;
    int id;
};
Loaded g_loaded[8];
unsigned g_loaded_next = 0;
std::unordered_map<std::uint64_t, int> g_loaded_by_content;  // content_key -> id, every music file loaded so far
std::unordered_map<std::uint64_t, int> g_small_by_content;   // the same for the shorter HCA files (voices, SE)

std::uint64_t content_key(const void *data, std::size_t size) {
    const auto *p = static_cast<const unsigned char *>(data);
    const std::size_t n = size < 4096 ? size : 4096;
    std::uint64_t h = 1469598103934665603ull;
    for (std::size_t i = 0; i < n; ++i) {
        h ^= p[i];
        h *= 1099511628211ull;
    }
    return h ^ (static_cast<std::uint64_t>(size) * 0x9e3779b97f4a7c15ull);
}
}  // namespace

void valkyrie_uvoice_note_load(const void *buffer, std::size_t size, int archive, int file_id);

int valkyrie_cpk_id_of_buffer(const void *buffer, std::size_t size) {
    if (buffer == nullptr || size <= 0x10000) return -1;
    std::lock_guard<std::mutex> lock(g_loaded_mu);
    for (const Loaded &l : g_loaded) {
        if (l.buffer == buffer && l.size == size) return l.id;
    }
    const auto it = g_loaded_by_content.find(content_key(buffer, size));
    return it != g_loaded_by_content.end() ? it->second : -1;
}

// Any HCA file loaded from a CPK so far (voice lines for audio/custom_sfx.h's custom voices), by content; -1 if unknown.
int valkyrie_cpk_id_of_hca(const void *buffer, std::size_t size) {
    if (buffer == nullptr || size < 16) return -1;
    if (size > 0x10000) return valkyrie_cpk_id_of_buffer(buffer, size);
    std::lock_guard<std::mutex> lock(g_loaded_mu);
    const auto it = g_small_by_content.find(content_key(buffer, size));
    return it != g_small_by_content.end() ? it->second : -1;
}

undefined4 fine_lib_Lib_CPKManager_loadFileIDsub(Lib_CPKManager *self, int archive_index, int file_id, void **out, bool /*async*/) {
    auto *base = reinterpret_cast<unsigned char *>(self);
    *reinterpret_cast<std::int64_t *>(base + 0x58) = 0;
    *reinterpret_cast<std::int64_t *>(base + 0x88) = 0;
    if (std::getenv("VALKYRIE_TRACE_CPK")) {
        std::fprintf(stderr, "[valkyrie] loadFileIDsub call archive=%d id=%d out=%p\n", archive_index, file_id, static_cast<void *>(out));
    }
    if (out == nullptr) {
        return 0;
    }
    *out = nullptr;

    auto *archive = *reinterpret_cast<valkyrie::cpk::Archive **>(base + static_cast<long>(archive_index) * 0x10);
    if (archive == nullptr) {
        std::fprintf(stderr, "[valkyrie] loadFileIDsub: archive slot %d is not bound\n", archive_index);
        return 0;
    }
    const valkyrie::cpk::Entry *entry = archive->find_by_id(static_cast<std::uint32_t>(file_id));
    if (entry == nullptr) {
        std::fprintf(stderr, "[valkyrie] loadFileIDsub: archive %d has no file id %d\n", archive_index, file_id);
        return 0;
    }
    const std::vector<unsigned char> bytes = archive->read(*entry);
    *reinterpret_cast<std::int64_t *>(base + 0x58) = static_cast<std::int64_t>(bytes.size());
    if (bytes.empty()) {
        return 0;
    }
    void *buffer = std::calloc(1, bytes.size() + 0x10);  // the original over-allocates by 0x10
    if (buffer == nullptr) {
        return 0;
    }
    std::memcpy(buffer, bytes.data(), bytes.size());
    *out = buffer;
    valkyrie_uvoice_note_load(buffer, bytes.size(), archive_index, file_id);  // generated voices (unvoiced_voice_port)
    if (std::memcmp(bytes.data(), "HCA", 3) == 0) {
        std::lock_guard<std::mutex> lock(g_loaded_mu);
        if (bytes.size() > 0x10000) {
            g_loaded[g_loaded_next++ % 8] = Loaded{buffer, bytes.size(), file_id};
            g_loaded_by_content[content_key(bytes.data(), bytes.size())] = file_id;
        } else {
            g_small_by_content[content_key(bytes.data(), bytes.size())] = file_id;
        }
    }
    if (std::getenv("VALKYRIE_TRACE_CPK")) {
        std::fprintf(stderr, "[valkyrie] loadFileIDsub archive=%d id=%d size=%zu comp=%u first=%02x%02x%02x%02x %02x%02x%02x%02x\n", archive_index, file_id, bytes.size(), entry->compressed_size, bytes[0], bytes.size() > 1 ? bytes[1] : 0, bytes.size() > 2 ? bytes[2] : 0, bytes.size() > 3 ? bytes[3] : 0, bytes.size() > 4 ? bytes[4] : 0, bytes.size() > 5 ? bytes[5] : 0, bytes.size() > 6 ? bytes[6] : 0, bytes.size() > 7 ? bytes[7] : 0);
    }
    return static_cast<undefined4>(bytes.size());
}

static lift_fn_register lift_reg_lib_cpk_manager_load_file_id_sub(
    0x3033c0UL, reinterpret_cast<void *>(static_cast<undefined4 (*)(Lib_CPKManager *, int, int, void **, bool)>(&fine_lib_Lib_CPKManager_loadFileIDsub)));
