#include <cstdint>

#include "native_port/lift/cpk_archive.h"
#include "native_port/lift/fn_table.h"

// Hand port of fine_lib::Lib_CPKManager::getFileSize(int archive, int id) (vaddr 0x303700). The original asks the
// criFs binder in slot self + archive*0x10 for the size of file `id` (criFsBinder_GetFileSizeById) and returns the
// low 32 bits. On the host that slot holds a valkyrie::cpk::Archive* (lib_cpk_manager_bind_port.cpp), so the size
// comes from its table of contents: the size after decompression, which is what the binder reports and what
// loadFileIDsub delivers. A missing archive or file gives 0, as the binder's zero-initialised result would.

namespace {

int lib_cpk_manager_get_file_size(void *self, int archive_index, int file_id) {
    auto *base = static_cast<unsigned char *>(self);
    auto *archive = *reinterpret_cast<valkyrie::cpk::Archive **>(base + static_cast<long>(archive_index) * 0x10);
    if (archive == nullptr) return 0;
    const valkyrie::cpk::Entry *entry = archive->find_by_id(static_cast<std::uint32_t>(file_id));
    return entry == nullptr ? 0 : static_cast<int>(entry->decompressed_size);
}

lift_fn_register lift_reg_lib_cpk_manager_get_file_size(0x303700UL, reinterpret_cast<void *>(&lib_cpk_manager_get_file_size));

}  // namespace
