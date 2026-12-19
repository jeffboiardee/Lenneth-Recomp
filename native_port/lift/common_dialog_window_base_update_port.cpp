#include <cmath>

#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of CommonDialogWindowBase::update() (vaddr 0x3b9c98), translated from the disassembly. Ghidra merged
// two adjacent virtual calls that pass floats in SIMD registers, so the generated body could not be used.
//
// Layout of this: +0x00 state (0 idle, 1 opening, 2 opened, 3 open, 4 closing, 5 closed), +0x08 -> parts holder
// (+0 the nine-slice PARTS_DATA array, +8 the inner part), +0x20/+0x24 centre x/y, +0x28 opening ratio,
// +0x2c current height, +0x30 width, +0x34 target height, +0x38 start height, +0x3c frame count,
// +0x40 frame counter, +0x48 layout enabled, +0x49 closed flag.
// PARTS_DATA is 0x20 bytes: +0x00 Sprite*, +0x18 a visible flag.
// Callers in other generated files call this by its decompiled symbol name, so it keeps external linkage.

namespace {

template <class T> T &at(unsigned char *base, unsigned long off) { return *reinterpret_cast<T *>(base + off); }

void *vslot(void *obj, unsigned long off) { return reinterpret_cast<unsigned char *>(*reinterpret_cast<void **>(obj)) + off; }


constexpr unsigned long kScissorSetPosition = 0x3b6888UL;
constexpr unsigned long kScissorSetSize = 0x3b6894UL;

// Node virtuals used below (cocos2d-x 3.x vtable offsets in this binary).
// getPositionX/Y (+0xd0/+0xe0) are not overridden by Sprite. The host port of Node::getPositionX/Y
// (node_position3d_port.cpp) returns the float bits in x0 for generated callers, so read Node::_position
// (+0x38/+0x3c) directly instead of calling through the vtable.
float pos_x(void *n) { return at<float>(static_cast<unsigned char *>(n), 0x38); }
float pos_y(void *n) { return at<float>(static_cast<unsigned char *>(n), 0x3c); }
float scale_y(void *n) { return lift_icall_r<float>(vslot(n, 0x68), n); }           // float getter at +0x68
const float *content_size(void *n) { return reinterpret_cast<const float *>(lift_icall(vslot(n, 0x158), n)); }
void set_opacity(void *n, int a) { lift_icall(vslot(n, 0x480), n, static_cast<unsigned long>(static_cast<unsigned int>(a) & 0xff)); }
void set_position(void *n, float x, float y) {
    alignas(8) float v[2] = {x, y};
    lift_icall(vslot(n, 0x98), n, v);
}
void set_scale(void *n, float x, float y) { lift_icall(vslot(n, 0x90), n, x, y); }
void set_texture_rect(void *n, float w, float h) {
    alignas(8) float r[4] = {0.0f, 0.0f, w, h};
    lift_icall(vslot(n, 0x540), n, r);
}
void set_anchor_top_left(void *n) {
    // GOT 0xac52e0 -> cocos2d::Vec2::ANCHOR_TOP_LEFT
    lift_icall(vslot(n, 0x138), n, reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(0xac52e0), 0, 8)));
}

unsigned char *holder_of(unsigned char *b) { return at<unsigned char *>(b, 8); }
void *part_sprite(unsigned char *parts, unsigned long off) { return at<void *>(parts, off); }
int window_alpha(unsigned char *b) { return at<int>(holder_of(b), 0x24); }
// |cy - (cy + h/2)|: half the current window height, computed as the original does.
float half_span(unsigned char *b) {
    const float cy = at<float>(b, 0x24);
    return std::fabs(cy - (cy + at<float>(b, 0x2c) * 0.5f));
}

// CommonDialogWindowBase::windowUpdateCorner(PARTS_DATA*, int kind, int alpha, int x, int y), vaddr 0x3ba104.
void window_update_corner(unsigned char *b, unsigned char *part, int kind, int alpha, int x, int y) {
    unsigned char *parts = at<unsigned char *>(holder_of(b), 0);
    void *s = at<void *>(part, 0);
    set_opacity(s, alpha);
    const float fx = static_cast<float>(x);
    const float fy = static_cast<float>(y);
    const float cy = at<float>(b, 0x24);
    if (kind == 2 || kind == 3) {
        const float d = std::fabs(cy - fy);
        const float h = content_size(s)[1];
        void *ref = part_sprite(parts, kind == 2 ? 0x40 : 0x60);
        if (d < h) {
            set_scale(s, 1.0f, d / h);
            set_position(s, kind == 2 ? fx : fx - content_size(ref)[0], cy);
        } else {
            set_scale(s, 1.0f, 1.0f);
            const float px = kind == 2 ? fx : fx - content_size(ref)[0];
            set_position(s, px, content_size(ref)[1] + fy);
        }
        return;
    }
    if (kind == 1) {
        set_position(s, fx - content_size(part_sprite(parts, 0x20))[0], fy);
    } else {
        set_position(s, fx, fy);
    }
    const float d = std::fabs(cy - fy);
    const float h = content_size(s)[1];
    set_scale(s, 1.0f, d < h ? d / h : 1.0f);
}

// CommonDialogWindowBase::windowUpdate4Line(PARTS_DATA*, int kind), vaddr 0x3ba418. Kinds 4/5 are the top and
// bottom edges (stretched horizontally between the corners), 6/7 the right and left edges (stretched vertically).
void window_update_4line(unsigned char *b, unsigned char *part, int kind) {
    unsigned char *parts = at<unsigned char *>(holder_of(b), 0);
    void *s = at<void *>(part, 0);
    const float tex_w = at<float>(part, 0x10);
    const float tex_h = at<float>(part, 0x14);
    void *p0 = part_sprite(parts, 0x00);
    void *p1 = part_sprite(parts, 0x20);
    void *p2 = part_sprite(parts, 0x40);
    void *p3 = part_sprite(parts, 0x60);
    switch (kind) {
    case 4:
    case 5: {
        void *left = kind == 4 ? p0 : p2;
        void *right = kind == 4 ? p1 : p3;
        const float w0 = content_size(p0)[0];
        const float lx = pos_x(left);
        const float ly = pos_y(left);
        const float len = (pos_x(right) - pos_x(left)) - w0;
        const float d = half_span(b);
        const float h = content_size(left)[1];
        set_opacity(s, window_alpha(b));
        if (d < h) {
            if (kind == 4) {
                set_position(s, w0 + lx, ly);
                set_scale(s, len / tex_w, (d + 0.5f) / h);
            } else {
                set_position(s, w0 + lx, at<float>(b, 0x24) - 0.5f);
                set_scale(s, len / tex_w, d / h);
            }
        } else {
            set_position(s, w0 + lx, ly);
            set_scale(s, len / tex_w, 1.0f);
        }
        break;
    }
    case 6:
    case 7: {
        void *top = kind == 6 ? p1 : p0;
        void *bottom = kind == 6 ? p3 : p2;
        const float w = content_size(top)[0];
        const float x = pos_x(top);
        const float y = pos_y(top);
        const float span = pos_y(top) - pos_y(bottom);
        const float d = half_span(b);
        if (d < content_size(kind == 6 ? p1 : p2)[1]) {
            set_opacity(s, 0);
        } else {
            set_opacity(s, window_alpha(b));
            float v = span - w;
            if (v < 0.0f) {
                v = 1.0f;
            }
            set_scale(s, 1.0f, v / tex_h);
            set_position(s, x, y - w);
        }
        break;
    }
    default:
        break;
    }
    set_anchor_top_left(s);
}

// CommonDialogWindowBase::windowUpdateInner(), vaddr 0x3ba978: the window fill, the scissor rectangle and, when
// +0x198 is set, a translucent overlay sprite.
void window_update_inner(unsigned char *b) {
    unsigned char *holder = holder_of(b);
    unsigned char *parts = at<unsigned char *>(holder, 0);
    unsigned char *inner_part = at<unsigned char *>(holder, 8);
    void *inner = at<void *>(inner_part, 0);
    void *p0 = part_sprite(parts, 0x00);
    void *p1 = part_sprite(parts, 0x20);
    void *p2 = part_sprite(parts, 0x40);
    void *p3 = part_sprite(parts, 0x60);
    const bool mode = at<int>(b, 0x198) != 0;

    float w0 = content_size(p0)[0];
    const float h0 = content_size(p0)[1];
    const float x0 = pos_x(p0);
    const float y0 = pos_y(p0);
    const float span_x = pos_x(p3) - pos_x(p2);
    const float span_y = pos_y(p1) - pos_y(p3);
    float top, width, height;
    if (mode) {
        top = y0 - 5.0f;
        width = (w0 - 10.0f) + span_x;
        height = (h0 - 10.0f) + span_y;
        w0 = 5.0f;
    } else {
        top = y0 - h0;
        width = span_x - w0;
        height = span_y - h0;
    }
    const float left = x0 + w0;
    const float d = half_span(b);
    if (d < content_size(p0)[1]) {
        if (!mode) {
            set_opacity(inner, 0);
        } else {
            set_opacity(inner, window_alpha(b));
            height += 1.0f;
            set_texture_rect(inner, width, height * scale_y(p1));
            set_position(inner, left, top + 1.0f);
        }
    } else {
        const int alpha = window_alpha(b);
        set_opacity(inner, mode ? alpha : static_cast<int>(static_cast<float>(alpha) * 0.85f));
        set_texture_rect(inner, width, height);
        set_position(inner, left, top);
    }

    const float ax = pos_x(p0);
    const float ay = pos_y(p0);
    float sw = pos_x(p1) - pos_x(p0);
    float sh = pos_y(p1) - pos_y(p3);
    sw += content_size(p0)[0];
    sh += content_size(p0)[1] * scale_y(p0);
    const float sx = ax + 5.0f;
    const float sy = ay - 5.0f;
    sh -= 10.0f;
    sw -= 10.0f;
    void *scissor = at<void *>(holder, 0x10);
    lift_fcall(kScissorSetPosition, scissor, sx, sy);
    lift_fcall(kScissorSetSize, scissor, sw, sh);
    if (mode) {
        void *overlay = at<void *>(inner_part, 8);
        set_texture_rect(overlay, sw, sh);
        set_position(overlay, sx, sy);
        set_anchor_top_left(overlay);
        set_opacity(overlay, static_cast<int>(static_cast<float>(window_alpha(b)) / 255.0f * 96.0f));
    }
}

void hide_part(unsigned char *part) {
    part[0x18] = 0;
    void *sprite = at<void *>(part, 0);
    lift_icall(vslot(sprite, 0x160), sprite, 0UL);  // setVisible(false)
}

void layout(unsigned char *b) {
    unsigned char *parts = at<unsigned char *>(at<unsigned char *>(b, 8), 0);
    const float cx = at<float>(b, 0x20);
    const float cy = at<float>(b, 0x24);
    const float h = at<float>(b, 0x2c);
    const float w = at<float>(b, 0x30);

    // Part 0 sits at the top-left edge and is squashed vertically while the window is shorter than it.
    void *const first = at<void *>(parts, 0);
    const int ix = static_cast<int>(cx - w * 0.5f);
    const int iy = static_cast<int>(cy + h * 0.5f);
    lift_icall(vslot(first, 0x480), first, 255UL);  // setOpacity
    alignas(8) float pos[2] = {static_cast<float>(ix), static_cast<float>(iy)};
    lift_icall(vslot(first, 0x98), first, pos);  // setPosition(const Vec2&)
    const float span = std::fabs(cy - pos[1]);
    const auto *size = reinterpret_cast<const float *>(lift_icall(vslot(first, 0x158), first));  // getContentSize
    const float sy = span < size[1] ? span / size[1] : 1.0f;
    lift_icall(vslot(first, 0x90), first, 1.0f, sy);  // setScale(x, y)

    window_update_corner(b, parts + 0x20, 1, 255, static_cast<int>(cx + w * 0.5f), static_cast<int>(cy + h * 0.5f));
    window_update_corner(b, parts + 0x40, 2, 255, static_cast<int>(cx - w * 0.5f), static_cast<int>(cy - h * 0.5f));
    window_update_corner(b, parts + 0x60, 3, 255, static_cast<int>(cx + w * 0.5f), static_cast<int>(cy - h * 0.5f));
    window_update_4line(b, parts + 0x80, 4);
    window_update_4line(b, parts + 0xa0, 5);
    window_update_4line(b, parts + 0xc0, 6);
    window_update_4line(b, parts + 0xe0, 7);
    window_update_inner(b);
}

}  // namespace

unsigned long CommonDialogWindowBase_update(CommonDialogWindowBase *self) {
    unsigned char *b = reinterpret_cast<unsigned char *>(self);
    int state = at<int>(b, 0);

    switch (state) {
    case 1:
    case 4: {
        const int frames = at<int>(b, 0x3c);
        const int frame = at<int>(b, 0x40) + 1;
        float t = static_cast<float>(frame) / static_cast<float>(frames);
        if (state == 4) {
            t = 1.0f - t;
        }
        const float target = at<float>(b, 0x34);
        const float start = at<float>(b, 0x38);
        at<int>(b, 0x40) = frame;
        at<float>(b, 0x28) = at<float>(b, 0x30) * t;
        at<float>(b, 0x2c) = start + t * (target - start);
        if (frame >= frames) {
            at<int>(b, 0x40) = 0;
            if (state == 1) {
                at<float>(b, 0x28) = at<float>(b, 0x30);
                at<float>(b, 0x2c) = target;
                state = 2;
                at<int>(b, 0) = state;
            } else {
                at<float>(b, 0x28) = 1.0f;
                at<float>(b, 0x2c) = 1.0f;
                at<int>(b, 0) = 5;
                return 5;
            }
        }
        break;
    }
    case 2:
        state = 3;
        at<int>(b, 0) = state;
        break;
    case 3:
        break;
    case 5: {
        at<int>(b, 0) = 0;
        b[0x49] = 1;
        unsigned char *holder = at<unsigned char *>(b, 8);
        unsigned char *parts = at<unsigned char *>(holder, 0);
        for (unsigned long off = 0; off <= 0xe0; off += 0x20) {
            hide_part(parts + off);
        }
        hide_part(at<unsigned char *>(holder, 8));
        return static_cast<unsigned int>(at<int>(b, 0));
    }
    default:
        return static_cast<unsigned int>(state);
    }

    if (b[0x48] != 0) {
        layout(b);
        state = at<int>(b, 0);
    }
    return static_cast<unsigned int>(state);
}

static lift_fn_register lift_reg_common_dialog_window_base_update(
    0x3b9c98UL, (void *)static_cast<unsigned long (*)(CommonDialogWindowBase *)>(&CommonDialogWindowBase_update));

namespace {
void corner_entry(void *self, void *part, int kind, int alpha, int x, int y) {
    window_update_corner(static_cast<unsigned char *>(self), static_cast<unsigned char *>(part), kind, alpha, x, y);
}
void line_entry(void *self, void *part, int kind) {
    window_update_4line(static_cast<unsigned char *>(self), static_cast<unsigned char *>(part), kind);
}
void inner_entry(void *self) { window_update_inner(static_cast<unsigned char *>(self)); }
}  // namespace
static lift_fn_register lift_reg_cdwb_corner(0x3ba104UL, reinterpret_cast<void *>(&corner_entry));
static lift_fn_register lift_reg_cdwb_4line(0x3ba418UL, reinterpret_cast<void *>(&line_entry));
static lift_fn_register lift_reg_cdwb_inner(0x3ba978UL, reinterpret_cast<void *>(&inner_entry));
