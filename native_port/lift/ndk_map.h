#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#include "native_port/lift/ghidra_shim.h"

// Mirrors the NDK libc++ std::map<std::string, T*> (__tree) layout so lifted code and these helpers can share one
// tree. Node: left, right, parent, is_black, then the pair {24-byte string key, 8-byte mapped pointer} at +0x20
// (value at +0x38, 0x40 bytes total). Tree header (the std::map object): begin node, end node (whose `left` is the
// root; iterators compare against its address), size. Keys are NDK-layout string blobs (lift_string), compared
// bytewise like std::less<std::string>. The generator rewrites the inlined __tree<...>::X calls to lift_tree_X.
// Balancing: nodes are inserted unbalanced (is_black stays 0) and are never erased here, which keeps every layout
// invariant the lifted readers rely on (begin node = leftmost, in-order iteration via parent links) while giving
// up the red-black rebalancing the original did; lookups stay correct, only worst-case depth differs.

struct lift_tree_node {
    lift_tree_node *left;
    lift_tree_node *right;
    lift_tree_node *parent;
    bool is_black;
    lift_string key;
    void *value;
};

struct lift_tree {
    lift_tree_node *begin_node;
    lift_tree_node *root;  // the end node's `left`; &root is the end node
    std::size_t size;
};

static_assert(offsetof(lift_tree_node, key) == 0x20, "map node key offset must match libc++");
static_assert(offsetof(lift_tree_node, value) == 0x38, "map node value offset must match libc++");
static_assert(sizeof(lift_tree_node) == 0x40, "map node size must match libc++");
static_assert(sizeof(lift_tree) == 0x18, "map object size must match libc++");

inline const unsigned char *lift_string_data(const lift_string *s, std::size_t *len) {
    const unsigned char *b = s->lift_bytes;
    if (b[0] & 1) {
        std::memcpy(len, b + 8, sizeof *len);
        const unsigned char *p;
        std::memcpy(&p, b + 16, sizeof p);
        return p;
    }
    *len = b[0] >> 1;
    return b + 1;
}

inline int lift_string_compare(const lift_string *a, const lift_string *b) {
    std::size_t la, lb;
    const unsigned char *pa = lift_string_data(a, &la);
    const unsigned char *pb = lift_string_data(b, &lb);
    const int c = std::memcmp(pa, pb, la < lb ? la : lb);
    if (c != 0) {
        return c;
    }
    return la < lb ? -1 : (la > lb ? 1 : 0);
}

inline lift_tree_node *lift_tree_end(lift_tree *t) {
    return reinterpret_cast<lift_tree_node *>(&t->root);
}

// Ghidra's names for libc++ tree node types; lifted code only passes pointers to them.
struct __tree_node;
struct __tree_end_node;
struct __tree_node_base;

// __tree::find(key): the node, or the end node. Returned as a slot value because Ghidra types the result as a long
// or as any pointer type.
inline lift_tree_node *lift_tree_find_node(void *tree, const void *key) {
    auto *t = static_cast<lift_tree *>(tree);
    const auto *k = static_cast<const lift_string *>(key);
    lift_tree_node *best = lift_tree_end(t);
    for (lift_tree_node *n = t->root; n != nullptr;) {
        const int c = lift_string_compare(&n->key, k);
        if (c >= 0) {
            best = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (best != lift_tree_end(t) && lift_string_compare(k, &best->key) < 0) {
        return lift_tree_end(t);
    }
    return best;
}

inline lift_slot_value lift_tree_find(void *tree, const void *key) {
    return lift_slot_value{reinterpret_cast<uint64_t>(lift_tree_find_node(tree, key))};
}

// __tree::__find_equal(parent, key): the child slot where key is or would be; *parent is the slot's owner. When the
// key exists the returned slot is `parent` itself (holding the node), as in libc++.
inline void **lift_tree_find_equal_impl(void *tree, void **parent, const void *key) {
    auto *t = static_cast<lift_tree *>(tree);
    const auto *k = static_cast<const lift_string *>(key);
    lift_tree_node *n = t->root;
    if (n == nullptr) {
        *parent = lift_tree_end(t);
        return reinterpret_cast<void **>(&t->root);
    }
    for (;;) {
        const int c = lift_string_compare(k, &n->key);
        if (c < 0) {
            if (n->left == nullptr) {
                *parent = n;
                return reinterpret_cast<void **>(&n->left);
            }
            n = n->left;
        } else if (c > 0) {
            if (n->right == nullptr) {
                *parent = n;
                return reinterpret_cast<void **>(&n->right);
            }
            n = n->right;
        } else {
            *parent = n;
            return parent;
        }
    }
}

template <class P>
inline void **lift_tree_find_equal(void *tree, P *parent, const void *key) {
    return lift_tree_find_equal_impl(tree, reinterpret_cast<void **>(parent), key);
}

inline void lift_tree_copy_key(lift_string *dst, const lift_string *src) {
    std::size_t len;
    const unsigned char *p = lift_string_data(src, &len);
    std::memset(dst->lift_bytes, 0, sizeof dst->lift_bytes);
    lift_string_assign(dst, reinterpret_cast<const char *>(p), len);
}

inline void lift_tree_free_key(lift_string *s) {
    if (s->lift_bytes[0] & 1) {
        void *heap;
        std::memcpy(&heap, s->lift_bytes + 16, sizeof heap);
        ::operator delete(heap);
    }
}

// __tree::__emplace_unique_key_args<K, pair<const K, V>>(key, pair): inserts {key, pair.second} when absent.
// `pair` is the NDK pair layout: the key blob followed by the mapped pointer at +0x18.
inline void lift_tree_emplace_unique_key_args(void *tree, const void *key, const void *pair) {
    auto *t = static_cast<lift_tree *>(tree);
    void *parent = nullptr;
    void **slot = lift_tree_find_equal_impl(tree, &parent, key);
    if (*slot != nullptr) {
        return;
    }
    auto *node = static_cast<lift_tree_node *>(::operator new(sizeof(lift_tree_node)));
    node->left = node->right = nullptr;
    node->parent = static_cast<lift_tree_node *>(parent);
    node->is_black = false;
    lift_tree_copy_key(&node->key, static_cast<const lift_string *>(key));
    std::memcpy(&node->value, static_cast<const unsigned char *>(pair) + 0x18, sizeof node->value);
    *slot = node;
    if (t->begin_node == lift_tree_end(t) || t->begin_node == nullptr || t->begin_node->left == node) {
        t->begin_node = node;
    }
    ++t->size;
}

// __tree::destroy(node): frees a subtree (key strings, then the nodes).
template <class N>
inline void lift_tree_destroy(void *tree, N *node) {
    auto *n = reinterpret_cast<lift_tree_node *>(node);
    if (n == nullptr) {
        return;
    }
    lift_tree_destroy(tree, n->left);
    lift_tree_destroy(tree, n->right);
    lift_tree_free_key(&n->key);
    ::operator delete(n);
}

// std::__tree_remove(root, z): unlinks z from the tree (binary-search-tree deletion, no recolouring; see the header
// comment). Callers then free the node themselves, as libc++'s erase does.
template <class R, class Z>
inline void lift_tree_remove(R *root_in, Z *z_in) {
    (void)root_in;
    auto *z = reinterpret_cast<lift_tree_node *>(z_in);
    auto relink = [](lift_tree_node *old, lift_tree_node *replacement) {
        lift_tree_node *p = old->parent;
        if (p->left == old) {
            p->left = replacement;
        } else {
            p->right = replacement;
        }
        if (replacement != nullptr) {
            replacement->parent = p;
        }
    };
    if (z->left == nullptr || z->right == nullptr) {
        relink(z, z->left != nullptr ? z->left : z->right);
        return;
    }
    lift_tree_node *succ = z->right;
    while (succ->left != nullptr) {
        succ = succ->left;
    }
    relink(succ, succ->right);
    relink(z, succ);
    succ->left = z->left;
    succ->left->parent = succ;
    succ->right = z->right;
    if (succ->right != nullptr) {
        succ->right->parent = succ;
    }
}
