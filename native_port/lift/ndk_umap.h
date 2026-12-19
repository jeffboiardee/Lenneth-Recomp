#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <string>

// Mirrors the NDK libc++ std::unordered_map layout so lifted code can read and fill tables
// created by this code. Node layout follows libc++: next, hash, key, then the mapped value at
// the next offset that satisfies its alignment (0x18 for Node* -> int, 0x28 for string -> void*).
// Lookups use the same bucket rule as libc++ for prime bucket counts (hash % n), so the
// bucket counts here are always prime. Iteration order and growth policy may differ from libc++.
namespace ndk_umap {

struct Link {
    Link *next;
    std::size_t hash;
};

template <class K, class V>
struct Entry {
    Link *next;
    std::size_t hash;
    K key;
    V value;
};

using Node = Entry<std::string, void *>;

struct Table {
    Link **buckets;
    std::size_t bucket_count;
    // The before-begin sentinel is the address of this field, so its `next` aliases `first`.
    Link *first;
    std::size_t size;
    float max_load_factor;
};

static_assert(sizeof(Node) == 0x30, "string -> pointer node size must match libc++");
static_assert(offsetof(Node, hash) == 0x8, "hash offset must match libc++");
static_assert(offsetof(Node, key) == 0x10, "key offset must match libc++");
static_assert(offsetof(Node, value) == 0x28, "value offset must match libc++");
using PtrIntEntry = Entry<void *, int>;
static_assert(offsetof(PtrIntEntry, value) == 0x18, "pointer -> int value offset must match libc++");
static_assert(sizeof(PtrIntEntry) == 0x20, "pointer -> int node size must match libc++");
static_assert(sizeof(Table) == 0x28, "table size must match libc++");
static_assert(offsetof(Table, first) == 0x10, "first offset must match libc++");
static_assert(offsetof(Table, size) == 0x18, "size offset must match libc++");
static_assert(offsetof(Table, max_load_factor) == 0x20, "load factor offset must match libc++");

template <class K>
inline std::size_t hash_of(const K &key) {
    return std::hash<K>{}(key);
}

inline Link *sentinel(Table *t) {
    return reinterpret_cast<Link *>(&t->first);
}

template <class K, class V>
Entry<K, V> *find(Table *t, const K &key, std::size_t h) {
    if (t->bucket_count == 0) {
        return nullptr;
    }
    const std::size_t idx = h % t->bucket_count;
    Link *before = t->buckets[idx];
    if (!before) {
        return nullptr;
    }
    for (Link *p = before->next; p; p = p->next) {
        auto *n = reinterpret_cast<Entry<K, V> *>(p);
        if (n->hash == h && n->key == key) {
            return n;
        }
        if (!p->next || p->next->hash % t->bucket_count != idx) {
            break;
        }
    }
    return nullptr;
}

// Links a node whose hash is already set. Matches libc++ insertion for an empty and a non-empty bucket.
inline void link_node(Table *t, Link *nd) {
    const std::size_t idx = nd->hash % t->bucket_count;
    if (Link *before = t->buckets[idx]) {
        nd->next = before->next;
        before->next = nd;
        return;
    }
    nd->next = t->first;
    t->first = nd;
    t->buckets[idx] = sentinel(t);
    if (nd->next) {
        t->buckets[nd->next->hash % t->bucket_count] = nd;
    }
}

inline bool is_prime(std::size_t n) {
    if (n < 2) {
        return false;
    }
    for (std::size_t d = 2; d * d <= n; ++d) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

inline void rehash(Table *t, std::size_t requested) {
    std::size_t n = std::max<std::size_t>(requested, 3);
    while (!is_prime(n)) {
        ++n;
    }
    Link *cur = t->first;
    delete[] t->buckets;
    t->buckets = new Link *[n]();
    t->bucket_count = n;
    t->first = nullptr;
    while (cur) {
        Link *next = cur->next;
        cur->next = nullptr;
        link_node(t, cur);
        cur = next;
    }
}

// Inserts key -> value unless the key exists, and returns the node for the key, as emplace does.
template <class K, class V>
Entry<K, V> *emplace_unique(Table *t, const K &key, V value) {
    const std::size_t h = hash_of(key);
    if (Entry<K, V> *existing = find<K, V>(t, key, h)) {
        return existing;
    }
    const float mlf = t->max_load_factor > 0 ? t->max_load_factor : 1.0f;
    const std::size_t needed = t->size + 1;
    if (t->bucket_count == 0 || static_cast<float>(needed) > mlf * static_cast<float>(t->bucket_count)) {
        const std::size_t byLoad = static_cast<std::size_t>(static_cast<float>(needed) / mlf) + 1;
        rehash(t, std::max(2 * t->bucket_count, byLoad));
    }
    auto *nd = new Entry<K, V>{nullptr, h, key, value};
    link_node(t, reinterpret_cast<Link *>(nd));
    t->size++;
    return nd;
}

// Unlinks and deletes one node found by find(), fixing the bucket pointers the way libc++ erase does.
template <class K, class V>
void erase(Table *t, Entry<K, V> *nd) {
    auto *link = reinterpret_cast<Link *>(nd);
    const std::size_t idx = nd->hash % t->bucket_count;
    Link *before = t->buckets[idx];
    while (before->next != link) {
        before = before->next;
    }
    before->next = link->next;
    const bool first_in_bucket = before == sentinel(t) || before->hash % t->bucket_count != idx;
    if (first_in_bucket && (link->next == nullptr || link->next->hash % t->bucket_count != idx)) {
        t->buckets[idx] = nullptr;
    }
    if (link->next != nullptr && link->next->hash % t->bucket_count != idx) {
        t->buckets[link->next->hash % t->bucket_count] = before;
    }
    t->size--;
    delete nd;
}

}  // namespace ndk_umap
