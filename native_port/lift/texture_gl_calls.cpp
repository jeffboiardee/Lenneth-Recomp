// Fixed-arity GL entry points for hand ports. This translation unit must not include ghidra_shim.h, whose
// variadic glTexParameteri declaration conflicts with the typed prototype below. Variadic prototypes also pass
// arguments incorrectly on Apple arm64, so every wrapper here takes its exact parameters.

extern "C" {
void glPixelStorei(unsigned int pname, int param);
void glGenTextures(int count, unsigned int *textures);
void glTexParameteri(unsigned int target, unsigned int pname, int param);
void glTexImage2D(unsigned int target, int level, int internal_format, int width, int height, int border,
                  unsigned int format, unsigned int type, const void *pixels);
void glCompressedTexImage2D(unsigned int target, int level, unsigned int internal_format, int width, int height,
                            int border, int image_size, const void *data);
unsigned int glGetError(void);
}

void valk_gl_pixel_storei(unsigned int pname, int param) { glPixelStorei(pname, param); }

void valk_gl_gen_textures(int count, unsigned int *textures) { glGenTextures(count, textures); }

void valk_gl_tex_parameteri(unsigned int target, unsigned int pname, int param) {
    glTexParameteri(target, pname, param);
}

void valk_gl_tex_image_2d(unsigned int target, int level, int internal_format, int width, int height, int border,
                          unsigned int format, unsigned int type, const void *pixels) {
    glTexImage2D(target, level, internal_format, width, height, border, format, type, pixels);
}

void valk_gl_compressed_tex_image_2d(unsigned int target, int level, unsigned int internal_format, int width,
                                     int height, int border, int image_size, const void *data) {
    glCompressedTexImage2D(target, level, internal_format, width, height, border, image_size, data);
}

unsigned int valk_gl_get_error(void) { return glGetError(); }
