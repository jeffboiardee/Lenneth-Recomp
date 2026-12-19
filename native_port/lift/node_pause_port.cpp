#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/libcxx_hash.h"

// Hand ports of Node::pause() (Ghidra 0x801a6c, vaddr 0x701a6c) and the three pauseTarget routines it calls:
// Scheduler::pauseTarget (vaddr 0x752544), ActionManager::pauseTarget (vaddr 0x7b8050), and
// EventDispatcher::pauseEventListenersForTarget (vaddr 0x741428). No generated bodies exist for these addresses.

namespace {

unsigned char *bytes(void *p) { return static_cast<unsigned char *>(p); }

// Flags the target's update entry (paused byte at +0x21) in the hash at +0x30, then the target's entry in the second
// hash at (+0x28)->+0x50, which sets the byte at +0x4c of the object at the entry's +0x08.
void pause_scheduler_target(Scheduler *self, void *target) {
    void *updateHash = *reinterpret_cast<void **>(bytes(self) + 0x30);
    if (updateHash != nullptr) {
        unsigned char *entry = find_ptr_entry(*reinterpret_cast<void **>(bytes(updateHash) + 0x28), target, 0x50, 0x58, 0x48);
        if (entry != nullptr) {
            entry[0x21] = 1;
        }
    }
    void *timerObject = *reinterpret_cast<void **>(bytes(self) + 0x28);
    if (timerObject != nullptr) {
        unsigned char *entry =
            find_ptr_entry(*reinterpret_cast<void **>(bytes(timerObject) + 0x50), target, 0x78, 0x80, 0x70);
        if (entry != nullptr) {
            bytes(*reinterpret_cast<void **>(entry + 0x08))[0x4c] = 1;
        }
    }
}

void pause_action_manager_target(ActionManager *self, void *target) {
    void *hash = *reinterpret_cast<void **>(bytes(self) + 0x10);
    if (hash == nullptr) {
        return;
    }
    unsigned char *entry = find_ptr_entry(*reinterpret_cast<void **>(bytes(hash) + 0x28), target, 0x50, 0x58, 0x48);
    if (entry != nullptr) {
        entry[0x21] = 1;
    }
}

// libc++ hash of a Node pointer for the listener map at +0x60: two multiply-xorshift rounds with 0x9DDFEA08EB382D69,
// the negation of the decompile's -0x622015f714c7d297.
std::uint64_t listener_map_hash(const void *target) {
    constexpr std::uint64_t kMul = 0x9DDFEA08EB382D69ull;
    std::uint64_t p = reinterpret_cast<std::uintptr_t>(target);
    std::uint64_t h = ((static_cast<std::uint64_t>(static_cast<std::uint32_t>(p) << 3) + 8) ^ (p >> 32)) * kMul;
    h = (h ^ (p >> 32) ^ (h >> 0x2f)) * kMul;
    return (h ^ (h >> 0x2f)) * kMul;
}

// libc++ __constrain_hash: mask for power-of-two bucket counts, modulo otherwise.
std::uint64_t constrain_hash(std::uint64_t h, std::uint64_t bucketCount) {
    if (__builtin_popcountll(bucketCount) < 2) {
        return h & (bucketCount - 1);
    }
    return h % bucketCount;
}

void *vtable_slot(const void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*reinterpret_cast<const std::uintptr_t *>(obj) + off);
}

void pause_event_listeners_for_target(EventDispatcher *self, Node *target, bool recurse) {
    unsigned char *d = bytes(self);
    std::uint64_t bucketCount = *reinterpret_cast<std::uint64_t *>(d + 0x68);
    if (bucketCount != 0) {
        std::uint64_t hash = listener_map_hash(target);
        std::uint64_t index = constrain_hash(hash, bucketCount);
        void **buckets = *reinterpret_cast<void ***>(d + 0x60);
        std::uintptr_t *node = reinterpret_cast<std::uintptr_t *>(buckets[index]);
        if (node != nullptr && (node = reinterpret_cast<std::uintptr_t *>(*node)) != nullptr) {
            do {
                std::uint64_t nodeHash = node[1];
                if (nodeHash == hash) {
                    if (reinterpret_cast<Node *>(node[2]) == target) {
                        std::uintptr_t *listeners = reinterpret_cast<std::uintptr_t *>(node[3]);
                        std::uintptr_t *end = reinterpret_cast<std::uintptr_t *>(listeners[1]);
                        for (std::uintptr_t *it = reinterpret_cast<std::uintptr_t *>(listeners[0]); it != end; ++it) {
                            bytes(reinterpret_cast<void *>(*it))[0x70] = 1;
                        }
                        break;
                    }
                } else if (constrain_hash(nodeHash, bucketCount) != index) {
                    break;
                }
                node = reinterpret_cast<std::uintptr_t *>(*node);
            } while (node != nullptr);
        }
    }

    void **listenerEnd = *reinterpret_cast<void ***>(d + 0xe0);
    for (void **it = *reinterpret_cast<void ***>(d + 0xd8); it != listenerEnd; ++it) {
        unsigned char *listener = bytes(*it);
        if (*reinterpret_cast<Node **>(listener + 0x68) == target) {
            listener[0x70] = 1;
        }
    }

    if (recurse) {
        std::uintptr_t *children =
            reinterpret_cast<std::uintptr_t *>(lift_icall(vtable_slot(target, 0x230), target));
        std::uintptr_t *end = reinterpret_cast<std::uintptr_t *>(children[1]);
        for (std::uintptr_t *it = reinterpret_cast<std::uintptr_t *>(children[0]); it != end; ++it) {
            pause_event_listeners_for_target(self, reinterpret_cast<Node *>(*it), true);
        }
    }
}

void cocos2d_Node_pause(Node *self) {
    unsigned char *node = bytes(self);
    pause_scheduler_target(*reinterpret_cast<Scheduler **>(node + 0x1c8), self);
    pause_action_manager_target(*reinterpret_cast<ActionManager **>(node + 0x1d0), self);
    pause_event_listeners_for_target(*reinterpret_cast<EventDispatcher **>(node + 0x1d8), self, false);
}

static lift_fn_register lift_reg_node_pause(0x701a6cUL, reinterpret_cast<void *>(&cocos2d_Node_pause));
static lift_fn_register lift_reg_scheduler_pause_target(
    0x752544UL, reinterpret_cast<void *>(static_cast<void (*)(Scheduler *, void *)>(&pause_scheduler_target)));
static lift_fn_register lift_reg_action_manager_pause_target(
    0x7b8050UL, reinterpret_cast<void *>(static_cast<void (*)(ActionManager *, void *)>(&pause_action_manager_target)));
static lift_fn_register lift_reg_event_dispatcher_pause_listeners(
    0x741428UL,
    reinterpret_cast<void *>(static_cast<void (*)(EventDispatcher *, Node *, bool)>(&pause_event_listeners_for_target)));

}  // namespace
