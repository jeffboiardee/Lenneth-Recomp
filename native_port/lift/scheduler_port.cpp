// Hand port of cocos2d::Scheduler's update-list functions, which the generator skipped:
//   schedulePerFrame  0x8517c0 (vaddr 0x7517c0), called through the fixed-arity Scheduler::schedulePerFrame in engine_stubs.h
//   appendIn          0x85122c (vaddr 0x75122c)
//   priorityIn        0x850c28 (vaddr 0x750c28)
//   removeUpdateFromHash 0x851d50 (vaddr 0x751d50)
// Scheduler layout: +0x10/+0x18/+0x20 are Entry* list-head slots (negative, zero, positive priority),
// +0x28 is the hash-head node, +0x41 is a skip flag. Entries and hash nodes are in the same
// layout as the lifted code expects. The std::function copies follow the libc++ (NDK) layout.

#include <new>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/uthash_min.h"

namespace {

// libc++ std::function<void(float)>: a 0x20-byte small buffer at +0, __f_ at +0x20.
struct StdFunction {
    unsigned char buf[0x20];
    void *f;
};
static_assert(sizeof(StdFunction) == 0x28 && offsetof(StdFunction, f) == 0x20, "std::function layout");

struct Entry {
    Entry *prev;
    Entry *next;
    StdFunction fn;
    unsigned char pad_0x38[8];
    void *target;
    int priority;
    unsigned char paused;
    unsigned char marked;
};
static_assert(sizeof(Entry) == 0x50, "scheduler entry size");
static_assert(offsetof(Entry, fn) == 0x10 && offsetof(Entry, target) == 0x40, "scheduler entry offsets");
static_assert(offsetof(Entry, priority) == 0x48 && offsetof(Entry, paused) == 0x4c, "scheduler entry offsets");
static_assert(offsetof(Entry, marked) == 0x4d, "scheduler entry offsets");

struct HashNode {
    Entry **list;
    Entry *entry;
    std::uint64_t target;
    unsigned char pad_0x18[0x38];
    uthash_min::Handle hh;
};
static_assert(offsetof(HashNode, hh) == 0x50, "scheduler hash node layout");

inline Entry **list_slot(void *self, long off) { return reinterpret_cast<Entry **>(static_cast<char *>(self) + off); }
inline HashNode **hash_slot(void *self) { return reinterpret_cast<HashNode **>(static_cast<char *>(self) + 0x28); }

// Copies a std::function the way libc++'s copy constructor does, through the functor's vtable.
// Vtable slots: +0x10 clone (heap), +0x18 clone into a buffer.
void copy_function(const StdFunction &src, StdFunction &dst) {
    if (!src.f) {
        dst.f = nullptr;
        return;
    }
    char *vt = *reinterpret_cast<char **>(src.f);
    if (src.f == static_cast<const void *>(src.buf)) {
        lift_icall(vt + 0x18, src.f, static_cast<void *>(dst.buf));
        dst.f = dst.buf;
    } else {
        dst.f = reinterpret_cast<void *>(lift_icall(vt + 0x10, src.f));
    }
}

// Destroys the functor. +0x20 destroys in place (small buffer), +0x28 destroys and frees.
void destroy_function(Entry *e) {
    if (!e->fn.f) return;
    char *vt = *reinterpret_cast<char **>(e->fn.f);
    if (e->fn.f == static_cast<void *>(e->fn.buf)) lift_icall(vt + 0x20, e->fn.f);
    else lift_icall(vt + 0x28, e->fn.f);
}

Entry *new_entry(const StdFunction *fn, void *target, int priority, bool paused) {
    Entry *e = static_cast<Entry *>(::operator new(sizeof(Entry), std::nothrow));
    if (!e) return nullptr;
    std::memset(static_cast<void *>(e), 0, sizeof(Entry));
    copy_function(*fn, e->fn);
    e->target = target;
    e->priority = priority;
    e->paused = paused;
    return e;
}

// Appends to the circular list. The head's prev is the tail, and the tail's next is null.
void link_tail(Entry **list, Entry *e) {
    Entry *head = *list;
    e->next = nullptr;
    if (!head) {
        *list = e;
        e->prev = e;
        return;
    }
    e->prev = head->prev;
    head->prev->next = e;
    head->prev = e;
}

void hash_add(void *self, Entry **list, Entry *e) {
    HashNode *n = static_cast<HashNode *>(std::calloc(1, sizeof(HashNode)));
    n->list = list;
    n->entry = e;
    uthash_min::add(hash_slot(self), n, reinterpret_cast<std::uint64_t>(e->target));
}

void append_in(void *self, Entry **list, StdFunction *fn, void *target, bool paused) {
    Entry *e = new_entry(fn, target, 0, paused);
    link_tail(list, e);
    hash_add(self, list, e);
}

void priority_in(void *self, Entry **list, StdFunction *fn, void *target, int priority, bool paused) {
    Entry *e = new_entry(fn, target, priority, paused);
    Entry *head = *list;
    if (!head) {
        link_tail(list, e);
    } else {
        Entry *p = head;
        while (p && !(priority < p->priority)) p = p->next;
        if (!p) {
            link_tail(list, e);
        } else if (p == head) {
            e->next = head;
            e->prev = head->prev;
            head->prev = e;
            *list = e;
        } else {
            e->next = p;
            e->prev = p->prev;
            p->prev->next = e;
            p->prev = e;
        }
    }
    hash_add(self, list, e);
}

void schedule_per_frame(void *self, StdFunction *fn, void *target, int priority, bool paused) {
    if (HashNode *node = uthash_min::find(*hash_slot(self), reinterpret_cast<std::uint64_t>(target))) {
        Entry *matched = node->entry;
        if ((*node->list)->priority == priority || *(static_cast<unsigned char *>(self) + 0x41) != 0) {
            matched->marked = 0;
            matched->paused = paused;
            return;
        }
        lift_fcall(0x7519b4UL, self, target);
    }
    if (priority == 0) {
        append_in(self, list_slot(self, 0x18), fn, target, paused);
    } else if (priority < 0) {
        priority_in(self, list_slot(self, 0x10), fn, target, priority, paused);
    } else {
        priority_in(self, list_slot(self, 0x20), fn, target, priority, paused);
    }
}

void remove_update_from_hash(void *self, Entry *e) {
    HashNode *node = uthash_min::find(*hash_slot(self), reinterpret_cast<std::uint64_t>(e->target));
    if (!node) return;
    Entry **list = node->list;
    Entry *head = *list;
    if (e == head) {
        if (!head->next) {
            *list = nullptr;
        } else {
            head->next->prev = e->prev;
            *list = head->next;
        }
    } else {
        Entry *p = e->prev;
        p->next = e->next;
        if (e->next) e->next->prev = p;
        else head->prev = p;
    }
    uthash_min::del(hash_slot(self), node);
    destroy_function(e);
    ::operator delete(e);
    std::free(node);
}

}  // namespace

static lift_fn_register lift_reg_scheduler_append_in(0x75122cUL, reinterpret_cast<void *>(&append_in));
static lift_fn_register lift_reg_scheduler_priority_in(0x750c28UL, reinterpret_cast<void *>(&priority_in));
static lift_fn_register lift_reg_scheduler_schedule_per_frame(0x7517c0UL, reinterpret_cast<void *>(&schedule_per_frame));
static lift_fn_register lift_reg_scheduler_remove_update_from_hash(0x751d50UL, reinterpret_cast<void *>(&remove_update_from_hash));
