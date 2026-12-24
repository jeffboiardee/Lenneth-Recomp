#include "native_port/win/lift_abi.h"

lift_adapter_slot lift_adapter_table[kLiftAdapterSlots];

void lift_adapter_add(void *fn, lift_adapter adapter) {
    for (std::size_t n = 0, i = lift_adapter_hash(fn); n < kLiftAdapterSlots; ++n, i = (i + 1) & (kLiftAdapterSlots - 1)) {
        void *k = lift_adapter_table[i].fn.load(std::memory_order_acquire);
        if (k == nullptr) {
            // The adapter is stored before the key is visible only for the thread that wins the slot; registration of
            // the same function always uses the same adapter, so a reader never sees a wrong one.
            void *expected = nullptr;
            lift_adapter none = nullptr;
            if (!lift_adapter_table[i].adapter.compare_exchange_strong(none, adapter)) {
                --n;
                i = (i + kLiftAdapterSlots - 1) & (kLiftAdapterSlots - 1);  // another thread is filling it: look again
                continue;
            }
            lift_adapter_table[i].fn.compare_exchange_strong(expected, fn);
            return;
        }
        if (k == fn) return;
    }
    std::fprintf(stderr, "lift: adapter table full\n");
    std::abort();
}

void lift_adapter_missing(void *fn) {
    std::fflush(stdout);
    std::snprintf(lift_fatal_note, sizeof lift_fatal_note, "lift: host function %p has no calling-convention adapter", fn);
    std::fprintf(stderr, "%s\n", lift_fatal_note);
    std::abort();
}
