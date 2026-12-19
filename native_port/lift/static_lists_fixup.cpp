#include "native_port/lift/data_image.h"

// Static std::list objects in .bss are constructed by the original's static initializers, which do not run on the
// host. An empty libc++ list is a sentinel whose prev and next point at itself, followed by a zero size.
namespace {

struct StaticList {
    unsigned long slot_vaddr;  // data-image slot holding the list object's address
};

constexpr StaticList kStaticLists[] = {
    {0xac0618},  // cocos2d::VolatileTextureMgr::_textures
};

}  // namespace

void lift_fixup_static_lists() {
    for (const StaticList &l : kStaticLists) {
        unsigned long *list = *reinterpret_cast<unsigned long **>(&LIFT_DATA_AT(l.slot_vaddr));
        list[0] = reinterpret_cast<unsigned long>(list);
        list[1] = reinterpret_cast<unsigned long>(list);
        list[2] = 0;
    }
}
