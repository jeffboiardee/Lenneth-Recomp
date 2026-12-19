#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of LiteDrawScreenFill::draw (ELF 0x3aa100), LiteDraw::drawFill (0x3a96c4), DrawNode::setBlendFunc
// (0x6f009c), DrawNode::drawPolygon (0x6ef644), and DrawNode::drawSolidPoly (0x6efba8). drawFill fills the node's
// content size with a 0xRRGGBBAA color and skips the draw when alpha is zero. drawPolygon's border outline pass is
// not ported and aborts; drawSolidPoly never requests it.

namespace {

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*field<std::uint64_t>(obj, 0) + off);
}

// The parent Node used for the fill node: the pointer at 0xac4868, its second element.
void *game_layer_1() {
    void **gameLayers = reinterpret_cast<void **>(lift_load(&LIFT_DATA_AT(0xac4868), 0, 8));
    return gameLayers[1];
}

// DrawNode::setBlendFunc(BlendFunc const&): copies the 8-byte blend pair into the node.
void draw_node_set_blend_func(void *self, const void *blend) {
    *field<std::uint64_t>(self, 0x320) = *static_cast<const std::uint64_t *>(blend);
}

// V2F_C4B_T2F: the 20-byte vertex stored in the DrawNode buffer at +0x2e0.
struct V2F_C4B_T2F {
    float x;
    float y;
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
    std::uint8_t a;
    float u;
    float v;
};

// Color4B(Color4F): truncates each channel of c * 255 toward zero.
std::uint8_t to_byte(float c) {
    return static_cast<std::uint8_t>(static_cast<int>(c * 255.0f));
}

// DrawNode::drawPolygon(Vec2 const*, int, Color4F const&, float, Color4F const&): appends a triangle fan
// (v0, v[k+1], v[k+2]) of the fill color to the node's vertex buffer, growing it as cocos2d does.
void draw_node_draw_polygon(void *self, const float *verts, int count, const float *fill, float borderWidth,
                            const float *border) {
    if (border[3] > 0.0f && borderWidth > 0.0f) {
        std::fprintf(stderr, "lift: DrawNode::drawPolygon border outline pass is not ported\n");
        std::abort();
    }
    if (count < 3) {
        return;
    }

    const int vertexCount = 3 * (count - 2);
    int &bufferCount = *field<int>(self, 0x2dc);
    int &bufferCapacity = *field<int>(self, 0x2d8);
    if (bufferCount + vertexCount > bufferCapacity) {
        const int grow = bufferCapacity > vertexCount ? bufferCapacity : vertexCount;
        const int newCapacity = bufferCapacity + grow;
        *field<void *>(self, 0x2e0) = std::realloc(*field<void *>(self, 0x2e0),
                                                   static_cast<std::size_t>(newCapacity) * sizeof(V2F_C4B_T2F));
        bufferCapacity = newCapacity;
    }

    auto *out = static_cast<V2F_C4B_T2F *>(*field<void *>(self, 0x2e0)) + bufferCount;
    const std::uint8_t r = to_byte(fill[0]);
    const std::uint8_t g = to_byte(fill[1]);
    const std::uint8_t b = to_byte(fill[2]);
    const std::uint8_t a = to_byte(fill[3]);
    for (int k = 0; k < count - 2; ++k) {
        const float *tri[3] = {verts, verts + 2 * (k + 1), verts + 2 * (k + 2)};
        for (int j = 0; j < 3; ++j) {
            out[j] = V2F_C4B_T2F{tri[j][0], tri[j][1], r, g, b, a, 0.0f, 0.0f};
        }
        out += 3;
    }

    bufferCount += vertexCount;
    *field<bool>(self, 0x420) = true;
}

// DrawNode::drawSolidPoly(Vec2 const*, unsigned, Color4F const&): forwards to drawPolygon with a zero outline color.
void draw_node_draw_solid_poly(void *self, const float *verts, unsigned int count, const float *color) {
    const float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    draw_node_draw_polygon(self, verts, static_cast<int>(count), color, 0.0f, zero);
}

// Node::getContentSize() const (vtable slot 0x158 on the node): returns a reference to the Size stored at +0x68.
long node_get_content_size(void *self) {
    return reinterpret_cast<long>(static_cast<unsigned char *>(self) + 0x68);
}

// LiteDraw::drawFill(unsigned): fills the rectangle of the node's content size with the 0xRRGGBBAA color.
void lite_draw_fill(void *self, unsigned int color) {
    void *node = *field<void *>(self, 0);
    void *content = reinterpret_cast<void *>(lift_icall(vtable_slot(node, 0x250), node));
    const float *size = reinterpret_cast<const float *>(lift_icall(vtable_slot(content, 0x158), content));
    const float w = size[0];
    const float h = size[1];

    if ((color & 0xff) != 0) {
        const float rgba[4] = {
            static_cast<float>(color >> 24) / 255.0f,
            static_cast<float>((color >> 16) & 0xff) / 255.0f,
            static_cast<float>((color >> 8) & 0xff) / 255.0f,
            static_cast<float>(color & 0xff) / 255.0f,
        };
        const float verts[8] = {0.0f, 0.0f, w, 0.0f, w, h, 0.0f, h};
        draw_node_draw_solid_poly(node, verts, 4, rgba);
    }
    *field<std::uint32_t>(node, 0x438) = *field<std::uint32_t>(self, 8);
}

// LiteDrawScreenFill::draw(unsigned): lazily creates the fill node, clears it, sets the blend func, and fills.
void lite_draw_screen_fill_draw(unsigned int color) {
    void *instance = reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(0xac2730), 0, 8));
    if (*field<void *>(instance, 0) == nullptr) {
        lift_fcall(0x3a9590UL, instance, 0x20000, game_layer_1(), 1);
    }
    void *node = *field<void *>(instance, 0);
    lift_fcall(0x6f0068UL, node);
    void *blend = reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(0xac3fd0), 0, 8));
    draw_node_set_blend_func(node, blend);
    lite_draw_fill(instance, color);
}

}  // namespace

static lift_fn_register lift_reg_draw_node_set_blend_func(0x6f009cUL, reinterpret_cast<void *>(&draw_node_set_blend_func));
static lift_fn_register lift_reg_draw_node_draw_polygon(0x6ef644UL, reinterpret_cast<void *>(&draw_node_draw_polygon));
static lift_fn_register lift_reg_draw_node_draw_solid_poly(0x6efba8UL, reinterpret_cast<void *>(&draw_node_draw_solid_poly));
static lift_fn_register lift_reg_node_get_content_size(0x6ff460UL, reinterpret_cast<void *>(&node_get_content_size));
static lift_fn_register lift_reg_lite_draw_fill(0x3a96c4UL, reinterpret_cast<void *>(&lite_draw_fill));
static lift_fn_register lift_reg_lite_draw_screen_fill_draw(0x3aa100UL, reinterpret_cast<void *>(&lite_draw_screen_fill_draw));
