#include <cmath>
#include <cstring>

#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Node::getNodeToParentTransform() const (Ghidra 0x801cd0, vaddr 0x701cd0). The transform
// lives at Node+0xb4 as a column-major Mat4 and is rebuilt only when the dirty byte at +0xf4 is set. When an
// additional transform record is attached at +0x140, its saved copy at record+0x40 is refreshed and the record
// is multiplied in when the flag at +0x149 is set. The Mat4 helpers below mirror Mat4::createTranslation,
// Mat4::createRotation(Quaternion), and Mat4::translate (in place) from the same binary.
namespace {

constexpr float kDegToRad = -0.017453292f;
constexpr float kDegToRadPositive = 0.017453292f;

template <typename T>
T &at(unsigned char *base, unsigned long off) {
    return *reinterpret_cast<T *>(base + off);
}

// a = a * b, both column-major.
void mat4Multiply(float *a, const float *b) {
    float out[16];
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 4; ++r) {
            float s = 0.0f;
            for (int k = 0; k < 4; ++k) {
                s += a[k * 4 + r] * b[c * 4 + k];
            }
            out[c * 4 + r] = s;
        }
    }
    std::memcpy(a, out, sizeof(out));
}

void mat4Identity(float *m) {
    std::memset(m, 0, 16 * sizeof(float));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

void mat4Translation(float x, float y, float z, float *out) {
    mat4Identity(out);
    out[12] = x;
    out[13] = y;
    out[14] = z;
}

// Mat4::createRotation(Quaternion const&, Mat4*). The quaternion is {x, y, z, w}.
void mat4RotationQuat(const float *q, float *m) {
    float x = q[0], y = q[1], z = q[2], w = q[3];
    float y2 = y + y, z2 = z + z;
    float xw = (x + x) * w;
    float xx = 1.0f - x * (x + x);
    m[8] = x * z2 + y2 * w;
    m[9] = y * z2 - xw;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[1] = x * y2 + z2 * w;
    m[2] = x * z2 - y2 * w;
    m[5] = xx - z * z2;
    m[6] = y * z2 + xw;
    m[0] = (1.0f - y * y2) - z * z2;
    m[4] = x * y2 - z2 * w;
    m[10] = xx - y * y2;
    m[15] = 1.0f;
}

}  // namespace

unsigned char *cocos2d_Node_getNodeToParentTransform(void *self) {
    unsigned char *node = static_cast<unsigned char *>(self);
    float *m = reinterpret_cast<float *>(node + 0xb4);

    if (node[0xf4] != 0) {
        float px = at<float>(node, 0x38);
        float py = at<float>(node, 0x3c);
        float pz = at<float>(node, 0x40);
        if (node[0x1e2] != 0) {
            px += at<float>(node, 0x58);
            py += at<float>(node, 0x5c);
        }

        float ax = at<float>(node, 0x58);
        float ay = at<float>(node, 0x5c);
        float fx = ax * at<float>(node, 0x2c);
        float fy = ay * at<float>(node, 0x30);
        bool skew = at<float>(node, 0x50) != 0.0f || at<float>(node, 0x54) != 0.0f;
        if (!skew && !(ax == 0.0f && ay == 0.0f)) {
            px -= fx;
            py -= fy;
        }

        float t[16];
        mat4Translation(fx + px, fy + py, pz, t);
        mat4RotationQuat(reinterpret_cast<const float *>(node + 0x1c), m);

        float rotX = at<float>(node, 0x14);
        float rotY = at<float>(node, 0x18);
        if (rotX != rotY) {
            float sinX = std::sin(rotX * kDegToRad);
            float cosX = std::cos(rotX * kDegToRad);
            float sinY = std::sin(rotY * kDegToRad);
            float cosY = std::cos(rotY * kDegToRad);
            for (int col = 0; col < 3; ++col) {
                float a = m[col * 4];
                float b = m[col * 4 + 1];
                m[col * 4] = cosY * a - sinX * b;
                m[col * 4 + 1] = sinY * a + cosX * b;
            }
        }

        // m = T * m
        mat4Multiply(t, m);
        std::memcpy(m, t, sizeof(t));

        // m = m * translate(-fx, -fy, 0)
        float back[16];
        mat4Translation(-fx, -fy, 0.0f, back);
        mat4Multiply(m, back);

        float scaleX = at<float>(node, 0x2c);
        float scaleY = at<float>(node, 0x30);
        float scaleZ = at<float>(node, 0x34);
        if (scaleX != 1.0f) {
            m[0] *= scaleX;
            m[1] *= scaleX;
            m[2] *= scaleX;
        }
        if (scaleY != 1.0f) {
            m[4] *= scaleY;
            m[5] *= scaleY;
            m[6] *= scaleY;
        }
        if (scaleZ != 1.0f) {
            m[8] *= scaleZ;
            m[9] *= scaleZ;
            m[10] *= scaleZ;
        }

        if (skew) {
            float s[16];
            mat4Identity(s);
            s[1] = std::tan(at<float>(node, 0x54) * kDegToRadPositive);
            s[4] = std::tan(at<float>(node, 0x50) * kDegToRadPositive);
            mat4Multiply(m, s);

            if (ax != 0.0f || ay != 0.0f) {
                m[12] += -(m[4] * ay) - m[0] * ax;
                m[13] += -(m[5] * ay) - m[1] * ax;
            }
        }
    }

    unsigned char *record = at<unsigned char *>(node, 0x140);
    if (record != nullptr) {
        float *saved = reinterpret_cast<float *>(record + 0x40);
        if (node[0xf4] != 0) {
            std::memcpy(saved, m, 16 * sizeof(float));
        }
        if (node[0x149] != 0) {
            float out[16];
            std::memcpy(out, saved, sizeof(out));
            mat4Multiply(out, reinterpret_cast<const float *>(record));
            std::memcpy(m, out, sizeof(out));
        }
    }

    node[0x148] = 0;
    node[0xf4] = 0;
    return node + 0xb4;
}

static lift_fn_register lift_reg_node_get_node_to_parent_transform(
    0x701cd0UL, reinterpret_cast<void *>(&cocos2d_Node_getNodeToParentTransform));

// Hand port of cocos2d::Mat4::multiply(const Mat4&) (vaddr 0x733b7c): self = self * other.
static void cocos2d_Mat4_multiplyRef(void *self, void *other) {
    mat4Multiply(static_cast<float *>(self), static_cast<const float *>(other));
}

static lift_fn_register lift_reg_mat4_multiply_ref(0x733b7cUL, reinterpret_cast<void *>(&cocos2d_Mat4_multiplyRef));
