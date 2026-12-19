#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

namespace {

// Lib_FileManager::update() (ELF 0x2f5a48). The manager pointer is stored in the data slot at 0xac0fd0.
void lib_file_manager_update() {
    unsigned char *manager = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac0fd0UL));
    if (manager[0x40] != 0) {
        manager[0x40] = 0;
    }
}

lift_fn_register lift_reg_lib_file_manager_update(0x2f5a48UL, reinterpret_cast<void *>(&lib_file_manager_update));

}  // namespace
