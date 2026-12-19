#include "native_port/lift/ndk_umap.h"

// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

// Hand port of the sort-by-count helpers at 0x848134 (sort three) and 0x8483f0 (sort four).
// Each slot holds an object pointer. Its count is the value stored under the object's field at
// +0x68 in the owner's Node* -> int table at +0x88. Missing keys are inserted with 0, as operator[] does.
// The decompile dropped the arguments of the sort-three call inside 0x8483f0. The owner map is
// shared, so that call must use the same owner slot (p5).

namespace {

int count_of(long owner, long obj) {
    auto *table = reinterpret_cast<ndk_umap::Table *>(owner + 0x88);
    void *key = *reinterpret_cast<void **>(obj + 0x68);
    return ndk_umap::emplace_unique<void *, int>(table, key, 0)->value;
}

void swap_slots(long *a, long *b) {
    long t = *a;
    *a = *b;
    *b = t;
}

}  // namespace

int FUN_008483f0(long *p1, long *p2, long *p3, long *p4, long *p5);

int FUN_00848134(long *p1, long *p2, long *p3, long *p4) {
    const long owner = *p4;
    const int ca = count_of(owner, *p1);
    const int cb = count_of(owner, *p2);
    const int cc = count_of(owner, *p3);
    if (ca < cb) {
        if (cb < cc) {
            swap_slots(p1, p3);
            return 1;
        }
        swap_slots(p1, p2);
        if (cc <= ca) {
            return 1;
        }
        swap_slots(p2, p3);
        return 2;
    }
    if (cc <= cb) {
        return 0;
    }
    swap_slots(p2, p3);
    if (cc <= ca) {
        return 1;
    }
    swap_slots(p1, p2);
    return 2;
}

int FUN_00848628(long *p1, long *p2, long *p3, long *p4, long *p5, long *p6) LIFT_C_LABEL("FUN_00848628");
int FUN_00848628(long *p1, long *p2, long *p3, long *p4, long *p5, long *p6) {
    // Sort the first four slots, then bubble p5 down into place. The decompile dropped the
    // argument list of the sort-four call; it uses the same owner slot (p6) as the bubble.
    int code = FUN_008483f0(p1, p2, p3, p4, p6);
    const long owner = *p6;
    if (count_of(owner, *p5) > count_of(owner, *p4)) {
        swap_slots(p4, p5);
        if (count_of(owner, *p4) > count_of(owner, *p3)) {
            swap_slots(p3, p4);
            if (count_of(owner, *p3) > count_of(owner, *p2)) {
                swap_slots(p2, p3);
                if (count_of(owner, *p2) > count_of(owner, *p1)) {
                    swap_slots(p1, p2);
                    return code + 4;
                }
                return code + 3;
            }
            return code + 2;
        }
        return code + 1;
    }
    return code;
}

int FUN_008483f0(long *p1, long *p2, long *p3, long *p4, long *p5) {
    int code = FUN_00848134(p1, p2, p3, p5);

    const long owner = *p5;
    if (count_of(owner, *p3) < count_of(owner, *p4)) {
        swap_slots(p3, p4);
        if (count_of(owner, *p2) < count_of(owner, *p3)) {
            swap_slots(p2, p3);
            if (count_of(owner, *p1) < count_of(owner, *p2)) {
                swap_slots(p1, p2);
                code += 3;
            } else {
                code += 2;
            }
        } else {
            code += 1;
        }
    }
    return code;
}
