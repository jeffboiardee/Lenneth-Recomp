// Subset of uthash (ordered, 8-byte keys) with the same field layout as the lifted engine's
// UT_hash_handle / UT_hash_table, so the scheduler port can share the table with generated code.
// Bucket expansion is not implemented: the table stays at 32 buckets. That only affects chain
// length, not lookup results.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace uthash_min {

struct Handle {
    void *tbl;
    void *prev;  // Node base of the previous element in insertion order.
    void *next;  // Node base of the next element in insertion order.
    Handle *hh_prev;
    Handle *hh_next;
    void *key;
    unsigned keylen;
    unsigned hashv;
};

struct Bucket {
    Handle *head;
    unsigned count;
    unsigned expand_mult;
};

struct Table {
    Bucket *buckets;
    unsigned num_buckets;
    unsigned log2;
    std::size_t num_items;
    Handle *tail;
    std::size_t hho;
    unsigned ideal_chain_maxlen;
    unsigned nonideal_items;
    unsigned ineffective_expands;
    unsigned noexpand;
    unsigned signature;
};

static_assert(sizeof(Handle) == 0x38, "UT_hash_handle layout");
static_assert(offsetof(Handle, hh_prev) == 0x18 && offsetof(Handle, keylen) == 0x30, "UT_hash_handle offsets");
static_assert(sizeof(Bucket) == 0x10, "UT_hash_bucket layout");
static_assert(sizeof(Table) == 0x40, "UT_hash_table layout");
static_assert(offsetof(Table, tail) == 0x18 && offsetof(Table, signature) == 0x38, "UT_hash_table offsets");

// Element header placed at `handle_offset` inside a caller's node type.
inline constexpr std::size_t kHandleOffset = 0x50;

inline unsigned hash8(std::uint64_t key) {
    std::uint32_t lo = static_cast<std::uint32_t>(key);
    std::uint32_t hi = static_cast<std::uint32_t>(key >> 32);
    std::uint32_t iv = hi - 0x61c88647u;
    std::uint32_t h = ((((lo & 0xff000000u) - iv) + (lo & 0xff0000u) + (lo & 0xff00u) + (lo & 0xffu) + 0x9f49bac2u) ^ 0x7f76du);
    std::uint32_t u4 = ((iv - h) + 0x1124109u) ^ (h << 8);
    std::uint32_t u5 = (0xfeedbef7u - (h + u4)) ^ (u4 >> 13);
    h = ((h - u4) - u5) ^ (u5 >> 12);
    u4 = ((u4 - u5) - h) ^ (h << 16);
    u5 = ((u5 - h) - u4) ^ (u4 >> 5);
    h = ((h - u4) - u5) ^ (u5 >> 3);
    u4 = ((u4 - u5) - h) ^ (h << 10);
    return ((u5 - h) - u4) ^ (u4 >> 15);
}

template <typename Node>
inline Node *node_of(Handle *h) {
    return reinterpret_cast<Node *>(reinterpret_cast<char *>(h) - kHandleOffset);
}

template <typename Node>
inline Handle *handle_of(Node *n) {
    return reinterpret_cast<Handle *>(reinterpret_cast<char *>(n) + kHandleOffset);
}

template <typename Node>
inline Node *find(Node *head, std::uint64_t key) {
    if (!head) return nullptr;
    Table *t = static_cast<Table *>(head->hh.tbl);
    unsigned hv = hash8(key);
    for (Handle *h = t->buckets[hv & (t->num_buckets - 1)].head; h; h = h->hh_next) {
        if (h->keylen == 8 && *static_cast<std::uint64_t *>(h->key) == key) return node_of<Node>(h);
    }
    return nullptr;
}

// Adds `n` with `key` at the tail of the ordered list and at the front of its bucket.
template <typename Node>
inline void add(Node **head_slot, Node *n, std::uint64_t key) {
    Handle *hh = &n->hh;
    n->target = key;
    hh->key = &n->target;
    hh->keylen = 8;
    hh->hashv = hash8(key);
    hh->prev = nullptr;
    hh->next = nullptr;
    Table *t;
    if (!*head_slot) {
        t = static_cast<Table *>(std::calloc(1, sizeof(Table)));
        t->buckets = static_cast<Bucket *>(std::calloc(32, sizeof(Bucket)));
        t->num_buckets = 32;
        t->log2 = 5;
        t->hho = kHandleOffset;
        t->signature = 0xa0111fe1u;
        *head_slot = n;
        t->tail = hh;
    } else {
        t = static_cast<Table *>((*head_slot)->hh.tbl);
        Node *tail = node_of<Node>(t->tail);
        tail->hh.next = n;
        hh->prev = tail;
        t->tail = hh;
    }
    hh->tbl = t;
    t->num_items++;
    Bucket *b = &t->buckets[hh->hashv & (t->num_buckets - 1)];
    hh->hh_prev = nullptr;
    hh->hh_next = b->head;
    if (b->head) b->head->hh_prev = hh;
    b->head = hh;
    b->count++;
}

// Removes `n` from the table. Frees the table once it is empty.
template <typename Node>
inline void del(Node **head_slot, Node *n) {
    Handle *h = &n->hh;
    Table *t = static_cast<Table *>(h->tbl);
    Bucket *b = &t->buckets[h->hashv & (t->num_buckets - 1)];
    if (h->hh_prev) h->hh_prev->hh_next = h->hh_next;
    else b->head = h->hh_next;
    if (h->hh_next) h->hh_next->hh_prev = h->hh_prev;
    b->count--;

    Node *prev = static_cast<Node *>(h->prev);
    Node *next = static_cast<Node *>(h->next);
    if (prev) prev->hh.next = next;
    else *head_slot = next;
    if (next) next->hh.prev = prev;
    if (t->tail == h) t->tail = prev ? &prev->hh : nullptr;

    t->num_items--;
    if (t->num_items == 0) {
        std::free(t->buckets);
        std::free(t);
        *head_slot = nullptr;
    }
}

}  // namespace uthash_min
