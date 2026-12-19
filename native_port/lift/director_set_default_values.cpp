#include <cstring>
#include <string>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Defined in value_as_double.cpp. It is not declared in engine_stubs.h, so declare it here.
lift_vreg cocos2d_Value_asDouble(Value *self);

// Hand port of cocos2d::Director::setDefaultValues (Ghidra 0x83bea8). The generated thunks for the
// Value and Configuration calls forward no arguments, so each engine body is called through its
// GOT slot with the arguments passed explicitly. Value sizes and the libc++ string layout follow
// the same assumptions as file_utils_android.cpp.

namespace {

void value_ctor_int(Value *v, int x) { lift_icall((void *)&PTR_Value_00bbc3f0, v, x); }
void value_ctor_bool(Value *v, bool x) { lift_icall((void *)&PTR_Value_00bbea78, v, x); }
void value_ctor_cstr(Value *v, const char *x) { lift_icall((void *)&PTR_Value_00bba4e0, v, x); }
void value_dtor(Value *v) { lift_icall((void *)&PTR__Value_00bb7990, v); }

bool value_as_bool(Value *v) {
    return (lift_icall((void *)&PTR_asBool_00bb5e10, v) & 0xff) != 0;
}

double value_as_double(Value *v) {
    lift_vreg r = cocos2d_Value_asDouble(v);
    double d;
    std::memcpy(&d, r.bytes, sizeof d);
    return d;
}

Value *config_get_value(Configuration *config, const std::string *key, Value *def) {
    return reinterpret_cast<Value *>(lift_icall((void *)&PTR_getValue_00bb7730, config, key, def));
}

void director_set_default_values(Director *self) {
    unsigned char *base = reinterpret_cast<unsigned char *>(self);
    Configuration *config =
        reinterpret_cast<Configuration *>(lift_icall((void *)&PTR_getInstance_00bbcde8));

    {
        std::string key = "cocos2d.x.fps";
        Value def;
        value_ctor_int(&def, 60);
        double fps = value_as_double(config_get_value(config, &key, &def));
        value_dtor(&def);
        float interval = static_cast<float>(1.0 / fps);
        *reinterpret_cast<float *>(base + 0x100) = interval;
        *reinterpret_cast<float *>(base + 0x104) = interval;
    }

    {
        std::string key = "cocos2d.x.display_fps";
        Value def;
        value_ctor_bool(&def, false);
        bool display = value_as_bool(config_get_value(config, &key, &def));
        value_dtor(&def);
        base[0x109] = display ? 1 : 0;
    }

    {
        std::string key = "cocos2d.x.gl.projection";
        Value def;
        value_ctor_cstr(&def, "3d");
        std::string projection;
        cocos2d_Value_asString(&projection, config_get_value(config, &key, &def));
        value_dtor(&def);
        if (projection == "custom") {
            *reinterpret_cast<int *>(base + 0x17c) = 2;
        } else if (projection == "3d") {
            *reinterpret_cast<int *>(base + 0x17c) = 1;
        } else if (projection == "2d") {
            *reinterpret_cast<int *>(base + 0x17c) = 0;
        }
    }

    {
        std::string key = "cocos2d.x.texture.pixel_format_for_png";
        Value def;
        value_ctor_cstr(&def, "rgba8888");
        std::string format;
        cocos2d_Value_asString(&format, config_get_value(config, &key, &def));
        value_dtor(&def);
        if (format == "rgba8888") {
            lift_icall((void *)&PTR_setDefaultAlphaPixelFormat_00bb12a8, 2);
        } else if (format == "rgba4444") {
            lift_icall((void *)&PTR_setDefaultAlphaPixelFormat_00bb12a8, 8);
        } else if (format == "rgba5551") {
            lift_icall((void *)&PTR_setDefaultAlphaPixelFormat_00bb12a8, 9);
        }
    }

    {
        std::string key = "cocos2d.x.texture.pvrv2_has_alpha_premultiplied";
        Value def;
        value_ctor_bool(&def, false);
        bool premultiplied = value_as_bool(config_get_value(config, &key, &def));
        value_dtor(&def);
        lift_icall((void *)&PTR_setPVRImagesHavePremultipliedAlpha_00bbf730, premultiplied);
    }
}

}  // namespace

static lift_fn_register lift_reg_director_set_default_values(0x73bea8UL,
                                                             reinterpret_cast<void *>(&director_set_default_values));
