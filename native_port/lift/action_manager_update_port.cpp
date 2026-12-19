// Hand port of cocos2d::ActionManager::update(float), vaddr 0x7b9688. No generated body exists for it,
// so this follows the disassembly of libMyGame.so.
//   ActionManager: +0x10 head hash entry, +0x18 current entry, +0x20 salvaged flag.
//   Hash entry:    +0x00 timers (count at +0x00, array at +0x10), +0x08 target Ref,
//                  +0x10 index (int), +0x18 current action, +0x20 release flag,
//                  +0x21 paused flag, +0x38 next entry.
//   Action vtable: +0x28 isDone, +0x38 stop, +0x40 step(dt).

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

constexpr unsigned long kDeleteHashElementVaddr = 0x7b7de0UL;
constexpr unsigned long kRemoveActionVaddr = 0x7b8ba0UL;
constexpr unsigned long kRefReleaseVaddr = 0x74f474UL;

unsigned char *bytes(void *p) { return static_cast<unsigned char *>(p); }

void *field_ptr(void *obj, unsigned long off) { return *reinterpret_cast<void **>(bytes(obj) + off); }

void set_field_ptr(void *obj, unsigned long off, void *value) {
    *reinterpret_cast<void **>(bytes(obj) + off) = value;
}

int field_int(void *obj, unsigned long off) { return *reinterpret_cast<int *>(bytes(obj) + off); }

void set_field_int(void *obj, unsigned long off, int value) { *reinterpret_cast<int *>(bytes(obj) + off) = value; }

unsigned char field_byte(void *obj, unsigned long off) { return bytes(obj)[off]; }

void set_field_byte(void *obj, unsigned long off, unsigned char value) { bytes(obj)[off] = value; }

// Vtable slot holding the action's virtual method at `off`.
void *vtable_slot(void *obj, unsigned long off) { return bytes(*static_cast<void **>(obj)) + off; }

// Ref::getReferenceCount (0x74f4c8) is not registered, so read the int refcount at Ref+0x8 directly.
bool reference_count_is_one(void *entry) {
    void *target = field_ptr(entry, 0x8);
    return *static_cast<int *>(static_cast<void *>(bytes(target) + 0x8)) == 1;
}

void delete_entry(void *manager, void *entry) { lift_fcall(kDeleteHashElementVaddr, manager, entry); }

void advance_index(void *entry) { set_field_int(entry, 0x10, field_int(entry, 0x10) + 1); }

void actionManagerUpdate(void *self, float dt) {
    void *cur = field_ptr(self, 0x10);
    if (!cur) {
        set_field_ptr(self, 0x18, nullptr);
        return;
    }
    while (cur) {
        set_field_ptr(self, 0x18, cur);
        set_field_byte(self, 0x20, 0);

        if (field_byte(cur, 0x21)) {
            void *next = field_ptr(cur, 0x38);
            if (reference_count_is_one(cur)) delete_entry(self, cur);
            cur = next;
            continue;
        }

        set_field_int(cur, 0x10, 0);
        long count = 0;
        for (;;) {
            void *e = field_ptr(self, 0x18);
            void *timers = field_ptr(e, 0x0);
            int idx = field_int(e, 0x10);
            count = *static_cast<long *>(timers);
            if (count <= idx) break;

            void *action = static_cast<void **>(static_cast<void *>(bytes(timers) + 0x10))[idx];
            set_field_ptr(e, 0x18, action);
            if (!action) {
                advance_index(e);
                continue;
            }

            set_field_byte(e, 0x20, 0);
            lift_icall(vtable_slot(action, 0x40), action, dt);

            e = field_ptr(self, 0x18);
            if (field_byte(e, 0x20)) {
                lift_fcall(kRefReleaseVaddr, field_ptr(e, 0x18));
                set_field_ptr(e, 0x18, nullptr);
                advance_index(e);
                continue;
            }

            if (!(lift_icall(vtable_slot(action, 0x28), action) & 1)) {
                set_field_ptr(e, 0x18, nullptr);
                advance_index(e);
                continue;
            }

            lift_icall(vtable_slot(action, 0x38), action);
            e = field_ptr(self, 0x18);
            void *done = field_ptr(e, 0x18);
            set_field_ptr(e, 0x18, nullptr);
            lift_fcall(kRemoveActionVaddr, self, done);
            advance_index(field_ptr(self, 0x18));
        }

        void *next = field_ptr(cur, 0x38);
        bool salvaged = field_byte(self, 0x20) != 0;
        bool should_delete = !salvaged ? reference_count_is_one(cur)
                                       : (count == 0 ? true : reference_count_is_one(cur));
        if (should_delete) delete_entry(self, cur);
        cur = next;
    }
    set_field_ptr(self, 0x18, nullptr);
}

}  // namespace

static lift_fn_register lift_reg_action_manager_update(0x7b9688UL, reinterpret_cast<void *>(&actionManagerUpdate));
