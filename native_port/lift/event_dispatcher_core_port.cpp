#include <algorithm>
#include <cstdint>
#include <cstring>
#include <functional>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ndk_map.h"
#include "native_port/lift/ndk_umap.h"

// Hand port of cocos2d::EventDispatcher (cocos2d-x 3.13.1): listener registration, removal, priority sorting and
// event dispatch. The generated bodies inline libc++ unordered_map<string, ...>, unordered_map<Node*, ...>,
// set<Node*> and std::function internals that the lifter splits across unrelated locals, so none of them compile.
// This port works on the NDK container layouts in place (ndk_umap.h, the tree node layout), so lifted code that
// reads the same tables inline (resumeEventListenersForTarget, Node::pause) sees the same contents.
//
// EventDispatcher layout (Ref is 0x10):
//   +0x10  unordered_map<string, EventListenerVector*> _listenerMap
//   +0x38  unordered_map<string, DirtyFlag>            _priorityDirtyFlagMap
//   +0x60  unordered_map<Node*, vector<EventListener*>*> _nodeListenersMap
//   +0x88  unordered_map<Node*, int>                   _nodePriorityMap       (kept on the host, see below)
//   +0xb0  unordered_map<float, vector<Node*>>         _globalZOrderNodeMap   (kept on the host, see below)
//   +0xd8  vector<EventListener*> _toAddedListeners
//   +0xf0  vector<EventListener*> _toRemovedListeners
//   +0x108 set<Node*> _dirtyNodes
//   +0x120 int _inDispatch, +0x124 bool _isEnabled, +0x128 int _nodePriorityIndex
// _nodePriorityMap and _globalZOrderNodeMap are only touched by the sorting code, which is all in this file, so they
// are host containers and the original tables stay empty.
//
// EventListener layout: +0x10 std::function<void(Event*)> _onEvent (0x30 bytes, __f_ at +0x20), +0x40 _type,
// +0x48 string _listenerID, +0x60 _isRegistered, +0x64 _fixedPriority, +0x68 Node* _node, +0x70 _paused,
// +0x71 _isEnabled.
// EventListenerTouchOneByOne: std::functions onTouchBegan/Moved/Ended/Cancelled at +0x80/+0xb0/+0xe0/+0x110,
// vector<Touch*> _claimedTouches +0x140, bool _needSwallow +0x158. EventListenerTouchAllAtOnce: onTouchesBegan/
// Moved/Ended/Cancelled at +0x80/+0xb0/+0xe0/+0x110.
// EventListenerVector (0x18): vector* _fixedListeners, vector* _sceneGraphListeners, ssize_t _gt0Index.
// Event: +0xc _type, +0x10 _isStopped, +0x18 _currentTarget. EventTouch: +0x20 _eventCode, +0x28 vector<Touch*>.
// EventCustom: +0x28 string _eventName.
namespace {

using ListenerVec = std::vector<unsigned char *>;

constexpr unsigned int kDirtyNone = 0;
constexpr unsigned int kDirtyFixedPriority = 1;
constexpr unsigned int kDirtySceneGraphPriority = 2;

constexpr int kEventTouch = 0;
constexpr int kEventKeyboard = 1;
constexpr int kEventAcceleration = 2;
constexpr int kEventMouse = 3;
constexpr int kEventFocus = 4;
constexpr int kEventGameController = 5;
constexpr int kEventCustom = 6;

constexpr int kTouchBegan = 0;
constexpr int kTouchMoved = 1;
constexpr int kTouchEnded = 2;
constexpr int kTouchCancelled = 3;

constexpr unsigned long kDirectorGetInstance = 0x73b614UL;
constexpr unsigned long kSceneGetCameras = 0x7133ccUL;
constexpr unsigned long kEventCustomCtor = 0x73ff2cUL;
constexpr unsigned long kEventDtor = 0x73fdc4UL;
constexpr unsigned long kVisitingCameraVaddr = 0xc8a1b8UL;  // cocos2d::Camera::_visitingCamera

const char kIdTouchOneByOne[] = "__cc_touch_one_by_one";
const char kIdTouchAllAtOnce[] = "__cc_touch_all_at_once";
const char kIdKeyboard[] = "__cc_keyboard";
const char kIdMouse[] = "__cc_mouse";
const char kIdAcceleration[] = "__cc_acceleration";
const char kIdFocus[] = "__cc_focus_event";
const char kIdController[] = "__cc_controller";

// ---- raw field access --------------------------------------------------------------------------------------------

template <typename T>
T &at(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

ListenerVec *vec_at(void *base, unsigned long off) {
    return reinterpret_cast<ListenerVec *>(static_cast<unsigned char *>(base) + off);
}

int &in_dispatch(void *d) { return at<int>(d, 0x120); }

bool listener_registered(unsigned char *l) { return l[0x60] != 0; }
void set_registered(unsigned char *l, bool v) { l[0x60] = v ? 1 : 0; }
int fixed_priority(unsigned char *l) { return at<int>(l, 0x64); }
void *&associated_node(unsigned char *l) { return at<void *>(l, 0x68); }
bool listener_paused(unsigned char *l) { return l[0x70] != 0; }
bool listener_enabled(unsigned char *l) { return l[0x71] != 0; }
const lift_string *listener_id(unsigned char *l) { return reinterpret_cast<const lift_string *>(l + 0x48); }

ListenerVec *&fixed_listeners(void *lv) { return at<ListenerVec *>(lv, 0x0); }
ListenerVec *&scene_graph_listeners(void *lv) { return at<ListenerVec *>(lv, 0x8); }
long &gt0_index(void *lv) { return at<long>(lv, 0x10); }

bool listener_vector_empty(void *lv) {
    ListenerVec *sg = scene_graph_listeners(lv);
    ListenerVec *fx = fixed_listeners(lv);
    return (sg == nullptr || sg->empty()) && (fx == nullptr || fx->empty());
}

// EventListenerVector::clearSceneGraphListeners / clearFixedListeners (0x740214 / 0x740264).
void clear_scene_graph_listeners(void *lv) {
    ListenerVec *&sg = scene_graph_listeners(lv);
    if (sg != nullptr) {
        delete sg;
        sg = nullptr;
    }
}

void clear_fixed_listeners(void *lv) {
    ListenerVec *&fx = fixed_listeners(lv);
    if (fx != nullptr) {
        delete fx;
        fx = nullptr;
    }
}

void delete_listener_vector(void *lv) {
    clear_scene_graph_listeners(lv);
    clear_fixed_listeners(lv);
    lift_delete(lv);
}

void retain(void *ref) { cocos2d_Ref_retain(static_cast<Ref *>(ref)); }
void release(void *ref) { cocos2d_Ref_release(static_cast<Ref *>(ref)); }

// Virtual call through the object's vtable; the slot holds an ELF vaddr.
template <typename R, typename... A>
R vcall(void *obj, unsigned long off, A... args) {
    const unsigned long vptr = *static_cast<unsigned long *>(obj);
    const unsigned long target = *reinterpret_cast<unsigned long *>(vptr + off);
    return reinterpret_cast<R (*)(void *, A...)>(lift_resolve(target))(obj, args...);
}

// libc++ std::function<R(A...)>::operator(): __f_ at +0x20, operator() at vtable +0x30 taking each argument by
// rvalue reference.
bool function_empty(unsigned char *fn) { return at<void *>(fn, 0x20) == nullptr; }

template <typename... A>
long function_call(unsigned char *fn, A... args) {
    void *impl = at<void *>(fn, 0x20);
    if (impl == nullptr) {
        return 0;
    }
    const unsigned long vptr = *static_cast<unsigned long *>(impl);
    return lift_icall(reinterpret_cast<void *>(vptr + 0x30), impl, &args...);
}

// ---- unordered_map<string, T> ------------------------------------------------------------------------------------

struct StrEntry {
    ndk_umap::Link link;
    lift_string key;
    unsigned long value;
};
static_assert(offsetof(StrEntry, key) == 0x10, "string key offset must match libc++");
static_assert(offsetof(StrEntry, value) == 0x28, "mapped value offset must match libc++");
static_assert(sizeof(StrEntry) == 0x30, "string node size must match libc++");

std::size_t str_hash(const lift_string *s) {
    std::size_t len;
    const unsigned char *p = lift_string_data(s, &len);
    return std::hash<std::string_view>{}(std::string_view(reinterpret_cast<const char *>(p), len));
}

bool str_equal(const lift_string *a, const lift_string *b) { return lift_string_compare(a, b) == 0; }

ndk_umap::Table *listener_map(void *d) { return reinterpret_cast<ndk_umap::Table *>(static_cast<unsigned char *>(d) + 0x10); }
ndk_umap::Table *dirty_flag_map(void *d) { return reinterpret_cast<ndk_umap::Table *>(static_cast<unsigned char *>(d) + 0x38); }
ndk_umap::Table *node_listeners_map(void *d) { return reinterpret_cast<ndk_umap::Table *>(static_cast<unsigned char *>(d) + 0x60); }

StrEntry *str_find(ndk_umap::Table *t, const lift_string *key) {
    if (t->bucket_count == 0) {
        return nullptr;
    }
    const std::size_t h = str_hash(key);
    const std::size_t idx = h % t->bucket_count;
    ndk_umap::Link *before = t->buckets[idx];
    if (before == nullptr) {
        return nullptr;
    }
    for (ndk_umap::Link *p = before->next; p != nullptr; p = p->next) {
        auto *n = reinterpret_cast<StrEntry *>(p);
        if (n->link.hash == h && str_equal(&n->key, key)) {
            return n;
        }
        if (p->next == nullptr || p->next->hash % t->bucket_count != idx) {
            break;
        }
    }
    return nullptr;
}

StrEntry *str_emplace(ndk_umap::Table *t, const lift_string *key, unsigned long value) {
    const std::size_t h = str_hash(key);
    const float mlf = t->max_load_factor > 0 ? t->max_load_factor : 1.0f;
    const std::size_t needed = t->size + 1;
    if (t->bucket_count == 0 || static_cast<float>(needed) > mlf * static_cast<float>(t->bucket_count)) {
        const std::size_t byLoad = static_cast<std::size_t>(static_cast<float>(needed) / mlf) + 1;
        ndk_umap::rehash(t, std::max(2 * t->bucket_count, byLoad));
    }
    auto *n = static_cast<StrEntry *>(lift_new(sizeof(StrEntry)));
    n->link.next = nullptr;
    n->link.hash = h;
    lift_tree_copy_key(&n->key, key);
    n->value = value;
    ndk_umap::link_node(t, &n->link);
    t->size++;
    return n;
}

// Unlinks the node the way libc++ erase does, then frees its key and the node.
void str_erase(ndk_umap::Table *t, StrEntry *nd) {
    auto *link = &nd->link;
    const std::size_t idx = link->hash % t->bucket_count;
    ndk_umap::Link *before = t->buckets[idx];
    while (before->next != link) {
        before = before->next;
    }
    before->next = link->next;
    const bool first_in_bucket = before == ndk_umap::sentinel(t) || before->hash % t->bucket_count != idx;
    if (first_in_bucket && (link->next == nullptr || link->next->hash % t->bucket_count != idx)) {
        t->buckets[idx] = nullptr;
    }
    if (link->next != nullptr && link->next->hash % t->bucket_count != idx) {
        t->buckets[link->next->hash % t->bucket_count] = before;
    }
    t->size--;
    lift_tree_free_key(&nd->key);
    lift_delete(nd);
}

void str_erase_key(ndk_umap::Table *t, const lift_string *key) {
    if (StrEntry *e = str_find(t, key)) {
        str_erase(t, e);
    }
}

// A ListenerID built from a literal; freed by the destructor.
struct IdString {
    lift_string s;
    explicit IdString(const char *text) {
        std::memset(&s, 0, sizeof s);
        lift_string_lift_string(&s, text);
    }
    explicit IdString(const lift_string *src) {
        std::memset(&s, 0, sizeof s);
        lift_tree_copy_key(&s, src);
    }
    ~IdString() { lift_tree_free_key(&s); }
    IdString(const IdString &) = delete;
    IdString &operator=(const IdString &) = delete;
};

// ---- unordered_map<Node*, vector<EventListener*>*> ---------------------------------------------------------------

using NodeEntry = ndk_umap::Entry<void *, void *>;

ListenerVec *node_listeners(void *d, void *node) {
    NodeEntry *e = ndk_umap::find<void *, void *>(node_listeners_map(d), node, ndk_umap::hash_of(node));
    return e != nullptr ? static_cast<ListenerVec *>(e->value) : nullptr;
}

// ---- set<Node*> _dirtyNodes ---------------------------------------------------------------------------------------

struct PtrSetNode {
    PtrSetNode *left;
    PtrSetNode *right;
    PtrSetNode *parent;
    unsigned long is_black;
    void *key;
};
static_assert(sizeof(PtrSetNode) == 0x28, "set<Node*> node size must match libc++");

struct PtrSet {
    PtrSetNode *begin_node;
    PtrSetNode *root;  // the end node's `left`; &root is the end node
    std::size_t size;
};

PtrSet *dirty_nodes(void *d) { return reinterpret_cast<PtrSet *>(static_cast<unsigned char *>(d) + 0x108); }
PtrSetNode *set_end(PtrSet *s) { return reinterpret_cast<PtrSetNode *>(&s->root); }

// Nodes are linked without red-black rebalancing, as in ndk_map.h: the begin node stays the leftmost node and
// iteration follows parent links, which is all the lifted readers rely on.
void ptr_set_insert(PtrSet *set, void *key) {
    PtrSetNode *parent = set_end(set);
    PtrSetNode **slot = &set->root;
    for (PtrSetNode *n = set->root; n != nullptr;) {
        if (key == n->key) {
            return;
        }
        parent = n;
        slot = key < n->key ? &n->left : &n->right;
        n = *slot;
    }
    auto *node = static_cast<PtrSetNode *>(lift_new(sizeof(PtrSetNode)));
    node->left = node->right = nullptr;
    node->parent = parent;
    node->is_black = 0;
    node->key = key;
    *slot = node;
    if (set->begin_node->left != nullptr) {
        set->begin_node = set->begin_node->left;
    }
    ++set->size;
}

PtrSetNode *set_next(PtrSetNode *n) {
    if (n->right != nullptr) {
        n = n->right;
        while (n->left != nullptr) {
            n = n->left;
        }
        return n;
    }
    while (n->parent->left != n) {
        n = n->parent;
    }
    return n->parent;
}

void ptr_set_erase(PtrSet *set, void *key) {
    PtrSetNode *z = set->root;
    while (z != nullptr && z->key != key) {
        z = key < z->key ? z->left : z->right;
    }
    if (z == nullptr) {
        return;
    }
    if (set->begin_node == z) {
        set->begin_node = set_next(z);
    }
    lift_tree_remove(&set->root, z);
    lift_delete(z);
    --set->size;
}

void ptr_set_free(PtrSetNode *n) {
    if (n == nullptr) {
        return;
    }
    ptr_set_free(n->left);
    ptr_set_free(n->right);
    lift_delete(n);
}

void ptr_set_clear(PtrSet *set) {
    ptr_set_free(set->root);
    set->root = nullptr;
    set->begin_node = set_end(set);
    set->size = 0;
}

// ---- host-side sorting state --------------------------------------------------------------------------------------

std::unordered_map<void *, int> g_node_priority_map;
std::unordered_map<float, std::vector<void *>> g_global_zorder_node_map;

// ---- forward declarations -----------------------------------------------------------------------------------------

void set_dirty(void *d, const lift_string *id, unsigned int flag);
void update_listeners(void *d, unsigned char *event);
void force_add_event_listener(void *d, unsigned char *listener);
void resume_event_listeners_for_target(void *d, void *target, bool recursive);
void remove_event_listener(void *d, unsigned char *listener);

// ---- registration -------------------------------------------------------------------------------------------------

// EventDispatcher::setDirty (0x7426b8).
void set_dirty(void *d, const lift_string *id, unsigned int flag) {
    if (StrEntry *e = str_find(dirty_flag_map(d), id)) {
        *reinterpret_cast<unsigned int *>(&e->value) |= flag;
    } else {
        str_emplace(dirty_flag_map(d), id, flag);
    }
}

// EventDispatcher::associateNodeAndEventListener (0x742084).
void associate_node(void *d, void *node, unsigned char *listener) {
    ndk_umap::Table *map = node_listeners_map(d);
    NodeEntry *entry = ndk_umap::find<void *, void *>(map, node, ndk_umap::hash_of(node));
    if (entry == nullptr) {
        auto *vec = static_cast<unsigned long *>(lift_new(0x18));
        vec[0] = vec[1] = vec[2] = 0;
        entry = ndk_umap::emplace_unique<void *, void *>(map, node, vec);
    }
    static_cast<ListenerVec *>(entry->value)->push_back(listener);
}

// EventDispatcher::dissociateNodeAndEventListener (0x742218).
void dissociate_node(void *d, void *node, unsigned char *listener) {
    ndk_umap::Table *map = node_listeners_map(d);
    NodeEntry *entry = ndk_umap::find<void *, void *>(map, node, ndk_umap::hash_of(node));
    if (entry == nullptr) {
        return;
    }
    auto *listeners = static_cast<ListenerVec *>(entry->value);
    auto it = std::find(listeners->begin(), listeners->end(), listener);
    if (it != listeners->end()) {
        listeners->erase(it);
    }
    if (listeners->empty()) {
        ndk_umap::erase<void *, void *>(map, entry);
        delete listeners;
    }
}

// EventDispatcher::setDirtyForNode (0x741764).
void set_dirty_for_node(void *d, void *node) {
    if (node_listeners(d, node) != nullptr) {
        ptr_set_insert(dirty_nodes(d), node);
    }
    auto *children = vcall<ListenerVec *>(node, 0x230);  // Node::getChildren()
    for (std::size_t i = 0; i < children->size(); ++i) {
        set_dirty_for_node(d, (*children)[i]);
    }
}

// EventDispatcher::forceAddEventListener (0x742480).
void force_add_event_listener(void *d, unsigned char *listener) {
    IdString id(listener_id(listener));
    void *lv;
    if (StrEntry *e = str_find(listener_map(d), &id.s)) {
        lv = reinterpret_cast<void *>(e->value);
    } else {
        auto *fresh = static_cast<unsigned long *>(lift_new(0x18));
        fresh[0] = fresh[1] = fresh[2] = 0;
        lv = fresh;
        str_emplace(listener_map(d), &id.s, reinterpret_cast<unsigned long>(fresh));
    }
    cocos2d_EventDispatcher_EventListenerVector_push_back(static_cast<EventListenerVector *>(lv),
                                                          reinterpret_cast<EventListener *>(listener));
    if (fixed_priority(listener) == 0) {
        set_dirty(d, &id.s, kDirtySceneGraphPriority);
        void *node = associated_node(listener);
        associate_node(d, node, listener);
        if ((vcall<unsigned long>(node, 0x308) & 1) != 0) {  // Node::isRunning()
            resume_event_listeners_for_target(d, node, false);
        }
    } else {
        set_dirty(d, &id.s, kDirtyFixedPriority);
    }
}

// EventDispatcher::addEventListener (0x742400).
void add_event_listener(void *d, unsigned char *listener) {
    if (in_dispatch(d) == 0) {
        force_add_event_listener(d, listener);
    } else {
        vec_at(d, 0xd8)->push_back(listener);
    }
    retain(listener);
}

// EventDispatcher::addEventListenerWithSceneGraphPriority (0x742774).
void add_event_listener_with_scene_graph_priority(void *d, unsigned char *listener, void *node) {
    if ((vcall<unsigned long>(listener, 0x10) & 1) == 0) {  // checkAvailable()
        return;
    }
    associated_node(listener) = node;
    at<int>(listener, 0x64) = 0;
    set_registered(listener, true);
    add_event_listener(d, listener);
}

// EventDispatcher::addEventListenerWithFixedPriority (0x742834).
void add_event_listener_with_fixed_priority(void *d, unsigned char *listener, int priority) {
    if ((vcall<unsigned long>(listener, 0x10) & 1) == 0) {  // checkAvailable()
        return;
    }
    associated_node(listener) = nullptr;
    at<int>(listener, 0x64) = priority;
    set_registered(listener, true);
    listener[0x70] = 0;  // setPaused(false)
    add_event_listener(d, listener);
}

// EventDispatcher::setPriority (0x742b00).
void set_priority(void *d, unsigned char *listener, int priority) {
    if (listener == nullptr) {
        return;
    }
    for (ndk_umap::Link *p = listener_map(d)->first; p != nullptr; p = p->next) {
        void *lv = reinterpret_cast<void *>(reinterpret_cast<StrEntry *>(p)->value);
        ListenerVec *fx = fixed_listeners(lv);
        if (fx == nullptr) {
            continue;
        }
        if (std::find(fx->begin(), fx->end(), listener) != fx->end()) {
            if (fixed_priority(listener) != priority) {
                at<int>(listener, 0x64) = priority;
                set_dirty(d, listener_id(listener), kDirtyFixedPriority);
            }
            return;
        }
    }
}

// ---- removal ------------------------------------------------------------------------------------------------------

// EventDispatcher::releaseListener (0x742074).
void release_listener(void *, unsigned char *listener) {
    if (listener != nullptr) {
        release(listener);
    }
}

// EventDispatcher::removeEventListener (0x741db0).
void remove_event_listener(void *d, unsigned char *listener) {
    if (listener == nullptr) {
        return;
    }
    ListenerVec *to_removed = vec_at(d, 0xf0);
    if (std::find(to_removed->begin(), to_removed->end(), listener) != to_removed->end()) {
        return;
    }
    bool found = false;
    auto remove_in_vector = [&](ListenerVec *listeners) {
        if (listeners == nullptr) {
            return;
        }
        for (auto it = listeners->begin(); it != listeners->end(); ++it) {
            unsigned char *l = *it;
            if (l != listener) {
                continue;
            }
            retain(l);
            set_registered(l, false);
            if (associated_node(l) != nullptr) {
                dissociate_node(d, associated_node(l), l);
                associated_node(l) = nullptr;
            }
            if (in_dispatch(d) == 0) {
                listeners->erase(it);
                release_listener(d, l);
            } else {
                to_removed->push_back(l);
            }
            found = true;
            break;
        }
    };
    ndk_umap::Table *map = listener_map(d);
    for (ndk_umap::Link *p = map->first; p != nullptr;) {
        auto *entry = reinterpret_cast<StrEntry *>(p);
        ndk_umap::Link *next = p->next;
        void *lv = reinterpret_cast<void *>(entry->value);
        remove_in_vector(scene_graph_listeners(lv));
        if (found) {
            set_dirty(d, listener_id(listener), kDirtySceneGraphPriority);
        } else {
            remove_in_vector(fixed_listeners(lv));
            if (found) {
                set_dirty(d, listener_id(listener), kDirtyFixedPriority);
            }
        }
        if (listener_vector_empty(lv)) {
            str_erase_key(dirty_flag_map(d), listener_id(listener));
            str_erase(map, entry);
            delete_listener_vector(lv);
        }
        p = next;
        if (found) {
            break;
        }
    }
    if (found) {
        release_listener(d, listener);
        return;
    }
    ListenerVec *to_added = vec_at(d, 0xd8);
    for (auto it = to_added->begin(); it != to_added->end(); ++it) {
        if (*it == listener) {
            set_registered(listener, false);
            release_listener(d, listener);
            to_added->erase(it);
            break;
        }
    }
}

// EventDispatcher::removeEventListenersForTarget (0x741944).
void remove_event_listeners_for_target(void *d, void *target, bool recursive) {
    g_node_priority_map.erase(target);
    ptr_set_erase(dirty_nodes(d), target);
    if (ListenerVec *listeners = node_listeners(d, target)) {
        const ListenerVec copy = *listeners;
        for (unsigned char *l : copy) {
            remove_event_listener(d, l);
        }
    }
    ListenerVec *to_added = vec_at(d, 0xd8);
    for (auto it = to_added->begin(); it != to_added->end();) {
        unsigned char *l = *it;
        if (associated_node(l) == target) {
            associated_node(l) = nullptr;
            set_registered(l, false);
            release_listener(d, l);
            it = to_added->erase(it);
        } else {
            ++it;
        }
    }
    if (recursive) {
        auto *children = vcall<ListenerVec *>(target, 0x230);
        const ListenerVec copy = *children;
        for (unsigned char *child : copy) {
            remove_event_listeners_for_target(d, child, true);
        }
    }
}

// EventDispatcher::resumeEventListenersForTarget (0x7415c0). (pauseEventListenersForTarget is in node_pause_port.cpp.)
void resume_event_listeners_for_target(void *d, void *target, bool recursive) {
    if (ListenerVec *listeners = node_listeners(d, target)) {
        for (unsigned char *l : *listeners) {
            l[0x70] = 0;
        }
    }
    for (unsigned char *l : *vec_at(d, 0xd8)) {
        if (associated_node(l) == target) {
            l[0x70] = 0;
        }
    }
    set_dirty_for_node(d, target);
    if (recursive) {
        auto *children = vcall<ListenerVec *>(target, 0x230);
        const ListenerVec copy = *children;
        for (unsigned char *child : copy) {
            resume_event_listeners_for_target(d, child, true);
        }
    }
}

// EventDispatcher::removeEventListenersForListenerID (0x744400).
void remove_event_listeners_for_listener_id(void *d, const lift_string *id) {
    ndk_umap::Table *map = listener_map(d);
    if (StrEntry *entry = str_find(map, id)) {
        void *lv = reinterpret_cast<void *>(entry->value);
        auto remove_all = [&](ListenerVec *listeners) {
            if (listeners == nullptr) {
                return;
            }
            for (auto it = listeners->begin(); it != listeners->end();) {
                unsigned char *l = *it;
                set_registered(l, false);
                if (associated_node(l) != nullptr) {
                    dissociate_node(d, associated_node(l), l);
                    associated_node(l) = nullptr;
                }
                if (in_dispatch(d) == 0) {
                    it = listeners->erase(it);
                    release_listener(d, l);
                } else {
                    ++it;
                }
            }
        };
        remove_all(scene_graph_listeners(lv));
        remove_all(fixed_listeners(lv));
        str_erase_key(dirty_flag_map(d), id);
        if (in_dispatch(d) == 0) {
            str_erase(map, entry);
            delete_listener_vector(lv);
        }
    }
    ListenerVec *to_added = vec_at(d, 0xd8);
    for (auto it = to_added->begin(); it != to_added->end();) {
        unsigned char *l = *it;
        if (str_equal(listener_id(l), id)) {
            set_registered(l, false);
            release_listener(d, l);
            it = to_added->erase(it);
        } else {
            ++it;
        }
    }
}

// EventDispatcher::removeEventListenersForType (0x74474c).
void remove_event_listeners_for_type(void *d, int type) {
    const char *name = nullptr;
    switch (type) {
        case 1: name = kIdTouchOneByOne; break;
        case 2: name = kIdTouchAllAtOnce; break;
        case 3: name = kIdKeyboard; break;
        case 4: name = kIdMouse; break;
        case 5: name = kIdAcceleration; break;
        case 7: name = kIdController; break;
        default: return;
    }
    IdString id(name);
    remove_event_listeners_for_listener_id(d, &id.s);
}

// EventDispatcher::removeCustomEventListeners (0x74476c).
void remove_custom_event_listeners(void *d, const lift_string *name) { remove_event_listeners_for_listener_id(d, name); }

// ---- sorting ------------------------------------------------------------------------------------------------------

void *running_scene() {
    auto *director = reinterpret_cast<unsigned char *>(lift_fcall(kDirectorGetInstance));
    return at<void *>(director, 0x140);
}

// EventDispatcher::getListeners (0x743de0).
void *get_listeners(void *d, const lift_string *id) {
    StrEntry *e = str_find(listener_map(d), id);
    return e != nullptr ? reinterpret_cast<void *>(e->value) : nullptr;
}

// EventDispatcher::visitTarget (0x740e74).
void visit_target(void *d, void *node, bool is_root) {
    vcall<void>(node, 0x2a0);  // sortAllChildren()
    auto *children = vcall<ListenerVec *>(node, 0x230);
    const std::size_t count = children->size();
    std::size_t i = 0;
    auto record = [&]() {
        if (node_listeners(d, node) != nullptr) {
            g_global_zorder_node_map[vcall<float>(node, 0x48)].push_back(node);  // getGlobalZOrder()
        }
    };
    if (count > 0) {
        for (; i < count; ++i) {
            void *child = (*children)[i];
            if (child != nullptr && vcall<int>(child, 0x30) < 0) {  // getLocalZOrder()
                visit_target(d, child, false);
            } else {
                break;
            }
        }
        record();
        for (; i < count; ++i) {
            void *child = (*children)[i];
            if (child != nullptr) {
                visit_target(d, child, false);
            }
        }
    } else {
        record();
    }
    if (is_root) {
        std::vector<float> zorders;
        zorders.reserve(g_global_zorder_node_map.size());
        for (const auto &e : g_global_zorder_node_map) {
            zorders.push_back(e.first);
        }
        std::stable_sort(zorders.begin(), zorders.end(), [](float a, float b) { return a < b; });
        int &index = at<int>(d, 0x128);
        for (float z : zorders) {
            for (void *n : g_global_zorder_node_map[z]) {
                g_node_priority_map[n] = ++index;
            }
        }
        g_global_zorder_node_map.clear();
    }
}

// EventDispatcher::sortEventListenersOfSceneGraphPriority (0x744320).
void sort_scene_graph_priority(void *d, const lift_string *id, void *root) {
    void *lv = get_listeners(d, id);
    if (lv == nullptr) {
        return;
    }
    ListenerVec *sg = scene_graph_listeners(lv);
    if (sg == nullptr) {
        return;
    }
    at<int>(d, 0x128) = 0;
    g_node_priority_map.clear();
    visit_target(d, root, true);
    std::stable_sort(sg->begin(), sg->end(), [](unsigned char *a, unsigned char *b) {
        return g_node_priority_map[associated_node(a)] > g_node_priority_map[associated_node(b)];
    });
}

// EventDispatcher::sortEventListenersOfFixedPriority (0x7442a0).
void sort_fixed_priority(void *d, const lift_string *id) {
    void *lv = get_listeners(d, id);
    if (lv == nullptr) {
        return;
    }
    ListenerVec *fx = fixed_listeners(lv);
    if (fx == nullptr) {
        return;
    }
    std::stable_sort(fx->begin(), fx->end(),
                     [](unsigned char *a, unsigned char *b) { return fixed_priority(a) < fixed_priority(b); });
    long index = 0;
    for (unsigned char *l : *fx) {
        if (fixed_priority(l) >= 0) {
            break;
        }
        ++index;
    }
    gt0_index(lv) = index;
}

// EventDispatcher::sortEventListeners (0x7439e4).
void sort_event_listeners(void *d, const lift_string *id) {
    StrEntry *dirty = str_find(dirty_flag_map(d), id);
    if (dirty == nullptr) {
        return;
    }
    auto &flag = *reinterpret_cast<unsigned int *>(&dirty->value);
    const unsigned int value = flag;
    if (value == kDirtyNone) {
        return;
    }
    flag = kDirtyNone;
    if ((value & kDirtyFixedPriority) != 0) {
        sort_fixed_priority(d, id);
    }
    if ((value & kDirtySceneGraphPriority) != 0) {
        if (void *root = running_scene()) {
            sort_scene_graph_priority(d, id, root);
        } else {
            flag = kDirtySceneGraphPriority;
        }
    }
}

// EventDispatcher::updateDirtyFlagForSceneGraph (0x743310).
void update_dirty_flag_for_scene_graph(void *d) {
    PtrSet *set = dirty_nodes(d);
    if (set->size == 0) {
        return;
    }
    for (PtrSetNode *n = set->begin_node; n != set_end(set); n = set_next(n)) {
        if (ListenerVec *listeners = node_listeners(d, n->key)) {
            for (unsigned char *l : *listeners) {
                set_dirty(d, listener_id(l), kDirtySceneGraphPriority);
            }
        }
    }
    ptr_set_clear(set);
}

// ---- dispatch -----------------------------------------------------------------------------------------------------

bool event_stopped(unsigned char *event) { return event[0x10] != 0; }
void set_current_target(unsigned char *event, void *node) { at<void *>(event, 0x18) = node; }

bool listener_active(unsigned char *l) { return listener_enabled(l) && !listener_paused(l) && listener_registered(l); }

// EventDispatcher::dispatchEventToListeners (0x742b94).
template <typename F>
void dispatch_event_to_listeners(void *lv, F &&on_event) {
    bool stop = false;
    ListenerVec *fx = fixed_listeners(lv);
    ListenerVec *sg = scene_graph_listeners(lv);
    long i = 0;
    if (fx != nullptr && !fx->empty()) {
        for (; i < gt0_index(lv); ++i) {
            unsigned char *l = (*fx)[static_cast<std::size_t>(i)];
            if (listener_active(l) && on_event(l)) {
                stop = true;
                break;
            }
        }
    }
    if (sg != nullptr && !stop) {
        for (std::size_t k = 0; k < sg->size(); ++k) {
            unsigned char *l = (*sg)[k];
            if (listener_active(l) && on_event(l)) {
                stop = true;
                break;
            }
        }
    }
    if (fx != nullptr && !stop) {
        const long size = static_cast<long>(fx->size());
        for (; i < size; ++i) {
            unsigned char *l = (*fx)[static_cast<std::size_t>(i)];
            if (listener_active(l) && on_event(l)) {
                break;
            }
        }
    }
}

// EventDispatcher::dispatchTouchEventToListeners (0x742d5c): scene-graph listeners are offered the event once per
// visible camera, deepest camera first, when the listener's node is in that camera's mask.
template <typename F>
void dispatch_touch_event_to_listeners(void *lv, F &&on_event) {
    bool stop = false;
    ListenerVec *fx = fixed_listeners(lv);
    ListenerVec *sg = scene_graph_listeners(lv);
    long i = 0;
    if (fx != nullptr && !fx->empty()) {
        for (; i < gt0_index(lv); ++i) {
            unsigned char *l = (*fx)[static_cast<std::size_t>(i)];
            if (listener_active(l) && on_event(l)) {
                stop = true;
                break;
            }
        }
    }
    void *scene = running_scene();
    if (scene != nullptr && sg != nullptr && !stop) {
        ListenerVec scene_listeners;
        for (unsigned char *l : *sg) {
            if (listener_active(l)) {
                scene_listeners.push_back(l);
            }
        }
        const ListenerVec cameras = *reinterpret_cast<ListenerVec *>(lift_fcall(kSceneGetCameras, scene));
        void *&visiting = at<void *>(&LIFT_DATA_AT(kVisitingCameraVaddr), 0);
        for (auto rit = cameras.rbegin(); rit != cameras.rend(); ++rit) {
            unsigned char *camera = *rit;
            if ((vcall<unsigned long>(camera, 0x168) & 1) == 0) {  // isVisible()
                continue;
            }
            visiting = camera;
            const unsigned short camera_flag = at<unsigned short>(camera, 0x3f2);
            for (unsigned char *l : scene_listeners) {
                void *node = associated_node(l);
                if (node == nullptr || (at<unsigned short>(node, 0x1fa) & camera_flag) == 0) {
                    continue;
                }
                if (on_event(l)) {
                    stop = true;
                    break;
                }
            }
            if (stop) {
                break;
            }
        }
        visiting = nullptr;
    }
    if (fx != nullptr && !stop) {
        const long size = static_cast<long>(fx->size());
        for (; i < size; ++i) {
            unsigned char *l = (*fx)[static_cast<std::size_t>(i)];
            if (listener_active(l) && on_event(l)) {
                break;
            }
        }
    }
}

// __getListenerID (inlined helper 0x743848).
void listener_id_for_event(unsigned char *event, lift_string *out) {
    std::memset(out, 0, sizeof *out);
    const char *name = "";
    switch (at<int>(event, 0xc)) {
        case kEventAcceleration: name = kIdAcceleration; break;
        case kEventCustom:
            lift_tree_copy_key(out, reinterpret_cast<const lift_string *>(event + 0x28));
            return;
        case kEventKeyboard: name = kIdKeyboard; break;
        case kEventMouse: name = kIdMouse; break;
        case kEventFocus: name = kIdFocus; break;
        case kEventGameController: name = kIdController; break;
        default: break;
    }
    lift_string_lift_string(out, name);
}

// EventDispatcher::dispatchTouchEvent (0x7434e4).
void dispatch_touch_event(void *d, unsigned char *event) {
    IdString one_id(kIdTouchOneByOne);
    IdString all_id(kIdTouchAllAtOnce);
    sort_event_listeners(d, &one_id.s);
    sort_event_listeners(d, &all_id.s);
    void *one_by_one = get_listeners(d, &one_id.s);
    void *all_at_once = get_listeners(d, &all_id.s);
    if (one_by_one == nullptr && all_at_once == nullptr) {
        return;
    }
    const bool needs_mutable_set = one_by_one != nullptr && all_at_once != nullptr;
    const ListenerVec &original = *vec_at(event, 0x28);
    ListenerVec mutable_touches(original.begin(), original.end());

    if (one_by_one != nullptr) {
        std::size_t mutable_index = 0;
        for (std::size_t ti = 0; ti < original.size(); ++ti) {
            unsigned char *touch = original[ti];
            bool swallowed = false;
            auto on_touch_event = [&](unsigned char *l) -> bool {
                if (!listener_registered(l)) {
                    return false;
                }
                set_current_target(event, associated_node(l));
                bool claimed = false;
                ListenerVec *claimed_touches = vec_at(l, 0x140);
                const int code = at<int>(event, 0x20);
                if (code == kTouchBegan) {
                    if (!function_empty(l + 0x80)) {
                        claimed = (function_call(l + 0x80, touch, event) & 1) != 0;
                        if (claimed && listener_registered(l)) {
                            claimed_touches->push_back(touch);
                        }
                    }
                } else if (!claimed_touches->empty()) {
                    auto removed = std::find(claimed_touches->begin(), claimed_touches->end(), touch);
                    if (removed != claimed_touches->end()) {
                        claimed = true;
                        const std::size_t removed_index = static_cast<std::size_t>(removed - claimed_touches->begin());
                        switch (code) {
                            case kTouchMoved:
                                if (!function_empty(l + 0xb0)) {
                                    function_call(l + 0xb0, touch, event);
                                }
                                break;
                            case kTouchEnded:
                                if (!function_empty(l + 0xe0)) {
                                    function_call(l + 0xe0, touch, event);
                                }
                                if (listener_registered(l)) {
                                    claimed_touches->erase(claimed_touches->begin() +
                                                           static_cast<long>(removed_index));
                                }
                                break;
                            case kTouchCancelled:
                                if (!function_empty(l + 0x110)) {
                                    function_call(l + 0x110, touch, event);
                                }
                                if (listener_registered(l)) {
                                    claimed_touches->erase(claimed_touches->begin() +
                                                           static_cast<long>(removed_index));
                                }
                                break;
                            default:
                                break;
                        }
                    }
                }
                if (event_stopped(event)) {
                    update_listeners(d, event);
                    return true;
                }
                if (claimed && listener_registered(l) && l[0x158] != 0) {
                    if (needs_mutable_set) {
                        mutable_touches.erase(mutable_touches.begin() + static_cast<long>(mutable_index));
                        swallowed = true;
                    }
                    return true;
                }
                return false;
            };
            dispatch_touch_event_to_listeners(one_by_one, on_touch_event);
            if (event_stopped(event)) {
                return;
            }
            if (!swallowed) {
                ++mutable_index;
            }
        }
    }

    if (all_at_once != nullptr && !mutable_touches.empty()) {
        auto on_touches_event = [&](unsigned char *l) -> bool {
            if (!listener_registered(l)) {
                return false;
            }
            set_current_target(event, associated_node(l));
            unsigned long fn_off = 0;
            switch (at<int>(event, 0x20)) {
                case kTouchBegan: fn_off = 0x80; break;
                case kTouchMoved: fn_off = 0xb0; break;
                case kTouchEnded: fn_off = 0xe0; break;
                case kTouchCancelled: fn_off = 0x110; break;
                default: break;
            }
            if (fn_off != 0 && !function_empty(l + fn_off)) {
                // std::function<void(const std::vector<Touch*>&, Event*)>: the vector is passed by reference.
                void *touches_ref = &mutable_touches;
                void *impl = at<void *>(l + fn_off, 0x20);
                const unsigned long vptr = *static_cast<unsigned long *>(impl);
                unsigned char *ev = event;
                lift_icall(reinterpret_cast<void *>(vptr + 0x30), impl, touches_ref, &ev);
            }
            if (event_stopped(event)) {
                update_listeners(d, event);
                return true;
            }
            return false;
        };
        dispatch_touch_event_to_listeners(all_at_once, on_touches_event);
        if (event_stopped(event)) {
            return;
        }
    }
    update_listeners(d, event);
}

// EventDispatcher::cleanToRemovedListeners (0x744048).
void clean_to_removed_listeners(void *d) {
    ListenerVec *to_removed = vec_at(d, 0xf0);
    for (unsigned char *l : *to_removed) {
        StrEntry *entry = str_find(listener_map(d), listener_id(l));
        if (entry == nullptr) {
            release_listener(d, l);
            continue;
        }
        bool found = false;
        void *lv = reinterpret_cast<void *>(entry->value);
        ListenerVec *sg = scene_graph_listeners(lv);
        ListenerVec *fx = fixed_listeners(lv);
        if (sg != nullptr) {
            auto it = std::find(sg->begin(), sg->end(), l);
            if (it != sg->end()) {
                found = true;
                release_listener(d, l);
                sg->erase(it);
            }
        }
        if (fx != nullptr) {
            auto it = std::find(fx->begin(), fx->end(), l);
            if (it != fx->end()) {
                found = true;
                release_listener(d, l);
                fx->erase(it);
            }
        }
        if (found) {
            if (sg != nullptr && sg->empty()) {
                clear_scene_graph_listeners(lv);
            }
            if (fx != nullptr && fx->empty()) {
                clear_fixed_listeners(lv);
            }
        } else {
            release(l);
        }
    }
    to_removed->clear();
}

// EventDispatcher::updateListeners (0x743acc).
void update_listeners(void *d, unsigned char *event) {
    if (in_dispatch(d) > 1) {
        return;
    }
    auto on_update = [d](const lift_string *id) {
        StrEntry *entry = str_find(listener_map(d), id);
        if (entry == nullptr) {
            return;
        }
        void *lv = reinterpret_cast<void *>(entry->value);
        ListenerVec *fx = fixed_listeners(lv);
        ListenerVec *sg = scene_graph_listeners(lv);
        auto sweep = [d](ListenerVec *listeners) {
            ListenerVec *to_removed = vec_at(d, 0xf0);
            for (auto it = listeners->begin(); it != listeners->end();) {
                unsigned char *l = *it;
                if (!listener_registered(l)) {
                    it = listeners->erase(it);
                    auto match = std::find(to_removed->begin(), to_removed->end(), l);
                    if (match != to_removed->end()) {
                        to_removed->erase(match);
                    }
                    release(l);
                } else {
                    ++it;
                }
            }
        };
        if (sg != nullptr) {
            sweep(sg);
        }
        if (fx != nullptr) {
            sweep(fx);
        }
        if (sg != nullptr && sg->empty()) {
            clear_scene_graph_listeners(lv);
        }
        if (fx != nullptr && fx->empty()) {
            clear_fixed_listeners(lv);
        }
    };
    if (at<int>(event, 0xc) == kEventTouch) {
        IdString one_id(kIdTouchOneByOne);
        IdString all_id(kIdTouchAllAtOnce);
        on_update(&one_id.s);
        on_update(&all_id.s);
    } else {
        lift_string id;
        listener_id_for_event(event, &id);
        on_update(&id);
        lift_tree_free_key(&id);
    }

    ndk_umap::Table *map = listener_map(d);
    for (ndk_umap::Link *p = map->first; p != nullptr;) {
        auto *entry = reinterpret_cast<StrEntry *>(p);
        ndk_umap::Link *next = p->next;
        void *lv = reinterpret_cast<void *>(entry->value);
        if (listener_vector_empty(lv)) {
            str_erase_key(dirty_flag_map(d), &entry->key);
            delete_listener_vector(lv);
            str_erase(map, entry);
        }
        p = next;
    }

    ListenerVec *to_added = vec_at(d, 0xd8);
    if (!to_added->empty()) {
        const ListenerVec pending = *to_added;
        for (unsigned char *l : pending) {
            force_add_event_listener(d, l);
        }
        to_added->clear();
    }
    if (!vec_at(d, 0xf0)->empty()) {
        clean_to_removed_listeners(d);
    }
}

// EventDispatcher::dispatchEvent (0x743154).
void dispatch_event(void *d, unsigned char *event) {
    if (at<unsigned char>(d, 0x124) == 0) {
        return;
    }
    update_dirty_flag_for_scene_graph(d);
    ++in_dispatch(d);
    if (at<int>(event, 0xc) == kEventTouch) {
        dispatch_touch_event(d, event);
        --in_dispatch(d);
        return;
    }
    lift_string id;
    listener_id_for_event(event, &id);
    sort_event_listeners(d, &id);
    if (void *lv = get_listeners(d, &id)) {
        auto on_event = [event](unsigned char *l) -> bool {
            set_current_target(event, associated_node(l));
            function_call(l + 0x10, event);  // listener->_onEvent(event)
            return event_stopped(event);
        };
        if (at<int>(event, 0xc) == kEventMouse) {
            dispatch_touch_event_to_listeners(lv, on_event);
        } else {
            dispatch_event_to_listeners(lv, on_event);
        }
    }
    update_listeners(d, event);
    lift_tree_free_key(&id);
    --in_dispatch(d);
}

// EventDispatcher::dispatchCustomEvent (0x743d1c).
void dispatch_custom_event(void *d, const lift_string *name, void *user_data) {
    alignas(16) unsigned char ev[0x40] = {};
    lift_fcall(kEventCustomCtor, ev, name);
    at<void *>(ev, 0x20) = user_data;
    dispatch_event(d, ev);
    lift_tree_free_key(reinterpret_cast<lift_string *>(ev + 0x28));
    lift_fcall(kEventDtor, ev);
}

// EventDispatcher::setEnabled (0x744888) is lifted; isEnabled is inline.

}  // namespace

// C-linkage entry points other lifted code links against by name.
void cocos2d_EventDispatcher_forceAddEventListener(EventDispatcher *self, EventListener *listener) {
    force_add_event_listener(self, reinterpret_cast<unsigned char *>(listener));
}

void cocos2d_EventDispatcher_setDirtyForNode(EventDispatcher *self, Node *node) { set_dirty_for_node(self, node); }

void cocos2d_EventDispatcher_setDirty(EventDispatcher *self, void *listenerID, unsigned int flag) {
    set_dirty(self, static_cast<const lift_string *>(listenerID), flag);
}

void cocos2d_EventDispatcher_associateNodeAndEventListener(EventDispatcher *self, Node *node, EventListener *listener) {
    associate_node(self, node, reinterpret_cast<unsigned char *>(listener));
}

void cocos2d_EventDispatcher_removeEventListener(void *self, void *listener) {
    remove_event_listener(self, static_cast<unsigned char *>(listener));
}

void cocos2d_EventDispatcher_removeEventListenersForTarget(void *self, void *node, bool recurse) {
    remove_event_listeners_for_target(self, node, recurse);
}

// The lifted PLT thunk (generated/0x3cab90.c) calls this C label; engine_stubs.h's template of the same C++ name
// forwards through the function table instead, hence the different C++ identifier.
extern "C" void lift_event_dispatcher_dispatch_event_label(EventDispatcher *self, Event *event)
    LIFT_C_LABEL("cocos2d_EventDispatcher_dispatchEvent");
extern "C" void lift_event_dispatcher_dispatch_event_label(EventDispatcher *self, Event *event) {
    dispatch_event(self, reinterpret_cast<unsigned char *>(event));
}

#define REG(name, vaddr, fn) static lift_fn_register name(vaddr, reinterpret_cast<void *>(&fn))
REG(lift_reg_ed_force_add, 0x742480UL, force_add_event_listener);
REG(lift_reg_ed_set_dirty, 0x7426b8UL, set_dirty);
REG(lift_reg_ed_associate, 0x742084UL, associate_node);
REG(lift_reg_ed_dissociate, 0x742218UL, dissociate_node);
REG(lift_reg_ed_set_dirty_for_node, 0x741764UL, set_dirty_for_node);
REG(lift_reg_ed_add, 0x742400UL, add_event_listener);
REG(lift_reg_ed_add_scene, 0x742774UL, add_event_listener_with_scene_graph_priority);
REG(lift_reg_ed_add_fixed, 0x742834UL, add_event_listener_with_fixed_priority);
REG(lift_reg_ed_set_priority, 0x742b00UL, set_priority);
REG(lift_reg_ed_release_listener, 0x742074UL, release_listener);
REG(lift_reg_ed_remove, 0x741db0UL, remove_event_listener);
REG(lift_reg_ed_remove_target, 0x741944UL, remove_event_listeners_for_target);
REG(lift_reg_ed_resume_target, 0x7415c0UL, resume_event_listeners_for_target);
REG(lift_reg_ed_remove_id, 0x744400UL, remove_event_listeners_for_listener_id);
REG(lift_reg_ed_remove_type, 0x74474cUL, remove_event_listeners_for_type);
REG(lift_reg_ed_remove_custom, 0x74476cUL, remove_custom_event_listeners);
REG(lift_reg_ed_get_listeners, 0x743de0UL, get_listeners);
REG(lift_reg_ed_visit_target, 0x740e74UL, visit_target);
REG(lift_reg_ed_sort_sg, 0x744320UL, sort_scene_graph_priority);
REG(lift_reg_ed_sort_fixed, 0x7442a0UL, sort_fixed_priority);
REG(lift_reg_ed_sort, 0x7439e4UL, sort_event_listeners);
REG(lift_reg_ed_update_dirty, 0x743310UL, update_dirty_flag_for_scene_graph);
REG(lift_reg_ed_dispatch_touch, 0x7434e4UL, dispatch_touch_event);
REG(lift_reg_ed_clean_removed, 0x744048UL, clean_to_removed_listeners);
REG(lift_reg_ed_update_listeners, 0x743acc, update_listeners);
REG(lift_reg_ed_dispatch, 0x743154UL, dispatch_event);
REG(lift_reg_ed_dispatch_custom, 0x743d1cUL, dispatch_custom_event);
REG(lift_reg_elv_clear_sg, 0x740214UL, clear_scene_graph_listeners);
REG(lift_reg_elv_clear_fixed, 0x740264UL, clear_fixed_listeners);
#undef REG
