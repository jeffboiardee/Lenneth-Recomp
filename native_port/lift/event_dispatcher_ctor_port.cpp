#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ndk_map.h"

// Hand port of cocos2d::EventDispatcher::EventDispatcher() (Ghidra 0x840338, vaddr 0x740338). The generated body
// inlines std::set<std::string> insertion (__find_equal / __tree_balance_after_insert), which the generator's
// __tree rewrite does not cover and which does not compile on the host. The set at +0x130 shares the map node layout
// from ndk_map.h with the mapped-value slot unused, so the three built-in event names go in through that helper.
namespace {

constexpr unsigned int kOne = 0x3f800000;  // 1.0f, the max_load_factor of each unordered_map member

void event_dispatcher_ctor(EventDispatcher *self) {
    unsigned char *obj = reinterpret_cast<unsigned char *>(self);
    auto w64 = [obj](std::size_t off, unsigned long v) { *reinterpret_cast<unsigned long *>(obj + off) = v; };
    auto w32 = [obj](std::size_t off, unsigned int v) { *reinterpret_cast<unsigned int *>(obj + off) = v; };

    cocos2d_Ref_Ref(reinterpret_cast<Ref *>(self));
    *reinterpret_cast<unsigned char **>(obj) = *reinterpret_cast<unsigned char **>(&PTR_vtable_00bc1738) + 0x10;

    // Five empty unordered_maps (buckets, size, ..., max_load_factor of 1.0f) at +0x10 .. +0xb0, 0x28 bytes apiece.
    for (std::size_t base : {0x10UL, 0x38UL, 0x60UL, 0x88UL, 0xb0UL}) {
        w64(base + 0x00, 0);
        w64(base + 0x08, 0);
        w64(base + 0x10, 0);
        w64(base + 0x18, 0);
        w32(base + 0x20, kOne);
    }

    // Two vectors with room for 50 pointers each (toAdd at +0xd8, toRemove at +0xf0: begin, end, end-of-storage).
    void *toAdd = lift_new(400);
    w64(0xd8, reinterpret_cast<unsigned long>(toAdd));
    w64(0xe0, reinterpret_cast<unsigned long>(toAdd));
    w64(0xe8, reinterpret_cast<unsigned long>(toAdd) + 400);
    void *toRemove = lift_new(400);
    w64(0xf0, reinterpret_cast<unsigned long>(toRemove));
    w64(0xf8, reinterpret_cast<unsigned long>(toRemove));
    w64(0x100, reinterpret_cast<unsigned long>(toRemove) + 400);

    w64(0x108, reinterpret_cast<unsigned long>(obj + 0x110));
    w64(0x110, 0);
    w64(0x118, 0);
    w32(0x120, 0);
    obj[0x124] = 0;
    w32(0x128, 0);

    // Empty std::set<std::string> at +0x130: begin node is the end node (+0x138), root and size are zero.
    auto *set = reinterpret_cast<lift_tree *>(obj + 0x130);
    set->begin_node = lift_tree_end(set);
    set->root = nullptr;
    set->size = 0;

    for (const char *name : {"event_come_to_foreground", "event_come_to_background", "event_renderer_recreated"}) {
        struct {
            lift_string key;
            void *unused;
        } entry;
        lift_string_lift_string(&entry.key, name);
        entry.unused = nullptr;
        lift_tree_emplace_unique_key_args(set, &entry.key, &entry);
        lift_tree_free_key(&entry.key);
    }
}

}  // namespace

void cocos2d_EventDispatcher_EventDispatcher(EventDispatcher *self) { event_dispatcher_ctor(self); }

static lift_fn_register lift_reg_event_dispatcher_ctor(0x740338UL, reinterpret_cast<void *>(&event_dispatcher_ctor));
