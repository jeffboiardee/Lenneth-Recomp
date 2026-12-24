#include <cstdio>
#include "native_port/src/game_data.h"
#include <string>
#include <vector>

#include "native_port/lift/cpk_archive.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Lib_CPKManager::bindCPKFiles(int, std::string const&) (vaddr 0x302fb0). The original
// opens a CRI File System (criFs) binder and drives its async bind-to-completion loop
// (criFsBinder_Create/GetWorkSizeForBindCpk/AnalyzeWorkSizeForBindCpk/BindCpk/GetStatus, pumped by
// criFs_ExecuteMain). None of criFs's binder internals are reimplemented; instead this parses the
// archive directly with the host CPK/UTF/CRILAYLA reader (lift/cpk_archive.h) and keeps the result
// open and indexed in memory, so the "already bound" check and the later per-file read path (once
// discovered) can use it. Each archive slot is 0x10 bytes starting at self + index*0x10; slot+0
// held the criFs binder handle in the original and now holds a valkyrie::cpk::Archive* (non-null
// means "bound").

std::string lift_string_to_std(const void *blob);

namespace {

// Archives are kept alive for the process lifetime (one bind per slot, never unbound in this
// bring-up), so a flat registry indexed by slot pointer is sufficient.
std::vector<valkyrie::cpk::Archive *> &bound_archives() {
    static std::vector<valkyrie::cpk::Archive *> archives;
    return archives;
}

void lib_cpk_manager_bind_cpk_files(Lib_CPKManager *self, int index, const void *name_blob) {
    unsigned char *slot = reinterpret_cast<unsigned char *>(self) + static_cast<long>(index) * 0x10;
    void **handle = reinterpret_cast<void **>(slot);
    if (*handle != nullptr) {
        return;  // already bound
    }

    const std::string name = lift_string_to_std(name_blob);
    const std::string path = valkyrie_asset_root() + "/" + name;

    auto *archive = new valkyrie::cpk::Archive();
    if (!archive->open(path)) {
        std::fprintf(stderr, "[valkyrie] Lib_CPKManager::bindCPKFiles: failed to open/parse %s\n", path.c_str());
        delete archive;
        return;
    }
    std::fprintf(stderr, "[valkyrie] bound %s (%zu files)\n", path.c_str(), archive->file_count());

    bound_archives().push_back(archive);
    *handle = archive;
}

}  // namespace

static lift_fn_register lift_reg_lib_cpk_manager_bind_cpk_files(
    0x302fb0UL, reinterpret_cast<void *>(&lib_cpk_manager_bind_cpk_files));
