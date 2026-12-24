#pragma once

// Calls between lifted functions on hosts whose C calling convention is not AAPCS64 (Windows x64).
//
// The lifted code calls through casted pointers: the caller's argument list rarely matches the callee's. That works on
// arm64 because integer and float arguments are numbered separately (x0-x7, d0-d7) and extra ones are harmless. Win64
// shares four positional slots between both kinds, so the same casts would pass garbage. Here every indirect call fills
// an emulated AArch64 register block, and an adapter built from the callee's real type reads its arguments from it.
//
// win/translate_sources.py rewrites the sources to use this header:
//   (void *)&f, reinterpret_cast<void *>(&f)   -> lift_fnptr(&f)      records the adapter for f's type
//   reinterpret_cast<unsigned long>(&f)        -> lift_fnword(&f)     the same, as an integer
//   reinterpret_cast<T>(p), (R (*)(A...))p     -> lift_rcast<T>(p)    a callable when T is a function pointer

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <tuple>
#include <type_traits>
#include <utility>

extern "C" std::uint64_t lift_x8_pass;
extern "C" std::uint64_t lift_sp_pass;
extern "C" char lift_fatal_note[256];

struct lift_regs {
    std::uint64_t x[8];
    std::uint64_t d[8];
    std::uint64_t x8;
    const std::uint64_t *stack;  // arguments past the registers, one 8-byte slot each
    int nstack;
};
typedef void (*lift_adapter)(void *fn, lift_regs &r);

// Host function -> adapter. Zero-initialised open addressing, so static initialisers can use it in any order and other
// threads can read it while a function is added.
struct lift_adapter_slot {
    std::atomic<void *> fn;
    std::atomic<lift_adapter> adapter;
};
constexpr std::size_t kLiftAdapterSlots = 1u << 16;
extern lift_adapter_slot lift_adapter_table[kLiftAdapterSlots];  // win/lift_abi.cpp
void lift_adapter_add(void *fn, lift_adapter adapter);
[[noreturn]] void lift_adapter_missing(void *fn);

static inline std::size_t lift_adapter_hash(void *fn) {
    return static_cast<std::size_t>((reinterpret_cast<std::uintptr_t>(fn) * 0x9E3779B97F4A7C15ull) >> 48);
}
static inline lift_adapter lift_adapter_find(void *fn) {
    for (std::size_t i = lift_adapter_hash(fn);; i = (i + 1) & (kLiftAdapterSlots - 1)) {
        void *k = lift_adapter_table[i].fn.load(std::memory_order_acquire);
        if (k == fn) return lift_adapter_table[i].adapter.load(std::memory_order_acquire);
        if (k == nullptr) return nullptr;
    }
}

// Homogeneous float aggregates (up to four floats or doubles) travel in d registers.
template <class F> struct lift_only {
    template <class T, class = std::enable_if_t<std::is_same<T, F>::value>> operator T() const;
};
template <class T, class F, std::size_t... I>
auto lift_hfa_probe(std::index_sequence<I...>, int) -> decltype(T{(static_cast<void>(I), lift_only<F>{})...}, std::true_type{});
template <class T, class F, std::size_t... I>
std::false_type lift_hfa_probe(std::index_sequence<I...>, long long);
template <class T, class F> constexpr int lift_hfa_count() {
    if constexpr (std::is_class<T>::value && std::is_aggregate<T>::value && std::is_trivially_copyable<T>::value &&
                  sizeof(T) % sizeof(F) == 0 && sizeof(T) / sizeof(F) >= 1 && sizeof(T) / sizeof(F) <= 4) {
        constexpr std::size_t n = sizeof(T) / sizeof(F);
        return decltype(lift_hfa_probe<T, F>(std::make_index_sequence<n>{}, 0))::value ? static_cast<int>(n) : 0;
    } else {
        return 0;
    }
}

// Classes that AAPCS64 passes and returns through memory.
template <class T> constexpr bool lift_in_memory() {
    return !std::is_trivially_copyable<T>::value || !std::is_trivially_destructible<T>::value ||
           (sizeof(T) > 16 && lift_hfa_count<T, float>() == 0 && lift_hfa_count<T, double>() == 0);
}

// A w-register write clears the upper half; narrower types are extended to 32 bits first.
template <class T> static inline std::uint64_t lift_to_word(T v) {
    if constexpr (std::is_pointer<T>::value) return reinterpret_cast<std::uint64_t>(v);
    else if constexpr (std::is_null_pointer<T>::value) return 0;
    else if constexpr (std::is_enum<T>::value) return lift_to_word(static_cast<std::underlying_type_t<T>>(v));
    else if constexpr (sizeof(T) >= 8) return static_cast<std::uint64_t>(v);
    else if constexpr (std::is_signed<T>::value) return static_cast<std::uint32_t>(static_cast<std::int32_t>(v));
    else return static_cast<std::uint32_t>(v);
}
template <class T> static inline T lift_from_word(std::uint64_t w) {
    if constexpr (std::is_pointer<T>::value) return reinterpret_cast<T>(w);
    else if constexpr (std::is_same<T, bool>::value) return (w & 0xff) != 0;
    else return static_cast<T>(w);
}

struct lift_reader {
    lift_regs &r;
    int ni = 0, nf = 0, ns = 0;
    std::uint64_t stack_word() {
        const int i = ns++;
        if (i < r.nstack) return r.stack[i];
        // An asm2c caller's emulated stack holds arguments that its call site did not list.
        if (lift_sp_pass != 0 && i < 16) return reinterpret_cast<const std::uint64_t *>(lift_sp_pass)[i];
        return 0;
    }
    std::uint64_t int_word() { return ni < 8 ? r.x[ni++] : stack_word(); }
    std::uint64_t fp_word() { return nf < 8 ? r.d[nf++] : stack_word(); }
    template <class T> T get() {
        if constexpr (std::is_reference<T>::value) {
            return static_cast<T>(*reinterpret_cast<std::remove_reference_t<T> *>(int_word()));
        } else if constexpr (std::is_floating_point<T>::value) {
            const std::uint64_t w = fp_word();
            T v;
            std::memcpy(&v, &w, sizeof v);
            return v;
        } else if constexpr (std::is_class<T>::value || std::is_union<T>::value) {
            if constexpr (lift_in_memory<T>()) {
                return *reinterpret_cast<T *>(int_word());
            } else {
                T v;
                auto *out = reinterpret_cast<unsigned char *>(&v);
                if constexpr (lift_hfa_count<T, float>() != 0 || lift_hfa_count<T, double>() != 0) {
                    constexpr std::size_t e = lift_hfa_count<T, float>() != 0 ? 4 : 8;
                    for (std::size_t o = 0; o < sizeof(T); o += e) {
                        const std::uint64_t w = fp_word();
                        std::memcpy(out + o, &w, e);
                    }
                } else {
                    for (std::size_t o = 0; o < sizeof(T); o += 8) {
                        const std::uint64_t w = int_word();
                        std::memcpy(out + o, &w, sizeof(T) - o < 8 ? sizeof(T) - o : 8);
                    }
                }
                return v;
            }
        } else {
            return lift_from_word<T>(int_word());
        }
    }
};

struct lift_writer {
    lift_regs &r;
    std::uint64_t *stack;
    int ni = 0, nf = 0;
    void stack_word(std::uint64_t w) { stack[r.nstack++] = w; }
    void int_word(std::uint64_t w) { if (ni < 8) r.x[ni++] = w; else stack_word(w); }
    void fp_word(std::uint64_t w) { if (nf < 8) r.d[nf++] = w; else stack_word(w); }
    template <class T> void put(T &v) {
        typedef std::remove_cv_t<T> U;
        if constexpr (std::is_floating_point<U>::value) {
            std::uint64_t w = 0;
            std::memcpy(&w, &v, sizeof v);
            fp_word(w);
        } else if constexpr (std::is_class<U>::value || std::is_union<U>::value) {
            if constexpr (lift_in_memory<U>()) {
                int_word(reinterpret_cast<std::uint64_t>(&v));
            } else {
                const auto *in = reinterpret_cast<const unsigned char *>(&v);
                constexpr bool hfa = lift_hfa_count<U, float>() != 0 || lift_hfa_count<U, double>() != 0;
                constexpr std::size_t e = lift_hfa_count<U, float>() != 0 ? 4 : 8;
                for (std::size_t o = 0; o < sizeof(U); o += e) {
                    std::uint64_t w = 0;
                    std::memcpy(&w, in + o, sizeof(U) - o < e ? sizeof(U) - o : e);
                    if constexpr (hfa) fp_word(w); else int_word(w);
                }
            }
        } else {
            int_word(lift_to_word<U>(v));
        }
    }
};

// A float result that word callers (lift_icall) read as its bits.
struct lift_float_and_word { float value; };

template <class R> static inline void lift_store_result(lift_regs &r, R &&value) {
    lift_regs out;
    out.nstack = 0;
    lift_writer w{out, nullptr};
    w.put(value);
    for (int i = 0; i < w.ni; ++i) r.x[i] = out.x[i];
    for (int i = 0; i < w.nf; ++i) r.d[i] = out.d[i];
    if constexpr (std::is_same<std::decay_t<R>, lift_float_and_word>::value) r.x[0] = r.d[0];
}

template <class R, class... A> void lift_adapt(void *fn, lift_regs &r) {
    lift_reader in{r};
    std::tuple<A...> args{in.template get<A>()...};  // braces: evaluated left to right
    auto call = [&](auto &&...a) -> R { return reinterpret_cast<R (*)(A...)>(fn)(static_cast<A>(a)...); };
    if constexpr (std::is_void<R>::value) {
        std::apply(call, args);
    } else if constexpr (std::is_reference<R>::value) {
        r.x[0] = reinterpret_cast<std::uint64_t>(&std::apply(call, args));
    } else if constexpr (std::is_class<R>::value && lift_in_memory<R>()) {
        const std::uint64_t out = r.x8;
        new (reinterpret_cast<void *>(out)) R(std::apply(call, args));
    } else {
        lift_store_result(r, std::apply(call, args));
    }
}
// A C variadic function: the integer registers left after the named parameters follow as variadic words.
template <class R, class... A> void lift_adapt_variadic(void *fn, lift_regs &r) {
    lift_reader in{r};
    std::tuple<A...> args{in.template get<A>()...};
    std::uint64_t v[8] = {};
    for (int i = 0; in.ni < 8; ++i) v[i] = in.int_word();
    auto call = [&](auto &&...a) -> R {
        return reinterpret_cast<R (*)(A..., ...)>(fn)(static_cast<A>(a)..., v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]);
    };
    if constexpr (std::is_void<R>::value) std::apply(call, args);
    else lift_store_result(r, std::apply(call, args));
}

// A PLT thunk is a jump: its adapter hands the whole register block, arguments and result, to the target.
static inline void *lift_thunk(void *fn, lift_adapter forward) {
    lift_adapter_add(fn, forward);
    return fn;
}

template <class R, class... A> static inline void *lift_fnptr(R (*fn)(A...)) {
    lift_adapter_add(reinterpret_cast<void *>(fn), &lift_adapt<R, A...>);
    return reinterpret_cast<void *>(fn);
}
template <class R, class... A> static inline void *lift_fnptr(R (*fn)(A..., ...)) {
    lift_adapter_add(reinterpret_cast<void *>(fn), &lift_adapt_variadic<R, A...>);
    return reinterpret_cast<void *>(fn);
}
template <class T, class = std::enable_if_t<!std::is_function<T>::value>> static inline void *lift_fnptr(T *p) {
    return const_cast<void *>(reinterpret_cast<const volatile void *>(p));
}
template <class T> static inline std::uint64_t lift_fnword(T p) { return reinterpret_cast<std::uint64_t>(lift_fnptr(p)); }

template <class Sig> struct lift_callable;
template <class R, class... A> struct lift_callable<R (*)(A...)> {
    void *fn = nullptr;
    lift_callable() = default;
    explicit lift_callable(void *p) : fn(p) {}
    lift_callable(std::nullptr_t) {}
    lift_callable(R (*p)(A...)) : fn(lift_fnptr(p)) {}
    friend bool operator==(const lift_callable &a, std::nullptr_t) { return a.fn == nullptr; }
    friend bool operator!=(const lift_callable &a, std::nullptr_t) { return a.fn != nullptr; }
    explicit operator bool() const { return fn != nullptr; }
    // Deleted on purpose: a plain pointer would be called with the host convention. Keep the callable (auto).
    typedef R (*pointer)(A...);
    operator pointer() const = delete;
    R operator()(A... args) const {
        const lift_adapter adapter = lift_adapter_find(fn);
        if (adapter == nullptr) lift_adapter_missing(fn);
        lift_regs r;
        std::memset(&r, 0, sizeof r);
        std::uint64_t stack[4 * sizeof...(A) + 1];
        r.stack = stack;
        lift_writer w{r, stack};
        (w.put(args), ...);
        (void)w;
        if constexpr (std::is_void<R>::value) {
            adapter(fn, r);
        } else if constexpr (std::is_reference<R>::value) {
            adapter(fn, r);
            return static_cast<R>(*reinterpret_cast<std::remove_reference_t<R> *>(r.x[0]));
        } else if constexpr (std::is_class<R>::value && lift_in_memory<R>()) {
            alignas(R) unsigned char out[sizeof(R)] = {};
            r.x8 = reinterpret_cast<std::uint64_t>(out);
            lift_x8_pass = r.x8;  // an asm2c callee takes x8 from here
            adapter(fn, r);
            R *p = reinterpret_cast<R *>(out);
            R result(std::move(*p));
            p->~R();
            return result;
        } else {
            r.x8 = lift_x8_pass;  // an asm2c call site's x8
            adapter(fn, r);
            r.nstack = 0;
            lift_reader out{r};
            return out.template get<R>();
        }
    }
};

// A pointer cast to R (*)(...): each call is made as if the function were declared with the argument types given.
template <class R> struct lift_callable<R (*)(...)> {
    void *fn = nullptr;
    lift_callable() = default;
    explicit lift_callable(void *p) : fn(p) {}
    lift_callable(std::nullptr_t) {}
    friend bool operator==(const lift_callable &a, std::nullptr_t) { return a.fn == nullptr; }
    friend bool operator!=(const lift_callable &a, std::nullptr_t) { return a.fn != nullptr; }
    explicit operator bool() const { return fn != nullptr; }
    template <class... A> R operator()(A... args) const { return lift_callable<R (*)(A...)>{fn}(args...); }
};

template <class T> struct lift_is_callable : std::false_type {};
template <class S> struct lift_is_callable<lift_callable<S>> : std::true_type {};
template <class T, class E> static inline decltype(auto) lift_rcast(E &&e) {
    if constexpr (lift_is_callable<T>::value) {
        typedef std::decay_t<E> D;
        if constexpr (std::is_integral<D>::value) return T{reinterpret_cast<void *>(static_cast<std::uintptr_t>(e))};
        else return T{const_cast<void *>(reinterpret_cast<const void *>(e))};
    } else if constexpr (std::is_pointer<T>::value && std::is_function<std::remove_pointer_t<T>>::value) {
        typedef std::decay_t<E> D;
        if constexpr (std::is_integral<D>::value) return lift_callable<T>{reinterpret_cast<void *>(static_cast<std::uintptr_t>(e))};
        else return lift_callable<T>{const_cast<void *>(reinterpret_cast<const void *>(e))};
    } else {
        return reinterpret_cast<T>(e);
    }
}
