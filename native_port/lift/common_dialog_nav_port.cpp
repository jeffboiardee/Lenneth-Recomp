// Keyboard / controller navigation inside the game's pop-up dialogs (CommonDialog: "Load game from File 2?" Yes / No,
// OK notices). The screen behind a dialog keeps answering isHit, so its buttons (the Load screen's tabs and page
// arrows) were navigable too and focus could leave the dialog, leaving no choice highlighted. lift/pad_nav_port.cpp
// asks common_dialog_nav_button for each button: while a dialog's button is on screen, only dialog buttons are kept.
//
// CommonDialogButtons (ctor ELF 0x3bb618, dtor 0x3bb6f0): +16 / +24 std::vector<BUTTON_INFO> (32 bytes each, +0 the
// button's StInfoSSAE*), filled by addButtonOne(char const* label, int id, float, float, int, bool) (0x3bbbc0;
// CommonDialog::addYesNoButton adds "YES" then "NO"). Live objects are tracked from their constructor to their
// destructor, so a freed dialog's buttons are never matched.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#include "native_port/lift/fn_table.h"

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);
#define LIFT_ARGS                                                                                                   \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, double d0, \
        double d1, double, double, double, double, double, double

lift_x01 call_orig(void *fn, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                   uint64_t a7, double d0 = 0, double d1 = 0) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, 0, 0, 0, 0, 0, 0);
}

void install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end()) {
        std::fprintf(stderr, "common dialog nav: nothing registered at 0x%lx\n", vaddr);
        return;
    }
    *orig = it->second;
    it->second = hook;
}

std::vector<const unsigned char *> g_live;  // CommonDialogButtons objects alive
std::vector<const void *> g_no;             // buttons added with the label "NO"
void *g_orig_ctor = nullptr, *g_orig_dtor = nullptr, *g_orig_add = nullptr;

template <typename T>
T rd(const unsigned char *p, unsigned long off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

// The buttons of a live CommonDialogButtons.
template <class Fn>
void each_button(const unsigned char *d, Fn fn) {
    const auto *b = rd<const unsigned char *>(d, 16);
    const auto *e = rd<const unsigned char *>(d, 24);
    if (b == nullptr || e < b || e - b > 32 * 16) return;
    for (; b < e; b += 32) fn(rd<const void *>(b, 0));
}

lift_x01 hook_ctor(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_ctor, a0, a1, a2, a3, a4, a5, a6, a7);
    g_live.push_back(reinterpret_cast<const unsigned char *>(a0));
    return r;
}

lift_x01 hook_dtor(LIFT_ARGS) {
    const auto *d = reinterpret_cast<const unsigned char *>(a0);
    each_button(d, [](const void *s) { g_no.erase(std::remove(g_no.begin(), g_no.end(), s), g_no.end()); });
    g_live.erase(std::remove(g_live.begin(), g_live.end(), d), g_live.end());
    return call_orig(g_orig_dtor, a0, a1, a2, a3, a4, a5, a6, a7);
}

lift_x01 hook_add(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_add, a0, a1, a2, a3, a4, a5, a6, a7, d0, d1);
    const auto *d = reinterpret_cast<const unsigned char *>(a0);
    const char *label = reinterpret_cast<const char *>(a1);
    const auto *b = rd<const unsigned char *>(d, 16), *e = rd<const unsigned char *>(d, 24);
    if (label != nullptr && std::strcmp(label, "NO") == 0 && b != nullptr && e > b) g_no.push_back(rd<const void *>(e - 32, 0));
    return r;
}

}  // namespace

void common_dialog_nav_install() {
    static bool done = false;
    if (done) return;
    done = true;
    install(0x3bb618UL, &g_orig_ctor, reinterpret_cast<void *>(&hook_ctor));  // CommonDialogButtons::CommonDialogButtons
    install(0x3bb6f0UL, &g_orig_dtor, reinterpret_cast<void *>(&hook_dtor));  // CommonDialogButtons::~CommonDialogButtons
    install(0x3bbbc0UL, &g_orig_add, reinterpret_cast<void *>(&hook_add));    // CommonDialogButtons::addButtonOne
}

// Whether ssae is a button of a dialog that is alive; *no: it is the dialog's "NO" button.
bool common_dialog_nav_button(const void *ssae, bool *no) {
    if (ssae == nullptr) return false;
    bool found = false;
    for (const unsigned char *d : g_live) {
        each_button(d, [&](const void *s) { found = found || s == ssae; });
        if (found) break;
    }
    if (found && no != nullptr) *no = std::find(g_no.begin(), g_no.end(), ssae) != g_no.end();
    return found;
}
