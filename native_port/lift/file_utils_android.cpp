#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

#include <string>
#include <vector>

// Hand port of cocos2d::FileUtilsAndroid::init (Ghidra 0x6f4364) and the FileUtils::init it calls
// (Ghidra 0x82597c). The lifted bodies misread the libc++ string and ZipFile layouts, so the logic is
// rewritten with std::string. An APK path that contains "/obb/" opens an OBB ZipFile with an empty
// filter, which is stored in the global slot.

// Body in generated/0x85d0dc.c. Declared with the definition's own types so the call binds to it
// rather than the variadic stub in engine_stubs.h.
void cocos2d_ZipFile_ZipFile(ZipFile *self, void *path, void *filter);

namespace {

using GetApkPathFn = const char *(*)();

unsigned int file_utils_android_init(FileUtilsAndroid *self) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(self);
    *reinterpret_cast<std::string *>(bytes + 0x60) = "assets/";

    GetApkPathFn get_apk_path = reinterpret_cast<GetApkPathFn>(lift_resolve(0x5f6488UL));
    std::string apk_path(get_apk_path());
    if (apk_path.find("/obb/") != std::string::npos) {
        ZipFile *obb = static_cast<ZipFile *>(::operator new(0x10));
        std::string no_filter;
        cocos2d_ZipFile_ZipFile(obb, &apk_path, &no_filter);
        auto *obbfile_addr = *reinterpret_cast<void **>(&PTR_obbfile_00bc53a8);
        *reinterpret_cast<ZipFile **>(obbfile_addr) = obb;
    }

    // FileUtils::init: registers the default search root (+0x60) and an empty resolution directory.
    // Written against std::vector<std::string> because the lifted body's string pushes crash here.
    auto *resolution_dirs = reinterpret_cast<std::vector<std::string> *>(bytes + 0x30);
    auto *search_paths = reinterpret_cast<std::vector<std::string> *>(bytes + 0x48);
    search_paths->push_back(*reinterpret_cast<const std::string *>(bytes + 0x60));
    resolution_dirs->push_back(std::string());
    return 1u;
}

}  // namespace

static lift_fn_register lift_reg_file_utils_android_init(0x5f4364UL,
                                                         reinterpret_cast<void *>(&file_utils_android_init));
