#include <sys/types.h>
#include "native_port/src/game_data.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

// Host implementations of the NDK asset calls that FileUtilsAndroid::getContents (ELF 0x5f4fcc) imports. Assets are
// read from the user's extracted APK bundle at VALKYRIE_ASSET_ROOT. The manager pointer is ignored, and every path is
// resolved under that root.

struct AAssetManager;
struct AAsset;

namespace {

struct HostAsset {
    std::vector<unsigned char> data;
    std::size_t pos = 0;
};

bool load_asset(const char *filename, std::vector<unsigned char> *out) {
    if (filename == nullptr || std::strstr(filename, "..") != nullptr || filename[0] == '/') {
        return false;
    }
    std::string path = valkyrie_asset_root() + "/" + filename;
    std::FILE *f = std::fopen(path.c_str(), "rb");
    if (f == nullptr) {
        return false;
    }
    std::vector<unsigned char> buf;
    unsigned char chunk[65536];
    std::size_t n = 0;
    while ((n = std::fread(chunk, 1, sizeof(chunk), f)) > 0) {
        buf.insert(buf.end(), chunk, chunk + n);
    }
    std::fclose(f);
    *out = std::move(buf);
    return true;
}

}  // namespace

extern "C" AAsset *AAssetManager_open(AAssetManager *, const char *filename, int) {
    HostAsset *asset = new HostAsset();
    if (!load_asset(filename, &asset->data)) {
        delete asset;
        return nullptr;
    }
    return reinterpret_cast<AAsset *>(asset);
}

extern "C" off_t AAsset_getLength(AAsset *asset) {
    return static_cast<off_t>(reinterpret_cast<HostAsset *>(asset)->data.size());
}

extern "C" std::int64_t AAsset_getLength64(AAsset *asset) {
    return static_cast<std::int64_t>(reinterpret_cast<HostAsset *>(asset)->data.size());
}

extern "C" int AAsset_read(AAsset *asset, void *buf, std::size_t count) {
    HostAsset *a = reinterpret_cast<HostAsset *>(asset);
    std::size_t remaining = a->data.size() - a->pos;
    std::size_t n = count < remaining ? count : remaining;
    if (n > 0) {
        std::memcpy(buf, a->data.data() + a->pos, n);
        a->pos += n;
    }
    return static_cast<int>(n);
}

extern "C" off_t AAsset_seek(AAsset *asset, off_t offset, int whence) {
    HostAsset *a = reinterpret_cast<HostAsset *>(asset);
    off_t base = 0;
    if (whence == 1) {
        base = static_cast<off_t>(a->pos);
    } else if (whence == 2) {
        base = static_cast<off_t>(a->data.size());
    }
    off_t target = base + offset;
    if (target < 0 || static_cast<std::size_t>(target) > a->data.size()) {
        return -1;
    }
    a->pos = static_cast<std::size_t>(target);
    return target;
}

extern "C" void AAsset_close(AAsset *asset) {
    delete reinterpret_cast<HostAsset *>(asset);
}
