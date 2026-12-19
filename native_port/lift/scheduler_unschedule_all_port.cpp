#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/libcxx_hash.h"

// Hand port of cocos2d::Scheduler::unscheduleAllForTarget(void *) (Ghidra 0x852148, vaddr 0x752148). The generated
// body is excluded in CMakeLists.txt. The hash lookup is a literal translation of the decompile. The helpers
// (removeHashElement, ccArrayContainsObject, ccArrayRemoveAllObjects, unscheduleUpdate) are reached through
// lift_fcall at their ELF addresses, so an unported helper aborts at its own address.

namespace {

constexpr unsigned long kHashObject = 0x30;
constexpr unsigned long kCurrentEntry = 0x38;
constexpr unsigned long kRemoveFlag = 0x40;

constexpr unsigned long kRemoveHashElementVaddr = 0x7502fcUL;
constexpr unsigned long kCcArrayContainsObjectVaddr = 0x75ef54UL;
constexpr unsigned long kCcArrayRemoveAllObjectsVaddr = 0x75edecUL;
constexpr unsigned long kUnscheduleUpdateVaddr = 0x7519b4UL;

template <typename T>
T &field(void *base, long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

}  // namespace

// cocos2d::Scheduler::unscheduleAllForTarget(void *), ELF 0x752148.
void cocos2d_Scheduler_unscheduleAllForTarget(Scheduler *self, void *target) {
    if (target == nullptr) {
        return;
    }
    void *hashObject = field<void *>(self, kHashObject);
    if (hashObject != nullptr) {
        long *table = reinterpret_cast<long *>(field<void *>(hashObject, 0x28));
        long nodeOffset = table[4];
        std::uint32_t bucketMask = static_cast<std::uint32_t>(table[1]) - 1u;
        unsigned char *buckets = reinterpret_cast<unsigned char *>(table[0]);
        long node = *reinterpret_cast<long *>(buckets + static_cast<unsigned long>(ptr_bucket_hash(target) & bucketMask) * 0x10);
        while (node != 0) {
            unsigned char *entry = reinterpret_cast<unsigned char *>(node - nodeOffset);
            if (field<int>(entry, 0x58) == 8 && *reinterpret_cast<void **>(field<void *>(entry, 0x50)) == target) {
                void *array = field<void *>(entry, 0x00);
                void *ref = field<void *>(entry, 0x18);
                if ((lift_fcall(kCcArrayContainsObjectVaddr, array, ref) & 1) != 0 &&
                    field<unsigned char>(entry, 0x20) == 0) {
                    cocos2d_Ref_retain(reinterpret_cast<Ref *>(ref));
                    field<unsigned char>(entry, 0x20) = 1;
                }
                lift_fcall(kCcArrayRemoveAllObjectsVaddr, array);
                if (field<void *>(self, kCurrentEntry) == entry) {
                    field<unsigned char>(self, kRemoveFlag) = 1;
                } else {
                    lift_fcall(kRemoveHashElementVaddr, self, entry);
                }
                break;
            }
            node = field<long>(entry, 0x48);
        }
    }
    lift_fcall(kUnscheduleUpdateVaddr, self, target);
}

static lift_fn_register lift_reg_scheduler_unschedule_all_for_target(
    0x752148UL, reinterpret_cast<void *>(static_cast<void (*)(Scheduler *, void *)>(&cocos2d_Scheduler_unscheduleAllForTarget)));
