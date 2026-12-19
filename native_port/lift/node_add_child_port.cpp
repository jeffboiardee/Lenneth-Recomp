#include <cstddef>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Node::addChildHelper, Ghidra 0x800838 (vaddr 0x700838). Children are kept in a vector at +0x160..+0x170.
// Each child receives a global arrival order at +0x150. The vtable dispatch matches the Ghidra decompile.
namespace {

unsigned char *node_bytes(void *obj) {
    return reinterpret_cast<unsigned char *>(obj);
}

void *vtable_slot(void *obj, std::uint64_t offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(obj) + offset);
}

void push_child(void *self, void *child) {
    unsigned char *node = node_bytes(self);
    void **begin = *reinterpret_cast<void ***>(node + 0x160);
    void **end = *reinterpret_cast<void ***>(node + 0x168);
    void **cap = *reinterpret_cast<void ***>(node + 0x170);
    if (end == cap) {
        const std::size_t size = static_cast<std::size_t>(end - begin);
        const std::size_t newCap = size == 0 ? 4 : size * 2;
        void **buffer = static_cast<void **>(::operator new(newCap * sizeof(void *)));
        if (size != 0) {
            std::memcpy(buffer, begin, size * sizeof(void *));
        }
        if (begin != nullptr) {
            ::operator delete(begin);
        }
        begin = buffer;
        end = buffer + size;
        cap = buffer + newCap;
        *reinterpret_cast<void ***>(node + 0x160) = begin;
        *reinterpret_cast<void ***>(node + 0x170) = cap;
    }
    *end = child;
    *reinterpret_cast<void ***>(node + 0x168) = end + 1;
}

void node_add_child_helper(void *self, void *child, int zOrder, int tag, const void *name, bool useTag) {
    unsigned char *node = node_bytes(self);
    node[0x149] = 1;
    node[0x1e3] = 1;
    push_child(self, child);
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(child));

    lift_icall(vtable_slot(child, 0x28), child, zOrder);
    if (useTag) {
        lift_icall(vtable_slot(child, 0x2b0), child, tag);
    } else {
        lift_icall(vtable_slot(child, 0x2c0), child, name);
    }
    lift_icall(vtable_slot(child, 0x248), child, self);

    unsigned char *childBytes = node_bytes(child);
    const std::uint32_t childZ = *reinterpret_cast<std::uint32_t *>(childBytes + 0x154);
    int *counter = *reinterpret_cast<int **>(&LIFT_DATA_AT(0xac0b18));
    const int order = *counter;
    *counter = order + 1;
    *reinterpret_cast<std::uint64_t *>(childBytes + 0x150) =
        (static_cast<std::uint64_t>(childZ) << 32) | static_cast<std::uint32_t>(order + 1);

    if (node[0x1e0] != 0) {
        lift_icall(vtable_slot(child, 0x310), child);
        if (node[0x1e4] != 0) {
            lift_icall(vtable_slot(child, 0x318), child);
        }
    }
    if (node[0x1f8] != 0) {
        lift_icall(vtable_slot(self, 0x500), self);
    }
    if (node[0x1f9] != 0) {
        lift_icall(vtable_slot(self, 0x4f0), self);
    }
}

// Node::addChild(Node*, int, std::string const&), Ghidra 0x800a50 (vaddr 0x700a50). This thunk is the
// vtable +0x210 entry that cocos2d_Node_addChild dispatches to. It forwards with tag -1 and useTag false.
void cocos2d_Node_addChildWithName(void *self, void *child, int zOrder, const void *name) {
    node_add_child_helper(self, child, zOrder, -1, name, false);
}

// Node::addChild(Node*, int), Ghidra 0x800b00 (vaddr 0x700b00). Disassembly: x3 = child + 0x190 (the child's name),
// then a tail jump to self's vtable +0x210 with (self, child, zOrder, name).
void cocos2d_Node_addChildVirtualThunk(void *self, void *child, int zOrder) {
    unsigned long selfVtable = *reinterpret_cast<unsigned long *>(self);
    const void *name = static_cast<const unsigned char *>(child) + 0x190;
    lift_icall(reinterpret_cast<void *>(selfVtable + 0x210), self, child, zOrder, name);
}

static lift_fn_register lift_reg_node_add_child_helper(0x700838UL, reinterpret_cast<void *>(&node_add_child_helper));
static lift_fn_register lift_reg_node_add_child_with_name(0x700a50UL, reinterpret_cast<void *>(&cocos2d_Node_addChildWithName));
static lift_fn_register lift_reg_node_add_child_virtual_thunk(0x700b00UL, reinterpret_cast<void *>(&cocos2d_Node_addChildVirtualThunk));


}  // namespace
