// Hand port of cocos2d::Configuration::getValue (Ghidra 0x839078, vaddr 0x739078). The lifted body
// is skipped because it names libc++ unordered_map<std::string, cocos2d::Value> members. Virtual
// calls reach this code through the GOT slot used by config_get_value, so it is registered at the
// vaddr and reads the same table that configuration_gpu_info.cpp fills at Configuration+0x40.

#include <string>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ndk_umap.h"

namespace {

Value *configuration_get_value(Configuration *self, const std::string *key, Value *def) {
    auto *table = reinterpret_cast<ndk_umap::Table *>(self->lift_bytes + 0x40);
    auto *node = ndk_umap::find<std::string, Value>(table, *key, ndk_umap::hash_of(*key));
    return node ? &node->value : def;
}

}  // namespace

static lift_fn_register lift_reg_configuration_get_value(0x739078UL,
                                                         reinterpret_cast<void *>(&configuration_get_value));
