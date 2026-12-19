#!/usr/bin/env python3
"""Rewrites Ghidra decompiler output for compilation and emits engine stub declarations.

Reads analysis/boot_decomp/index.tsv, writes compilable copies to
native_port/lift/generated/ and a declarations header to
native_port/lift/engine_stubs.h. Compile-only: the declared symbols have no
definitions yet.

Usage (from the repository root):
    python3 matching/lift_boot.py
"""

import pathlib
import re
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
DECOMP_DIR = ROOT / "analysis" / "boot_decomp"
ONLOAD_DECOMP_DIR = ROOT / "analysis" / "onload_decomp"
ITEM1_DECOMP_DIR = ROOT / "analysis" / "item1b_decomp"
# Reachable from DisplayLinkDirector::mainLoop. Functions already in the boot set are listed first, so their copies win.
MAINLOOP_DECOMP_DIR = ROOT / "analysis" / "mainloop_decomp"
DECOMP_DIRS = [DECOMP_DIR, ONLOAD_DECOMP_DIR, ITEM1_DECOMP_DIR, MAINLOOP_DECOMP_DIR]
OUT_DIR = ROOT / "native_port" / "lift" / "generated"
STUB_HEADER = ROOT / "native_port" / "lift" / "engine_stubs.h"
IMAGE_STUB_HEADER = ROOT / "native_port" / "lift" / "image_lib_stubs.h"
LIBCXX_SKIPPED = ROOT / "analysis" / "skipped_cpp_member_definitions.tsv"

ENGINE_CALL = re.compile(r"\b(cocos2d(?:::\w+)+)\s*\(")
# Game-code scopes (CCursor::Action, fine_lib::Lib_MultiInput::getMultiInputTouchNum, CJoyPad::~CJoyPad). Their
# classes have no declarations either, so definitions and calls flatten to Class_method free functions exactly like
# the cocos2d:: ones. std:: scopes are skipped (those bodies are libc++ members the generator leaves out).
GAME_SCOPE_CALL = re.compile(
    r"(?<![\w:>])((?!(?:std|cocos2d|ndk_umap)\b)[A-Za-z_]\w*(?:::(?:~?[A-Za-z_]\w*))+)\s*\("
)
# The class that owns the definition in a game-code file, and the bare same-class member calls Ghidra prints
# inside it ("createBackGround(self)"), which get the owner back so they flatten like every other member call.
GAME_DEFINITION_OWNER = re.compile(
    r"^[\w \*]*?\b((?!(?:std|cocos2d|ndk_umap)\b)[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)::~?\w+\s*\([^;{]*\)\s*(?:const\s*)?\n\{", re.M
)
# The owner of any out-of-class definition, engine classes included (for namespace recovery of sibling calls).
ANY_DEFINITION_OWNER = re.compile(
    r"^[\w \*]*?\b((?!(?:std|ndk_umap)\b)[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)::~?\w+\s*\([^;{]*\)\s*(?:const\s*)?\n\{", re.M
)
BARE_SELF_CALL = re.compile(r"(?<![\w:.>~])(~?[A-Za-z_]\w*)\((?=(?:\(\w+ \*\))?self\b)")
BARE_SELF_CALL_KEEP = {"free", "memset", "memcpy", "memmove", "memcmp", "strlen", "malloc", "realloc", "__cxa_atexit"}
# Ghidra prints some engine statics without the cocos2d:: qualifier inside method bodies.
BARE_ENGINE_STATIC_CALL = re.compile(r"(?<![:\w])(EventListenerCustom)::(\w+)\s*\(")
COCOS_TYPE_REF = re.compile(r"\bcocos2d::([A-Za-z_]\w*)")
NESTED_EVENT_TYPE = re.compile(r"\bcocos2d::EventDispatcher::(EventListenerVector|DirtyFlag)\b")
# Library structs with blob layouts. zlib: slots read at 0x00..0x50 by call_z* helpers, so 0x58 bytes
# (0x8d963c.c, 0x8d9620.c, 0x8d9658.c). sImageTGA: tgaLoadBuffer allocates malloc(0x20) (0x85c030.c).
LIBRARY_BLOB_SIZES = {"zlib_filefunc64_32_def_s": 0x58, "CommonDialog_ADD_SSAE_DATA": 0x10}
# Ghidra indexes sImageTGA pointers in 1-byte steps (psVar[4] is byte 4, psVar + 0x10 is byte 0x10).
TYPEDEF_ELEMENT_TYPES = {"sImageTGA": "unsigned char"}
# cocos2d types with measured sizes; emitted inside namespace cocos2d.
COCOS_BLOB_SIZES = {"Renderer": 0x1B00C8, "Ref": 0x10, "Texture2D": 0x68, "Scene": 0x2E8, "unz_file_info64_s": 0x88, "unz_file_pos_s": 0x10, "Color3B": 3}  # Texture2D, Scene: lower bounds (Texture2D at +0x60 in initWithImage; Scene flag byte at +0x2e0 in getCameras); unz sizes from the unzGoToFirstFile64 copy and unzGetFilePos copy
# Ghidra prints an unresolved class owner as a bare `cocos2d *`; `cocos2d::` (namespace) is untouched.
BARE_COCOS_POINTER = re.compile(r"(?<![\w:])cocos2d(?=\s*(?:const\s*)?\*)")
# GL entry points are lowercase after "GL" (glGetProgramiv); engine classes are not (GLProgram).
FUN_REF = re.compile(r"\b(FUN_[0-9a-f]+|lift_string_\w+|_JNIEnv_\w+|GL[a-z]\w*|loadDefaultGLProgram)\b")
FUN_DEF = re.compile(r"\b(FUN_[0-9a-f]+|lift_string_\w+|_JNIEnv_\w+|GL[a-z]\w*|loadDefaultGLProgram)\b")
NEON_REF = re.compile(r"\b(NEON_\w+)\b")
# Lowercase C and GL/EGL entry points, which FUN_REF does not match. Declared per file only
# when the shim does not already declare them, so the two linkages never disagree.
C_API_REF = re.compile(
    r"\b((?:gl|egl)[A-Z]\w*|inflate\w*|pthread_\w+|__cxa_\w+|__strlen_chk|s3tc_decode|atitc_decode)\s*\("
)
# Typed prototypes for C API entry points with named parameters. A variadic declaration passes the
# arguments in the wrong registers on arm64 Darwin, so eglGetProcAddress would read a garbage name.
C_API_PROTOTYPES = {
    "eglGetProcAddress": "long eglGetProcAddress(const char *)",
}
# Typed prototypes for host C entry points (GLES2 core, the OES extensions the engine uses, the zlib
# init entry points implemented in zlib_inflate.cpp, and bionic's __strlen_chk shim). The generator
# writes host_c_bridge.h from this table: for each name an asm-labelled typed declaration plus a
# template wrapper with the C name that casts every argument to the declared type. Generated bodies
# call the wrapper, so a variadic prototype (wrong registers on Apple arm64) is never emitted for these,
# and a call with the wrong argument count fails to compile instead of silently dropping arguments.
# Types are the Khronos typedefs expanded for LP64 (GLsizeiptr/GLintptr = long, GLboolean = unsigned char).
HOST_C_PROTOTYPES = {
    "glActiveTexture": ("void", ["unsigned int"]),
    "glAttachShader": ("void", ["unsigned int", "unsigned int"]),
    "glBindAttribLocation": ("void", ["unsigned int", "unsigned int", "const char *"]),
    "glBindBuffer": ("void", ["unsigned int", "unsigned int"]),
    "glBindFramebuffer": ("void", ["unsigned int", "unsigned int"]),
    "glBindRenderbuffer": ("void", ["unsigned int", "unsigned int"]),
    "glBindTexture": ("void", ["unsigned int", "unsigned int"]),
    "glBlendColor": ("void", ["float", "float", "float", "float"]),
    "glBlendEquation": ("void", ["unsigned int"]),
    "glBlendEquationSeparate": ("void", ["unsigned int", "unsigned int"]),
    "glBlendFunc": ("void", ["unsigned int", "unsigned int"]),
    "glBlendFuncSeparate": ("void", ["unsigned int", "unsigned int", "unsigned int", "unsigned int"]),
    "glBufferData": ("void", ["unsigned int", "long", "const void *", "unsigned int"]),
    "glBufferSubData": ("void", ["unsigned int", "long", "long", "const void *"]),
    "glCheckFramebufferStatus": ("unsigned int", ["unsigned int"]),
    "glClear": ("void", ["unsigned int"]),
    "glClearColor": ("void", ["float", "float", "float", "float"]),
    "glClearDepthf": ("void", ["float"]),
    "glClearStencil": ("void", ["int"]),
    "glColorMask": ("void", ["unsigned char", "unsigned char", "unsigned char", "unsigned char"]),
    "glCompileShader": ("void", ["unsigned int"]),
    "glCompressedTexImage2D": ("void", ["unsigned int", "int", "unsigned int", "int", "int", "int", "int", "const void *"]),
    "glCompressedTexSubImage2D": ("void", ["unsigned int", "int", "int", "int", "int", "int", "unsigned int", "int", "const void *"]),
    "glCopyTexImage2D": ("void", ["unsigned int", "int", "unsigned int", "int", "int", "int", "int", "int"]),
    "glCopyTexSubImage2D": ("void", ["unsigned int", "int", "int", "int", "int", "int", "int", "int"]),
    "glCreateProgram": ("unsigned int", []),
    "glCreateShader": ("unsigned int", ["unsigned int"]),
    "glCullFace": ("void", ["unsigned int"]),
    "glDeleteBuffers": ("void", ["int", "const unsigned int *"]),
    "glDeleteFramebuffers": ("void", ["int", "const unsigned int *"]),
    "glDeleteProgram": ("void", ["unsigned int"]),
    "glDeleteRenderbuffers": ("void", ["int", "const unsigned int *"]),
    "glDeleteShader": ("void", ["unsigned int"]),
    "glDeleteTextures": ("void", ["int", "const unsigned int *"]),
    "glDepthFunc": ("void", ["unsigned int"]),
    "glDepthMask": ("void", ["unsigned char"]),
    "glDepthRangef": ("void", ["float", "float"]),
    "glDetachShader": ("void", ["unsigned int", "unsigned int"]),
    "glDisable": ("void", ["unsigned int"]),
    "glDisableVertexAttribArray": ("void", ["unsigned int"]),
    "glDrawArrays": ("void", ["unsigned int", "int", "int"]),
    "glDrawElements": ("void", ["unsigned int", "int", "unsigned int", "const void *"]),
    "glEnable": ("void", ["unsigned int"]),
    "glEnableVertexAttribArray": ("void", ["unsigned int"]),
    "glFinish": ("void", []),
    "glFlush": ("void", []),
    "glFramebufferRenderbuffer": ("void", ["unsigned int", "unsigned int", "unsigned int", "unsigned int"]),
    "glFramebufferTexture2D": ("void", ["unsigned int", "unsigned int", "unsigned int", "unsigned int", "int"]),
    "glFrontFace": ("void", ["unsigned int"]),
    "glGenBuffers": ("void", ["int", "unsigned int *"]),
    "glGenerateMipmap": ("void", ["unsigned int"]),
    "glGenFramebuffers": ("void", ["int", "unsigned int *"]),
    "glGenRenderbuffers": ("void", ["int", "unsigned int *"]),
    "glGenTextures": ("void", ["int", "unsigned int *"]),
    "glGetActiveAttrib": ("void", ["unsigned int", "unsigned int", "int", "int *", "int *", "unsigned int *", "char *"]),
    "glGetActiveUniform": ("void", ["unsigned int", "unsigned int", "int", "int *", "int *", "unsigned int *", "char *"]),
    "glGetAttachedShaders": ("void", ["unsigned int", "int", "int *", "unsigned int *"]),
    "glGetAttribLocation": ("int", ["unsigned int", "const char *"]),
    "glGetBooleanv": ("void", ["unsigned int", "unsigned char *"]),
    "glGetBufferParameteriv": ("void", ["unsigned int", "unsigned int", "int *"]),
    "glGetError": ("unsigned int", []),
    "glGetFloatv": ("void", ["unsigned int", "float *"]),
    "glGetFramebufferAttachmentParameteriv": ("void", ["unsigned int", "unsigned int", "unsigned int", "int *"]),
    "glGetIntegerv": ("void", ["unsigned int", "int *"]),
    "glGetProgramiv": ("void", ["unsigned int", "unsigned int", "int *"]),
    "glGetProgramInfoLog": ("void", ["unsigned int", "int", "int *", "char *"]),
    "glGetRenderbufferParameteriv": ("void", ["unsigned int", "unsigned int", "int *"]),
    "glGetShaderiv": ("void", ["unsigned int", "unsigned int", "int *"]),
    "glGetShaderInfoLog": ("void", ["unsigned int", "int", "int *", "char *"]),
    "glGetShaderPrecisionFormat": ("void", ["unsigned int", "unsigned int", "int *", "int *"]),
    "glGetShaderSource": ("void", ["unsigned int", "int", "int *", "char *"]),
    "glGetString": ("const unsigned char *", ["unsigned int"]),
    "glGetTexParameterfv": ("void", ["unsigned int", "unsigned int", "float *"]),
    "glGetTexParameteriv": ("void", ["unsigned int", "unsigned int", "int *"]),
    "glGetUniformfv": ("void", ["unsigned int", "int", "float *"]),
    "glGetUniformiv": ("void", ["unsigned int", "int", "int *"]),
    "glGetUniformLocation": ("int", ["unsigned int", "const char *"]),
    "glGetVertexAttribfv": ("void", ["unsigned int", "unsigned int", "float *"]),
    "glGetVertexAttribiv": ("void", ["unsigned int", "unsigned int", "int *"]),
    "glGetVertexAttribPointerv": ("void", ["unsigned int", "unsigned int", "void **"]),
    "glHint": ("void", ["unsigned int", "unsigned int"]),
    "glIsBuffer": ("unsigned char", ["unsigned int"]),
    "glIsEnabled": ("unsigned char", ["unsigned int"]),
    "glIsFramebuffer": ("unsigned char", ["unsigned int"]),
    "glIsProgram": ("unsigned char", ["unsigned int"]),
    "glIsRenderbuffer": ("unsigned char", ["unsigned int"]),
    "glIsShader": ("unsigned char", ["unsigned int"]),
    "glIsTexture": ("unsigned char", ["unsigned int"]),
    "glLineWidth": ("void", ["float"]),
    "glLinkProgram": ("void", ["unsigned int"]),
    "glPixelStorei": ("void", ["unsigned int", "int"]),
    "glPolygonOffset": ("void", ["float", "float"]),
    "glReadPixels": ("void", ["int", "int", "int", "int", "unsigned int", "unsigned int", "void *"]),
    "glReleaseShaderCompiler": ("void", []),
    "glRenderbufferStorage": ("void", ["unsigned int", "unsigned int", "int", "int"]),
    "glSampleCoverage": ("void", ["float", "unsigned char"]),
    "glScissor": ("void", ["int", "int", "int", "int"]),
    "glShaderBinary": ("void", ["int", "const unsigned int *", "unsigned int", "const void *", "int"]),
    "glShaderSource": ("void", ["unsigned int", "int", "const char *const *", "const int *"]),
    "glStencilFunc": ("void", ["unsigned int", "int", "unsigned int"]),
    "glStencilFuncSeparate": ("void", ["unsigned int", "unsigned int", "int", "unsigned int"]),
    "glStencilMask": ("void", ["unsigned int"]),
    "glStencilMaskSeparate": ("void", ["unsigned int", "unsigned int"]),
    "glStencilOp": ("void", ["unsigned int", "unsigned int", "unsigned int"]),
    "glStencilOpSeparate": ("void", ["unsigned int", "unsigned int", "unsigned int", "unsigned int"]),
    "glTexImage2D": ("void", ["unsigned int", "int", "int", "int", "int", "int", "unsigned int", "unsigned int", "const void *"]),
    "glTexParameterf": ("void", ["unsigned int", "unsigned int", "float"]),
    "glTexParameterfv": ("void", ["unsigned int", "unsigned int", "const float *"]),
    "glTexParameteri": ("void", ["unsigned int", "unsigned int", "int"]),
    "glTexParameteriv": ("void", ["unsigned int", "unsigned int", "const int *"]),
    "glTexSubImage2D": ("void", ["unsigned int", "int", "int", "int", "int", "int", "unsigned int", "unsigned int", "const void *"]),
    "glUniform1f": ("void", ["int", "float"]),
    "glUniform1fv": ("void", ["int", "int", "const float *"]),
    "glUniform1i": ("void", ["int", "int"]),
    "glUniform1iv": ("void", ["int", "int", "const int *"]),
    "glUniform2f": ("void", ["int", "float", "float"]),
    "glUniform2fv": ("void", ["int", "int", "const float *"]),
    "glUniform2i": ("void", ["int", "int", "int"]),
    "glUniform2iv": ("void", ["int", "int", "const int *"]),
    "glUniform3f": ("void", ["int", "float", "float", "float"]),
    "glUniform3fv": ("void", ["int", "int", "const float *"]),
    "glUniform3i": ("void", ["int", "int", "int", "int"]),
    "glUniform3iv": ("void", ["int", "int", "const int *"]),
    "glUniform4f": ("void", ["int", "float", "float", "float", "float"]),
    "glUniform4fv": ("void", ["int", "int", "const float *"]),
    "glUniform4i": ("void", ["int", "int", "int", "int", "int"]),
    "glUniform4iv": ("void", ["int", "int", "const int *"]),
    "glUniformMatrix2fv": ("void", ["int", "int", "unsigned char", "const float *"]),
    "glUniformMatrix3fv": ("void", ["int", "int", "unsigned char", "const float *"]),
    "glUniformMatrix4fv": ("void", ["int", "int", "unsigned char", "const float *"]),
    "glUseProgram": ("void", ["unsigned int"]),
    "glValidateProgram": ("void", ["unsigned int"]),
    "glVertexAttrib1f": ("void", ["unsigned int", "float"]),
    "glVertexAttrib1fv": ("void", ["unsigned int", "const float *"]),
    "glVertexAttrib2f": ("void", ["unsigned int", "float", "float"]),
    "glVertexAttrib2fv": ("void", ["unsigned int", "const float *"]),
    "glVertexAttrib3f": ("void", ["unsigned int", "float", "float", "float"]),
    "glVertexAttrib3fv": ("void", ["unsigned int", "const float *"]),
    "glVertexAttrib4f": ("void", ["unsigned int", "float", "float", "float", "float"]),
    "glVertexAttrib4fv": ("void", ["unsigned int", "const float *"]),
    "glVertexAttribPointer": ("void", ["unsigned int", "int", "unsigned int", "unsigned char", "int", "const void *"]),
    "glViewport": ("void", ["int", "int", "int", "int"]),
    "glMapBufferOES": ("void *", ["unsigned int", "unsigned int"]),
    "glUnmapBufferOES": ("unsigned char", ["unsigned int"]),
    "glGetBufferPointervOES": ("void", ["unsigned int", "unsigned int", "void **"]),
    "glBindVertexArrayOES": ("void", ["unsigned int"]),
    "glDeleteVertexArraysOES": ("void", ["int", "const unsigned int *"]),
    "glGenVertexArraysOES": ("void", ["int", "unsigned int *"]),
    "glIsVertexArrayOES": ("unsigned char", ["unsigned int"]),
    # libc++abi function-local-static guards: the real host functions work on the 8-byte guard in the data image.
    "__cxa_guard_acquire": ("int", ["void *"]),
    "__cxa_guard_release": ("void", ["void *"]),
    "__cxa_guard_abort": ("void", ["void *"]),
    "inflateInit_": ("int", ["void *", "const char *", "int"]),
    "inflateInit2_": ("int", ["void *", "unsigned int", "const char *", "int"]),
    "__strlen_chk": ("unsigned long", ["const char *", "unsigned long"]),
}
HOST_C_BRIDGE_PATH = ROOT / "native_port" / "lift" / "host_c_bridge.h"
# NEON intrinsics assigned to a vector register return the register type, not a scalar.
# Texture codecs, zlib/unzip, and libc calls that are not in the shim. Declared per file as
# variadic long functions, and only when the file does not define them.
EXTERNAL_FUNCTIONS = (
    "compileShader", "updateUniformLocation", "decodeEncodedPvr", "PVRTDecompressPVRTC",
    "etc1_pkm_is_valid", "etc1_pkm_get_width", "etc1_pkm_get_height", "etc1_decode_block",
    "etc1_decode_image", "unzOpen", "unzGetFilePos", "uncompress", "__strchr_chk",
    "detectFormat", "initWithJpgData", "initWithPngData", "initWithTGAData", "initWithPVRv2Data",
    "initWithPVRv3Data", "initWithETCData", "initWithS3TCData", "initWithATITCData",
    "initWithByteArrays", "tgaLoadBuffer", "tgaLoadHeader", "tgaFlipImage", "ccNextPOT",
    "cocos2dVersion", "getApkPath", "setProjection",
    "setDirty", "setFilter", "parseVertexAttribs", "parseUniforms",
    "setupVBOAndVAO", "bindPredefinedVertexAttribs", "sortEventListenersOfSceneGraphPriority",
    "_saveBinary",
)
# Typed prototypes for EXTERNAL_FUNCTIONS whose callers pass non-integer arguments; a variadic declaration would put
# them on the stack on Apple arm64 while the body reads registers.
EXTERNAL_PROTOTYPES = {
    # Matches the generated body's parameter types (0x4a5650.c) so the C++ mangled names agree.
    "_saveBinary": "void _saveBinary(unsigned char *, int, char *, int)",
}
# "GL::bindVAO(...)" and "ZipUtils::isCCZBuffer(...)" calls, grouped into namespaces per file.
# "GL::bindVAO(...)", "RenderState::StateBlock::setDepthTest(...)", and similar calls, grouped
# into namespaces per file. The captured path may contain nested "::" parts.
NAMESPACED_CALL = re.compile(r"\b((?:GL|ZipUtils|RenderState|JniHelper|VolatileTextureMgr)(?:::\w+)*)::(\w+)\s*\(")
# NEON intrinsics assigned to a vector register return the register type, not a scalar.
NEON_VECTOR_RESULT = re.compile(r"\bauVar\d+ = (NEON_\w+)\(")
# Ghidra's 16-byte vector registers: declarations, "(*)[16]" casts, lane reads and writes
# "auVarN._off_size_", and byte indexing "auVarN[i]". Sizes other than 1, 2, 4, 8 are only written
# (for example "auVarN._9_3_ = 0;"), so they become lift_vreg_write_part() calls.
VEC_DECL = re.compile(r"\bundefined1 (auVar\d+) \[16\];")
VEC_PTR_CAST = re.compile(r"undefined1 \(\*\)\[16\]")
VEC_LANE = re.compile(r"\b(auVar\d+)\.\s*_(\d+)_([1248])_\b")
VEC_ODD_WRITE = re.compile(r"\b(auVar\d+)\.\s*_(\d+)_(\d+)_\s*=\s*([^;]+);")
VEC_PART_READ = re.compile(r"\b(auVar\d+)\.\s*_(\d+)_(\d+)_")
VEC_INDEX = re.compile(r"\b(auVar\d+)\[([^\]\[]+)\]")
# Shim-only classes with no declared members; Ghidra prints their out-of-class definitions
# split across lines, so whitespace is allowed around the scope operator and the name.
OWN_CLASS_MEMBER = re.compile(r"\b(lift_string|_JNIEnv)\s*::\s*(~)?\s*(\w+)")
# Libc++ names Ghidra prints without their std:: qualifier.
BARE_TEMPLATE = re.compile(
    r"(?<![:\w])(vector|basic_string|allocator|tuple|deque|set|__tree|__tree_node_base|__hash_table)\b"
)
# Engine class names as Ghidra prints them: "(Director *)" casts and "Director *name;" declarations.
# "Type *name": a pointer declaration has no space after the star; "a * b" (multiplication) does.
OPAQUE_TYPE = re.compile(r"(?:\(|^\s+|,\s*)([A-Za-z_][A-Za-z0-9_]*) \*(?=[A-Za-z_*)])", re.M)
OPAQUE_TYPE_TEMP = re.compile(r"^(?:[a-z]+Var\d+|local_\w+|param_\d+|in_\w+|[ap]\w*Stack_\w+|this\w*|self|extraout_\w+)$")
# Ghidra scalar/typedef words that OPAQUE_TYPE must not turn into struct forward declarations.
# libc++ tag types the shim's using-declarations already bring into scope; a forward struct would conflict.
LIBCXX_TAG_TYPES = {"piecewise_construct_t", "nothrow_t", "allocator_arg_t"}
OPAQUE_TYPE_SKIP = {
    "void", "char", "short", "int", "long", "unsigned", "signed", "bool", "float", "double", "size_t", "byte",
    "uchar", "ushort", "uint", "ulong", "ulonglong", "undefined", "undefined1", "undefined2", "undefined4",
    "undefined8", "code", "const", "decltype", "return", "sizeof", "FILE", "va_list", "wchar_t", "uint8_t",
    "uint16_t", "uint32_t", "uint64_t", "int8_t", "int16_t", "int32_t", "int64_t", "uintptr_t", "intptr_t",
    "lift_string", "lift_vreg", "basic_string", "nothrow_t", "longlong", "dwfenc", "uint6", "uint3",
    "uint5", "uint7", "int3", "int5", "int6", "int7", "time_t", "timeval", "timespec", "tm", "DIR", "dirent", "stat",
    "pthread_mutex_t", "pthread_t", "pthread_cond_t", "jmp_buf", "sigjmp_buf", "va_list", "ssize_t", "off_t",
    "pair_conflict", "anon_struct_conflict", "anon_union_conflict",
}
LOCAL_PREFIX = re.compile(r"\b_(local_\w+)\b")
DATA_SYMBOL = re.compile(r"\b((?:s|PTR|_DAT|_UNK|DAT|LAB|QWORD)_\w+)\b")
# "&LAB_x" takes a code address as a value; lift_code_addr() converts it to the target type.
CODE_ADDRESS = re.compile(r"&(LAB_\w+)\b")
# A function name assigned as a value (vtable or state-table slot) is also a code address.
FUNCTION_ADDRESS_VALUE = re.compile(r"(?<![=!<>])(=\s*)(FUN_[0-9a-fA-F]{8})\s*;")
# Ghidra partial reads of a data symbol: "s_name._8_8_" means 8 bytes at offset 8.
PARTIAL_READ = re.compile(r"\b((?:s|PTR|_DAT|_UNK|DAT)_\w+)\._(\d+)_(\d+)_")
# Ghidra's vtable/slot call head "(**(code **)(" ends at the slot address expression.
ICALL_HEAD = re.compile(r"\(\*\*\((?:code|void|long) \*\*\)\(")
# Same call with a bare slot expression: "(**(void **)*param_1)(args)". The slot is the expression.
ICALL_BARE_HEAD = re.compile(r"\(\*\*\((?:code|void|long) \*\*\)(?!\()")
# Call through an imported-function data symbol: "(*(void *)PTR_name_00badd30)(args)".
PTR_CALL_HEAD = re.compile(r"\(\*\(void \*\)(PTR_\w+)\)(?=\()")
# A bare PTR_ label is Ghidra's view of the pointer loaded from that GOT slot (adrp/ldr), so "PTR_x + off"
# and "PTR_x[i]" address the pointee: PTR___sF_x + 0x130 is &__sF[2] (stderr), PTR_IDENTITY_x + 0x20 is a
# Mat4::IDENTITY element. The slot holds a host pointer in the data image, so read it and offset from there.
ADDRESS_OF_DATA_PTR = re.compile(r"(?<![&\w])(PTR_\w+_[0-9a-f]{8})\s*\+\s*")
DATA_PTR_INDEX = re.compile(r"(?<![&\w])(PTR_\w+_[0-9a-f]{8})\[")
DATA_PTR_ARGUMENT = re.compile(r"([(,]\s*)(PTR_\w+_[0-9a-f]{8})(?=\s*[,)])")
VTABLE_PTR_ARITH = re.compile(r"(?<![&\w])(PTR_vtable_[0-9a-f]{8})\s*\+\s*")
# Ghidra types "this" as a layout-less class: "self[0x130] = (Cls)0x0;" is a byte at that offset (the binary
# uses strb), so write one byte there.
CLASS_INDEXED_STORE = re.compile(r"\b(self|this)\[(0x[0-9a-fA-F]+)\] = \(\w+\)(0x[0-9a-fA-F]+);")
# A DAT_ label under a pointer cast is an address: "*(int *)_DAT_0098e390" reads the int at that label.
DATA_LABEL_CAST = re.compile(r"(\((?:unsigned |signed )?\w+ ?\*+\))\s*(_?DAT_\w+_[0-9a-f]{8})\b")
# A PTR_ (GOT slot) label under a pointer cast is the pointer loaded from the slot:
# "(Lib_MultiInput *)PTR_singleton_x" is the singleton, not the slot.
# PTR___stack_chk_guard and PTR_nothrow are import slots the data image leaves unresolved; the slot address is used
# as an opaque value in both places (canary compared against itself, nothrow tag), so they keep the address form.
DATA_PTR_CAST = re.compile(
    r"(\((?:unsigned |signed )?\w+ ?\*+\))\s*(?!PTR___stack_chk_guard|PTR_nothrow)(PTR_\w+_[0-9a-f]{8})\b(?!\s*[\[+])"
)
# A plain DAT_x label (no symbol suffix) is a global Ghidra types from its uses; the stubs declare it as the byte at
# x, so where it is used as an 8-byte value (a pointer under a cast, a base for "+ off", or a call argument) read
# the whole slot. Flag tests like "(DAT_x & 1)" and "DAT_x = v" keep the byte.
DATA_LABEL_VALUE_CAST = re.compile(r"(\((?:unsigned |signed )?\w+ ?\*+\))\s*(DAT_[0-9a-f]{8})\b")
DATA_LABEL_OFFSET = re.compile(r"(?<![&\w])(DAT_[0-9a-f]{8})\s*\+\s*")
DATA_LABEL_INDEX = re.compile(r"(?<![&\w])(DAT_[0-9a-f]{8})\[")
PTR_ADDRESS_INDEX = re.compile(r"\(&(PTR_\w+_[0-9a-f]{8})\)\[")
DATA_LABEL_ARGUMENT = re.compile(
    r"(?<!\bif)(?<!\bwhile)(?<!\bswitch)(?<!\breturn)(\w\s*\(\s*|,\s*)(DAT_[0-9a-f]{8})(?=\s*[,)])"
)
def _close_paren(src: str, open_idx: int) -> int:
    """Index of the ')' matching the '(' at open_idx."""
    depth = 0
    for i in range(open_idx, len(src)):
        if src[i] == "(":
            depth += 1
        elif src[i] == ")":
            depth -= 1
            if depth == 0:
                return i
    raise ValueError("unbalanced parentheses")


# "(*(void *)EXPR)(args)" where EXPR already holds the callee's address (not a slot to read).
FCALL_HEAD = re.compile(r"\(\*\(void \*\)(?!PTR_)")
# Ghidra may break a call's argument list onto the next line.
CALL_OPEN = re.compile(r"\s*\(")
ADDR_CALL_OPEN = re.compile(r"\s*\)\s*\(")


def _open_after(pattern: re.Pattern, src: str, idx: int) -> "int | None":
    """Index of the '(' that opens the argument list, or None if the text there is not a call."""
    m = pattern.match(src, idx)
    return m.end() - 1 if m else None


def cast_code_pointer_assigns(src: str) -> str:
    """Casts void * values assigned to pointer locals so each local keeps its declared type.

    Ghidra reads pointer-valued slots as void *; a plain pointer local rejects that in C++. Only
    assignments to names declared as a single-level pointer in this function are cast, and a value
    that already starts with a parenthesised cast or decltype is left alone.
    """
    decls = re.findall(r"^\s*((?:unsigned |signed |const )*\w+)\s*\*\s*(\w+)\s*;", src, re.M)
    for ctype, name in set(decls):
        if ctype == "void" or name.startswith("param_"):
            continue
        src = re.sub(rf"(?<![*\w.>\[)]){name} = (?!\()([^;\n]+);", rf"{name} = ({ctype} *)(\1);", src)
        # A parenthesised (void *) cast is skipped above; retype it to the local's declared pointer type.
        src = re.sub(rf"(?<![*\w.>\[)]){name} = \(void \*\)", rf"{name} = ({ctype} *)", src)
    return src


def cast_void_pointer_arithmetic(src: str) -> str:
    """Makes byte offsets on void * names explicit, since C++ rejects arithmetic on void *.

    Ghidra prints `name + k` on a void * as a byte offset, so the operand is cast to char *.
    """
    for name in set(re.findall(r"\bvoid \*\s*(\w+)\b", src)):
        src = re.sub(rf"(?<![\w.>\])]){name} \+ ", rf"(char *){name} + ", src)
    return src


def cast_pointer_truncations(src: str) -> str:
    """Routes Ghidra's (uint) casts of pointers through ulong, since C++ rejects pointer-to-32-bit casts.

    Only names that also appear under (ulong) are rewritten, which marks them as pointers in Ghidra output.
    Going through ulong keeps the same low 32 bits for integers as well.
    """
    for name in set(re.findall(r"\(ulong\)\s*(\w+)\b", src)):
        src = re.sub(rf"\(uint\)\s*{name}\b", f"(uint)(ulong){name}", src)
    return src


def cast_object_label_arithmetic(src: str) -> str:
    """Casts byte offsets on an object label (`&PTR_name_XXXXXXXX`) to char * when assigned to a char * local."""
    for name in set(re.findall(r"\bchar \*\s*(\w+)\b", src)):
        src = re.sub(rf"\b{name} = \(&(PTR_\w+_[0-9a-f]{{8}})\) \+ ", rf"{name} = ((char *)&\1) + ", src)
    return src


def read_lift_string_first_byte(src: str) -> str:
    """Reads the first byte of a lift_string local, which Ghidra writes as `(byte)name` or `(byte)name[0]`."""
    for name in set(re.findall(r"\blift_string\s+(\w+)\s*(?:;|\[)", src)):
        src = re.sub(rf"\(byte\){name}\[0\]", f"(*(byte *)&{name}[0])", src)
        src = re.sub(rf"\(byte\){name}\b(?!\[)", f"(*(byte *)&{name})", src)
    return src


def fix_pointer_reads(src: str) -> str:
    """Types reads through pointers that Ghidra declared as void *.

    Runs after the call rewrites, so any "(*(void *)" left is a value read, not a call.
    """
    src = src.replace("(*(void *)", "(*(void **)")
    src = re.sub(r"\(byte\)\*(param_\d+)", r"(byte)*(byte *)\1", src)
    return re.sub(r"\(uint64_t\)\(\*(param_\d+)\)", r"(uint64_t)(*(uint64_t *)\1)", src)


def rewrite_fcalls(src: str) -> str:
    """Rewrites direct calls through a code-address value to lift_fcall(addr, args)."""
    out = []
    pos = 0
    while True:
        m = FCALL_HEAD.search(src, pos)
        if not m:
            out.append(src[pos:])
            return "".join(out)
        close_callee = _close_paren(src, m.start())
        expr = src[m.end() : close_callee].strip()
        args_open = _open_after(CALL_OPEN, src, close_callee + 1)
        if args_open is None:
            out.append(src[pos : m.end()])
            pos = m.end()
            continue
        args_close = _close_paren(src, args_open)
        args = re.sub(r"\(int\)", "(long)", rewrite_fcalls(src[args_open + 1 : args_close].strip()))
        out.append(src[pos : m.start()])
        out.append(f"lift_fcall((unsigned long)({expr}), {args})" if args else f"lift_fcall((unsigned long)({expr}))")
        pos = args_close + 1


VTABLE_DISPATCH_ICALL = re.compile(r"lift_icall\(\(void \*\)\(\*\*\((?:long|undefined8) \*\*\)\(")


def insert_missing_icall_receivers(src: str) -> str:
    """Re-inserts the receiver Ghidra drops from vtable dispatches whose explicit arguments are all floats.

    "(**(code **)(**(long **)(EXPR) + VOFF))(f1, f2)" calls slot VOFF of the object stored at EXPR; the receiver
    (x0) is that object, "*(long **)(EXPR)". Ghidra omits it when the remaining arguments live in s-registers. A
    call whose first argument already reads the object (any "*(... **)(EXPR)" form) is left alone.
    """
    out, pos = [], 0
    while True:
        m = VTABLE_DISPATCH_ICALL.search(src, pos)
        if m is None:
            break
        expr_open = m.end() - 1
        expr_close = matching_paren(src, expr_open)
        if expr_close is None:
            break
        expr = src[expr_open + 1:expr_close]
        tail = re.match(r"\s*\+\s*(0x[0-9a-fA-F]+|\d+)\)\s*(?:,\s*|(?=\)))", src[expr_close + 1:])
        zero_args = "," not in tail.group(0) if tail else False
        if tail is None:
            out.append(src[pos:expr_close + 1])
            pos = expr_close + 1
            continue
        args_start = expr_close + 1 + tail.end()
        call_open = m.start() + len("lift_icall")
        call_close = matching_paren(src, call_open)
        if call_close is None:
            break
        first_arg = split_top_level(src[args_start:call_close])[0].strip() if src[args_start:call_close].strip() else ""
        receiver = f"*(long **)({expr})"
        normalized = re.sub(r"\s+", "", first_arg)
        reads_object = re.fullmatch(r"\*\(\w+\*\*\)\(" + re.escape(re.sub(r"\s+", "", expr)) + r"\)", normalized) is not None
        if zero_args:
            # A virtual call with no explicit arguments still has its receiver.
            out.append(src[pos:args_start] + ", " + receiver)
            pos = args_start
            continue
        if reads_object or not re.match(r"[-\w(]", first_arg) or first_arg.startswith(("self", "this", "p")):
            out.append(src[pos:args_start])
            pos = args_start
            continue
        # The same dropped typing leaves float immediates as 32-bit hex patterns (0x44200000 is 640.0f); they must
        # travel in s-registers, so they are reinterpreted as floats.
        args_text = src[args_start:call_close]
        args_text = re.sub(r"(?<![\w.])(0x[0-9a-fA-F]{8})\b(?!\s*[\[)]\s*[\[.>])",
                           lambda m: f"lift_f32({m.group(1)})" if 0x30000000 <= int(m.group(1), 16) <= 0x4f800000
                           or 0xb0000000 <= int(m.group(1), 16) <= 0xcf800000 else m.group(0), args_text)
        out.append(src[pos:args_start] + receiver + ", " + args_text)
        pos = call_close
    out.append(src[pos:])
    return "".join(out)


def rewrite_icalls(src: str) -> str:
    """Rewrites indirect calls to lift_icall(slot, args).

    Handles "(**(T **)(ADDR))(args)" and "(*(void *)PTR_x)(args)", where PTR_x is an
    imported-function data symbol.
    """
    out = []
    pos = 0
    while True:
        slot_match = None
        addr_match = ICALL_HEAD.search(src, pos)
        ptr_match = PTR_CALL_HEAD.search(src, pos)
        bare_match = ICALL_BARE_HEAD.search(src, pos)
        heads = [m for m in (addr_match, ptr_match, bare_match) if m]
        if not heads:
            out.append(src[pos:])
            return "".join(out)
        first = min(heads, key=lambda m: m.start())
        if first is ptr_match:
            slot_match = ptr_match
            slot = f"(void *)&{ptr_match.group(1)}"
            args_open = ptr_match.end()
        elif first is bare_match:
            open_bare = bare_match.start()
            close_bare = _close_paren(src, open_bare)
            args_open = _open_after(CALL_OPEN, src, close_bare + 1)
            if args_open is None:
                out.append(src[pos : bare_match.end()])
                pos = bare_match.end()
                continue
            slot_match = bare_match
            slot = f"(void *)({src[bare_match.end() : close_bare].strip()})"
        else:
            open_addr = addr_match.end() - 1
            close_addr = _close_paren(src, open_addr)
            args_open = _open_after(ADDR_CALL_OPEN, src, close_addr + 1)
            if args_open is None:
                out.append(src[pos : addr_match.end()])
                pos = addr_match.end()
                continue
            slot_match = addr_match
            slot = f"(void *)({src[open_addr + 1 : close_addr]})"
        args_close = _close_paren(src, args_open)
        args = re.sub(r"\(int\)", "(long)", rewrite_icalls(src[args_open + 1 : args_close].strip()))
        out.append(src[pos : slot_match.start()])
        out.append(f"lift_icall({slot}, {args})" if args else f"lift_icall({slot})")
        pos = args_close + 1
CODE_LOCAL_DECL = re.compile(r"\bcode \*(pcVar\d+);")


def rewrite_code_local_calls(src: str) -> str:
    """Resolves calls through a local code pointer loaded from a vtable slot.

    Ghidra prints "code *pcVar5;" and "pcVar5 = *(code **)(vptr + 0x20);" then "(*pcVar5)();".
    The loaded value is an original vaddr, so the call goes through lift_resolve like lift_icall does.
    """
    for name in set(CODE_LOCAL_DECL.findall(src)):
        src = re.sub(rf"\(\*{name}\)\(", f"((code)lift_resolve((unsigned long){name}))(", src)
    return src


TAIL_THUNK_CALL = re.compile(r"\(\*\(void \*\)(PTR_\w+)\)\(\);")
THUNK_DEFINITION = re.compile(r"^([^;\n]*?)\b(\w+)\s*\(([^;{}()\n]*)\)\s*\{", re.M)


def forward_tail_thunk_args(src: str) -> str:
    """Passes a thunk's declared parameters to the GOT call it tail-jumps through.

    Ghidra prints a tail-call thunk as "(*(code *)PTR_x)();" and drops its parameters, so the
    callee never sees them. Only single-call bodies with named parameters are rewritten.
    """
    calls = TAIL_THUNK_CALL.findall(src)
    definition = THUNK_DEFINITION.search(src)
    if len(calls) != 1 or not definition:
        return src
    names = []
    for part in definition.group(3).split(","):
        part = part.strip()
        if not part or part == "void":
            continue
        name = re.search(r"(\w+)$", part)
        if not name:
            return src
        names.append(name.group(1))
    if not names:
        return src
    src = TAIL_THUNK_CALL.sub(lambda m: f"(*(void *){m.group(1)})({', '.join(names)});", src)
    # Ghidra types every PLT thunk void; the ones in VALUE_RETURNING_THUNKS forward the callee's result.
    qualified = (definition.group(1).strip().split()[-1] if definition.group(1).strip() else "") + definition.group(2)
    if mangle_engine_name(qualified) in VALUE_RETURNING_THUNKS and definition.group(1).lstrip().startswith("void"):
        src = src[:definition.start(1)] + definition.group(1).replace("void", "long", 1) + src[definition.end(1):]
        src = re.sub(r"(\(\*\(void \*\)PTR_\w+\)\([^;]*\);)\s*return;", r"return \1", src)
    return src


# PLT thunks whose callee returns a value that lifted callers use (Ghidra prints the thunk as void).
VALUE_RETURNING_THUNKS = {
    "cocos2d_GLProgramState_getOrCreateWithGLProgramName",
}


DTOR = re.compile(r"\bcocos2d::(\w+)::~\w+\(")
# libc++ std::basic_string<char, std::char_traits<char>, std::allocator<char>> as a 24-byte blob.
STD_STRING = re.compile(r"(?:std::)?basic_string<")
# libpng and libjpeg functions that Ghidra calls by name. Declared only; definitions come later.
IMAGE_LIB_CALL = re.compile(r"\b((?:png|jpeg|jdiv|jinit|jcopy)_\w+)\s*\(")
# Lowercase GL/EGL entry points and C library calls that FUN_REF does not cover.
NEW_ASSIGN = re.compile(r"\b(\w+) = (?:\(\w+ \*\))?lift_new\(")
NOTHROW_NEW = re.compile(r"lift_new\(([^,()]+),\s*\(nothrow_t \*\)&?(?:PTR_nothrow_\w+|\w+)\)")
# Also the comma/paren forms Ghidra emits inside guard conditions: `(x = PTR_a, y = PTR_b, iVar != 0)`.
BARE_DATA_READ = re.compile(r"= ((?:s|PTR|_DAT|_UNK|DAT)_\w+)(?=[;,)])")
# Ghidra declares by-value stack objects as "EventCustom local_88;".
DECL = re.compile(r"^(\s+)(\w+) (\w+);$", re.M)
# "Cls name [N];" is an array of by-value engine objects (Ghidra pads the element to its own guess of the size).
DECL_ARRAY = re.compile(r"^(\s+)(\w+) (\w+) \[(\d+)\];$", re.M)
IDENT_RENAMES = {
    r"\bthis\b": "self",
    r"(?:std::)?\b__ndk1::": "std::",
    r"\boperator_new\b": "lift_new",
    r"\boperator_delete\b": "lift_delete",
    r"\(code \*\*\)": "(void **)",
    r"\(code \*\)": "(void *)",
    r"\bunsigned_int\b": "unsigned int",
    r"\bunsigned_long\b": "unsigned long",
    r"\(__ndk1 \*\)": "(char *)",
    # Ghidra's SUB83(x, 0) keeps the low byte of x.
    r"\bSUB83\((\w+),\s*0\)": r"(unsigned char)(unsigned long)\1",
    # Value::clear is a member; the bare call lost its owner.
    r"(?<![\w.>:])clear\((\w+)\)": r"cocos2d_Value_clear(\1)",
    # GLProgramCache::loadDefaultGLPrograms is called by bare name from init.
    r"(?<![\w.>:])loadDefaultGLPrograms\(self\)": "cocos2d_GLProgramCache_loadDefaultGLPrograms(self)",
    # Director::initMatrixStack is called by bare name from init. Its body is 0x83c354 (registered at 0x73c354).
    r"(?<![\w.>:])initMatrixStack\(self\)": "cocos2d_Director_initMatrixStack(self)",
    # Ref::autorelease is a Ghidra thunk through a GOT slot. Its body is 0x84f498 (cocos2d_Ref_autorelease).
    # The lookbehind keeps the qualified definition `cocos2d::Ref::autorelease(` out of the match.
    r"(?<![\w:])Ref::autorelease\(": "cocos2d_Ref_autorelease(",
    # AutoreleasePool::addObject is a member called from Ref::autorelease; its body is 0x837a00.
    r"(?<![\w:])AutoreleasePool::addObject\(": "cocos2d_AutoreleasePool_addObject(",
    # Ref::retain/release called by bare name resolve to the generated bodies at 0x84f464/0x84f474.
    # Without the rename they become variadic traps (__ZN3Ref6retainEz).
    r"(?<![\w:])Ref::retain\(": "cocos2d_Ref_retain(",
    r"(?<![\w:])Ref::release\(": "cocos2d_Ref_release(",
    # Static-destructor registration: process-lifetime singletons are never destroyed in this port, and the
    # destructor argument is a guest vaddr that must not reach the host's atexit list. lift_cxa_atexit (shim) ignores it.
    r"\b__cxa_atexit\(": "lift_cxa_atexit(",
    # Inlined libc++ vector::at range failure; the hand body in std_throw.cpp throws std::out_of_range.
    r"std::__vector_base_common<true>::__throw_out_of_range\(\)": 'FUN_003ea158("vector")',
    r"std::__basic_string_common<true>::__throw_out_of_range\(\)": 'FUN_003ea158("basic_string")',
    r"std::__basic_string_common<true>::__throw_length_error\(\)": "lift_unreachable()",
    # ss:: types are declared at top level (the namespace is flattened); keep ss::X::f( calls for the scope rule.
    r"\bss::(\w+)(?=\s*[*>,])": r"\1",
    # Value-type helpers hand-ported in lift/cocos_value_types_port.cpp.
    r"(?:cocos2d::)?\bRect::operator=\(": "cocos2d_Rect_assign(",
    r"(?:cocos2d::)?\bSize::operator=\(": "lift_assign_blob(",
    r"(?:cocos2d::)?\bPolygonInfo::operator=\(": "cocos2d_PolygonInfo_assign(",
    # Ghidra prints isnan as the NAN macro; libc++abi's __dynamic_cast walks the guest RTTI in the shim.
    r"\bNAN\(": "lift_isnan(",
    r"\b__dynamic_cast\(": "lift_dynamic_cast(",
    r"\bSsEffectBehavior::operator=\s*\(": "ss_SsEffectBehavior_assign(",
    # Inlined "std::string(lit) + str" for a log message: Ghidra prints the sret as the second argument.
    r'std::operator\+\(\(char \*\)("[^"]*"),\(char \*\)([^,]+),([^)]+)\)': r"lift_string_concat_cstr(\2, \1, \3)",
    # The first 8 bytes of a short std::string blob copied word-wise by an inlined vector<string>::push_back.
    r"CONCAT71\(uStack_\w+,\s*(local_\w+)\)": r"lift_load(&\1, 0, 8)",
    # fmov into a vector register (auVar = NEON_fmov(...)) replicates the lane; the scalar form stays NEON_fmov.
    r"\b(auVar\d+) = NEON_fmov\(": r"\1 = NEON_fmov_v(",
    # "(basic_string)n" stored into the first byte of a string blob is its short-form size byte.
    r"\(basic_string\)(?=\s*[\w(])": "(unsigned char)",
    r"\(basic_string\s*\n\s*\)": "(unsigned char)",
    r"std::__vector_base_common<true>::__throw_length_error\(\)": "lift_unreachable()",
    # The nested CHAR_DATA type is declared at top level in engine_stubs.h; in a type position (template argument,
    # cast) the owner qualifier goes. Calls (FontCharManager::CHAR_DATA::setAnchor) keep it for GAME_SCOPE_CALL.
    r"\bFontCharManager::CHAR_DATA(?=\s*[*>,)])": "CHAR_DATA",
    # Ghidra resolves the landing pad after an inlined libc++ __throw_out_of_range to a mid-function address inside
    # xpLibgpu::DrawSyncCallback. The call follows a noreturn throw, so it is unreachable.
    r"\bFUN_003decd0\(\)": "lift_unreachable()",
    # A deleting destructor calls the complete one as "~Cls_Cls(self)" after flattening; the D2 body is Cls_dtor.
    r"~((?:\w+_)?)(\w+)_\2\(": r"\1\2_dtor(",
    # Template free function (0x3cbf14: removeFromParent + release + null); the name must be a C identifier.
    r"\bforceDeleteCocosNode<cocos2d::Sprite>\(": "forceDeleteCocosNode_Sprite(",
    # CommonDialog::ADD_SSAE_DATA is a 16-byte nested record (StInfoSSAE*, int, int). CommonDialog is a sized blob,
    # so the nested type is flattened to a top-level CommonDialog_ADD_SSAE_DATA blob declared in engine_stubs.h.
    # The qualified form is renamed first so the bare-name rule cannot re-match the already-flattened identifier.
    r"\bCommonDialog::ADD_SSAE_DATA\b": "CommonDialog_ADD_SSAE_DATA",
    r"\bADD_SSAE_DATA\b": "CommonDialog_ADD_SSAE_DATA",
    # forceDeleteCocosNode<T> is a function template instantiation; flatten the angle-bracket name to an identifier.
    r"\bforceDeleteCocosNode<ScissorNode>": "forceDeleteCocosNode_ScissorNode",
}
SIZES_TSV = ROOT / "analysis" / "reachable_decomp_engine_object_sizes.tsv"
# Sizes above this are misparsed allocations (see Renderer in the sizes table).
MAX_PLAUSIBLE_SIZE = 0x10000
# Value types are never heap-allocated, so the allocation table misses them.
# Sizes come from the decompiled constructor and copy bodies that write the whole object:
# Size(float,float) at analysis/boot_decomp/0x83224c.c writes 8 bytes;
# Color4F() at analysis/boot_decomp/0x86033c.c writes 16 bytes;
# Mat4 copy ctor at analysis/boot_decomp/0x832778.c writes 64 bytes (offsets 0-0x3f);
# Value() at analysis/boot_decomp/0x858140.c writes 12 bytes (type tag at +8) in an 8-byte-aligned union, so 16.
# Data is assumed to be cocos2d-x 3.x's {byte *, ssize_t} on 64-bit: unverified against the engine headers.
DERIVED_SIZES = {"Size": 0x8, "Color4F": 0x10, "Mat4": 0x40, "Value": 0x10, "Data": 0x10,
                 "Vec2": 0x8, "Vec3": 0xc, "Vec4": 0x10, "Rect": 0x10, "Color4B": 0x4, "V3F_C4B_T2F": 0x18,
                 "V3F_C4B_T2F_Quad": 0x60}
# Game classes, sized from operator new(size) in their decompiled callers (DownloadScene::update, CCursor::Action)
# or the memset in their function-local-static constructors. Only the size matters: bodies address fields by byte offset.
# Nested element types that inlined libc++ vector growth needs complete: owner -> {nested: size}. Sizes come from
# the element stride in the vector's __push_back_slow_path (asr/lsl #5 for BUTTON_INFO at 0x3ca85c).
# Flattened names with several overloads: the vaddr the current callers need (checked against each call site's
# arguments). A new caller of a different overload must get a hand port; the incremental run reports the ambiguity.
BRIDGE_OVERLOADS = {
    "CSprSSBP_CSprSSBP": 0x2e4508,      # CSprSSBP(char const*, int): CommonDialogButtons ctor passes ("", int)
    "FontCharManager_CHAR_DATA_setEdge": 0x3ccfc4,    # setEdge(float, uint, bool): CHAR_DATA::setEdgeColor
    "FontCharManager_CHAR_DATA_setShadow": 0x3ccd40,  # setShadow(float, uint, int, bool): setShadowColor/ARGB
    # ss::CustomSprite::draw names its uniforms with std::string temporaries.
    "cocos2d_GLProgramState_setUniformFloat": 0x774178,    # (string const&, float)
    "cocos2d_GLProgramState_setUniformInt": 0x7742f4,      # (string const&, int)
    "cocos2d_GLProgramState_setUniformTexture": 0x7750c8,  # (string const&, Texture2D*)
    "cocos2d_Node_setAdditionalTransform": 0x702270,       # (Mat4 const*): ss::Player::setFrame passes nullptr
    # Arity-dispatched overload sets (argument count includes self / the output pointer).
    "cocos2d_GLProgram_createWithByteArrays": {2: 0x76a148, 3: 0x76a154},
    "cocos2d_Mat4_createScale": {2: 0x732dd0, 4: 0x732e04},
    "cocos2d_Mat4_createTranslation": {2: 0x7330e0, 4: 0x733114},
    "cocos2d_RenderTexture_initWithWidthAndHeight": {4: 0x710014, 5: 0x7100d0},
    "cocos2d_Sprite_createWithTexture": {1: 0x714528, 3: 0x7145bc},  # (Texture2D*) / (Texture2D*, Rect const&, bool)
    "cocos2d_Sprite_create": {0: 0x714974, 1: 0x714668},             # () / (std::string const&): CommonDialog::createBackGround
    "cocos2d_CustomCommand_init": {2: 0x76a068, 4: 0x76a064},         # (float) / (float, Mat4 const&, uint)
    "cocos2d_Renderer_addCommand": {2: 0x77d904, 3: 0x77d934},        # (RenderCommand*) / (RenderCommand*, int)
    "cocos2d_Node_setScale": {2: 0x6ff12c, 3: 0x6ff178},              # (float) / (float, float)
}
NESTED_ELEMENT_TYPES = {
    "CommonDialogButtons": {"BUTTON_INFO": 0x20},
}
GAME_OBJECT_SIZES = {
    "CommonDialog": 0x2f0, "CommonDialogWindowBase": 0x2f0, "bootpspScene": 0x18, "AppMain": 0x28,
    "StSaveData": 0x594, "CVPDataBase": 0xa68, "CSSBPManager": 0x2e0, "CJoyPad": 0x3c, "CCursor": 0x74,
    "Lib_GameCenterManager": 0x428, "Lib_MultiInput": 0x108, "Lib_ConnectProt": 0x5044,
}


def load_measured_sizes() -> dict:
    """Class -> size for classes whose allocations agree on one plausible size."""
    sizes = {}
    for line in SIZES_TSV.read_text().splitlines()[1:]:
        cls, size, _, all_sizes = line.split("\t")
        if cls.startswith("(") or "," in all_sizes:
            continue
        value = int(size, 16)
        if value <= MAX_PLAUSIBLE_SIZE:
            sizes[cls] = value
    for cls, value in DERIVED_SIZES.items():
        sizes.setdefault(cls, value)
    for cls, value in GAME_OBJECT_SIZES.items():
        sizes.setdefault(cls, value)
    sizes.setdefault("Color3B", COCOS_BLOB_SIZES["Color3B"])
    # Not in the binary's allocation table; libc++ std::string is 24 bytes (unverified here).
    sizes.setdefault("basic_string", 24)
    return sizes


def mangle_engine_name(qualified: str) -> str:
    return qualified.replace("::", "_")


def rewrite_std_strings(src: str) -> str:
    """Replaces each std::basic_string<...> template type with the lift_string blob."""
    out = []
    pos = 0
    while True:
        match = STD_STRING.search(src, pos)
        if not match:
            out.append(src[pos:])
            return "".join(out)
        depth = 0
        for end in range(match.end() - 1, len(src)):
            if src[end] == "<":
                depth += 1
            elif src[end] == ">":
                depth -= 1
                if depth == 0:
                    break
        out.append(src[pos : match.start()])
        out.append("lift_string")
        pos = end + 1


STACK_OBJECT_SIZE = {"lift_string": 0x18, "function": 0x28, "pair": 0x20, "pair_conflict": 0x20}
STACK_OBJECT_ARG = re.compile(r"\(\s*(lift_string|function|pair|pair_conflict)\s*\*\s*\)\s*&local_([0-9a-f]+)\b")
# A std::string returned through sret into a frame slot Ghidra typed as a byte: StringUtils::format's second
# argument and the inlined "literal + string" concatenation's first.
STACK_SRET_STRING_ARG = re.compile(
    r"(?:cocos2d::StringUtils::format\(\s*\"[^\"]*\"\s*,|lift_string_concat_cstr\()\s*&(?:local|\w*Stack)_([0-9a-f]+)\b")
# Frame slots are named local_<off> or <prefix>Stack_<off> (uStack_6f, puStack_60): both name the same frame.
STACK_LOCAL_DECL = re.compile(r"^[ \t]*([\w ]+?\s*\*?)\s*((?:local|\w*Stack)_([0-9a-f]+));[ \t]*\n", re.M)
# A string declared as a scalar local ("lift_string local_70;") anchors a 0x18-byte object too.
STACK_STRING_DECL = re.compile(r"^[ \t]*lift_string\s+(?:local|\w*Stack)_([0-9a-f]+);[ \t]*\n", re.M)
# Ghidra declares a string local as an array (e.g. "basic_string local_50 [16];") when it passes the
# address as a bare name. The object is one 0x18-byte string, not 16 strings.
STACK_ARRAY_DECL = re.compile(r"^[ \t]*lift_string\s+local_([0-9a-f]+)\s*\[\s*\d+\s*\];[ \t]*\n", re.M)


def rewrite_stack_objects(src: str) -> str:
    """Models a lift_string or std::function that Ghidra split into several stack locals.

    Ghidra names each stack slot by its frame offset, so a 0x18-byte string at local_90 also covers
    local_80 (+0x10), and a 0x28-byte std::function has local_90 at +0 and local_70 at +0x20.
    Those locals become views into one aligned buffer, so writes made by callees stay in the object.
    """
    anchors = {}
    for kind, name in STACK_OBJECT_ARG.findall(src):
        anchor = int(name, 16)
        anchors[anchor] = max(anchors.get(anchor, 0), STACK_OBJECT_SIZE[kind])
    array_bases = {int(name, 16) for name in STACK_ARRAY_DECL.findall(src)}
    for anchor in array_bases:
        anchors[anchor] = max(anchors.get(anchor, 0), STACK_OBJECT_SIZE["lift_string"])
    for name in STACK_STRING_DECL.findall(src) + STACK_SRET_STRING_ARG.findall(src):
        anchors[int(name, 16)] = max(anchors.get(int(name, 16), 0), STACK_OBJECT_SIZE["lift_string"])
    if not anchors:
        return src
    groups = []  # [base, size]: the object spans local_<base> up to local_<base - size + 1>
    for anchor in sorted(anchors, reverse=True):
        for group in groups:
            base, size = group
            if base - size < anchor <= base:
                group[1] = max(size, base - anchor + anchors[anchor])
                break
        else:
            groups.append([anchor, anchors[anchor]])
    declared = {int(m.group(3), 16): (m.group(1).strip(), m.group(2)) for m in STACK_LOCAL_DECL.finditer(src)}
    for base, size in groups:
        members = {n: t for n, (t, _) in declared.items() if base - size < n <= base}
        names = {n: name for n, (_, name) in declared.items() if base - size < n <= base}
        if base not in members and base not in array_bases:
            continue
        frame = f"frame_{base:x}"
        if base in array_bases:
            src = re.sub(
                rf"^[ \t]*lift_string\s+local_{base:x}\s*\[\s*\d+\s*\];[ \t]*\n",
                f"    alignas(8) unsigned char {frame}[{size:#x}];\n",
                src,
                count=1,
                flags=re.M,
            )
            src = re.sub(rf"&local_{base:x}\[0\]", f"((unsigned char *){frame})", src)
            src = re.sub(rf"\blocal_{base:x}\[0\]", f"((unsigned char *){frame})[0]", src)
            src = re.sub(rf"&local_{base:x}\b", f"((lift_string *){frame})", src)
            src = re.sub(rf"\blocal_{base:x}\b", f"((lift_string *){frame})", src)
        for n, t in members.items():
            name = names[n]
            decl = re.compile(rf"^[ \t]*[\w ]+?\s*\*?\s*{name};[ \t]*\n", re.M)
            if n == base:
                src = decl.sub(f"    alignas(8) unsigned char {frame}[{size:#x}];\n", src, count=1)
            else:
                src = decl.sub("", src, count=1)
            ptr_t = f"{t}*" if t.endswith("*") else f"{t} *"
            view = f"(({ptr_t})((char *){frame} + {base - n:#x}))"
            src = re.sub(rf"&{name}\b", view, src)
            # Ghidra's basic_string is one byte, so a by-value use of the string local reads its first byte.
            value = f"((unsigned char *){frame})[{base - n:#x}]" if t == "lift_string" else f"(*{view})"
            src = re.sub(rf"\b{name}\b", value, src)
    return src


def rewrite(source: str, engine_names: set, data_names: set, opaque_names: set, sized: dict) -> str:
    # The definition's namespace, read before the renames below flatten the header.
    any_owner = ANY_DEFINITION_OWNER.search(source)
    owner_namespace = any_owner.group(1).rsplit("::", 1)[0] if any_owner and "::" in any_owner.group(1) else None
    source = BARE_COCOS_POINTER.sub("cocos2d_Self", source)
    source = rewrite_typed_ptr_slot_reads(source)
    for pattern, replacement in IDENT_RENAMES.items():
        source = re.sub(pattern, replacement, source)
    source = rewrite_ref_data_args(source)
    source = rewrite_std_strings(source)
    # rewrite_std_strings leaves a const qualifier fused to the blob name.
    source = re.sub(r"\blift_stringconst\b", "const lift_string", source)
    source = LOCAL_PREFIX.sub(r"\1", source)
    source = rewrite_stack_objects(source)
    opaque_names.update(n for n in OPAQUE_TYPE.findall(source)
                        if n not in OPAQUE_TYPE_SKIP and not n.startswith(("std", "__")) and not OPAQUE_TYPE_TEMP.match(n))

    # By-value engine locals become fixed-size byte arrays. Ghidra writes them with
    # casts like "local = (EventCustom)0x16", which become 8-byte stores.
    byvalue = set()

    def decl_sub(match):
        cls, var = match.group(2), match.group(3)
        if cls not in sized:
            return match.group(0)
        byvalue.add(var)
        return f"{match.group(1)}alignas(8) unsigned char {var}[{sized[cls]:#x}];"

    source = DECL.sub(decl_sub, source)
    blob_arrays = {m.group(3): m.group(2) for m in DECL_ARRAY.finditer(source) if m.group(2) in sized}
    for var, cls in blob_arrays.items():
        # The blob array passed where the engine object is expected takes the object's pointer type.
        source = re.sub(rf"([(,]\s*){re.escape(var)}(?=\s*[,)])", rf"\1({cls} *){var}", source)
    # Ghidra has no size for these classes, so "Cls name [N]" is N bytes (one-byte elements), whatever N.
    source = DECL_ARRAY.sub(
        lambda m: f"{m.group(1)}alignas(8) unsigned char {m.group(3)}[{max(int(m.group(4)), 8):#x}];"
        if m.group(2) in sized or m.group(2) in opaque_names else m.group(0),
        source,
    )
    for var in byvalue:
        source = re.sub(rf"\(byte\)\s*{var}\b", f"(byte)lift_load(&{var}, 0, 1)", source)
        source = re.sub(
            rf"\b{var} = \((\w+)\)(0x[0-9a-fA-F]+|\d+);",
            lambda m: f"lift_store(&{var}, {m.group(2)});" if m.group(1) in sized else m.group(0),
            source,
        )
        source = re.sub(rf"\b{var} = ([^;\n]+);", rf"lift_store(&{var}, (uint64_t)(\1));", source)
        # A by-value class local that Ghidra treats as a one-byte flag (e.g. "CVar = this[0x48]")
        # is compared as a scalar; the blob buffer must be read as its first byte.
        source = re.sub(rf"(?<![&\w]){var}\s*(==|!=)", rf"lift_load(&{var}, 0, 1) \1", source)

    source = PARTIAL_READ.sub(r"lift_load(&\1, \2, \3)", source)
    source = BARE_DATA_READ.sub(r"= lift_load(&\1, 0, 8)", source)
    # PTR_vtable_x + offset is a vtable address: the slot at x holds the vtable's vaddr, so read the slot.
    # Other PTR_ labels name objects, so their address is taken.
    source = VTABLE_PTR_ARITH.sub(r"(*(unsigned char **)&\1) + ", source)
    source = ADDRESS_OF_DATA_PTR.sub(r"(*(unsigned char **)&\1) + ", source)
    source = DATA_PTR_INDEX.sub(r"(*(unsigned char **)&\1)[", source)
    # A bare PTR_ label as a call argument passes the pointer loaded from the slot (e.g. the guard object to
    # __cxa_guard_acquire, the singleton to a constructor).
    source = DATA_PTR_ARGUMENT.sub(r"\1lift_load(&\2, 0, 8)", source)
    source = CLASS_INDEXED_STORE.sub(r"*(unsigned char *)((char *)\1 + \2) = \3;", source)
    # lift_load returns uint64_t; cast it to the destination's declared type so pointer locals accept it.
    source = re.sub(r"(?<![*>.\w])\b(\w+) = (lift_load\(&)", r"\1 = (decltype(\1))\2", source)
    # "(*((T **)(frame + n))) = lift_load(...)" stores the loaded word into a typed pointer slot.
    source = re.sub(r"(\(\*\(\(([\w ]+\*)\*\)\([^;\n]*?\)\)\)) = (lift_load\()", r"\1 = (\2)\3", source)
    source = re.sub(r"(\*\(([\w ]+?\*)\*\)\([^;\n]*?\)) = lift_load\(&", r"\1 = (\2)lift_load(&", source)
    # "*(T **)(...) = ((unsigned char *)x) + n;" stores a byte-offset address into a typed pointer slot.
    source = re.sub(r"(\*\(([\w ]+?\*)\*\)\([^;\n]*?\)) = (\(\(unsigned char \*\)[^;\n]*;)", r"\1 = (\2)\3", source)
    # "p = ((unsigned char *)p) + n;" walks a typed pointer in bytes; keep its type.
    source = re.sub(r"\b(\w+) = \(\(unsigned char \*\)\1\) \+ ", r"\1 = (decltype(\1))(((unsigned char *)\1) + ", source)
    source = re.sub(r"(\b\w+ = \(decltype\(\w+\)\)\(\(\(unsigned char \*\)\w+\) \+ [^;\n]*)(;)", r"\1)\2", source)
    # "(byte)blob[0]" on a word-typed string blob is its first byte.
    source = re.sub(r"\(byte\)(\w+)\[0\]", r"(byte)(uintptr_t)\1[0]", source)
    source = rewrite_fcalls(source)
    source = forward_tail_thunk_args(source)
    source = rewrite_icalls(source)
    source = insert_missing_icall_receivers(source)
    source = rewrite_code_local_calls(source)
    source = fix_pointer_reads(source)
    source = cast_code_pointer_assigns(source)
    source = DATA_LABEL_CAST.sub(r"\1&\2", source)
    source = DATA_PTR_CAST.sub(r"\1lift_load(&\2, 0, 8)", source)
    source = DATA_LABEL_VALUE_CAST.sub(r"\1lift_load(&\2, 0, 8)", source)
    source = DATA_LABEL_OFFSET.sub(r"lift_load(&\1, 0, 8) + ", source)
    source = DATA_LABEL_INDEX.sub(r"((unsigned char *)lift_load(&\1, 0, 8))[", source)
    # "(&PTR_x)[i]" indexes a table of pointers starting at the slot.
    source = PTR_ADDRESS_INDEX.sub(r"((char **)&\1)[", source)
    source = DATA_LABEL_ARGUMENT.sub(r"\1lift_load_arg(&\2)", source)
    # Ghidra's split-register temporaries (_8_8_) are undeclared; the lane write is 8 bytes.
    source = re.sub(r"\(decltype\(_\d+_\d+_\)\)lift_load", "(uint64_t)lift_load", source)
    source = NEW_ASSIGN.sub(lambda m: f"{m.group(1)} = (decltype({m.group(1)}))lift_new(", source)
    # operator new(size, nothrow) carries a tag that lift_new does not take; the size is what matters.
    source = NOTHROW_NEW.sub(r"lift_new(\1)", source)

    def dtor_sub(match):
        cls = match.group(1)
        engine_names.add(f"cocos2d::{cls}::dtor")
        return f"cocos2d_{cls}_dtor("

    source = DTOR.sub(dtor_sub, source)

    def engine_sub(match):
        qualified = match.group(1)
        engine_names.add(qualified)
        return mangle_engine_name(qualified) + "("

    source = BARE_ENGINE_STATIC_CALL.sub(r"cocos2d::\1::\2(", source)
    source = ENGINE_CALL.sub(engine_sub, source)

    # cricocos2d::getResourcePath returns a std::string through sret; Ghidra declares the temporary with the
    # namespace as its type and a 16-byte size. It is a 24-byte libc++ string blob.
    source = re.sub(r"\bcricocos2d (\w+) \[16\];", r"alignas(8) unsigned char \1[24];", source)
    # Engine headers are already flattened here, so the owner captured on entry stands in for them.
    owner = GAME_DEFINITION_OWNER.search(source) or any_owner
    if owner and owner.group(1).split("::")[0] != "std":
        cls = owner.group(1)
        is_game = cls.split("::")[0] != "cocos2d"

        def bare_self_sub(match):
            name = match.group(1)
            if name in BARE_SELF_CALL_KEEP or name.startswith(("lift_", "FUN_", "cocos2d_", "std", "__", "NEON_")):
                return match.group(0)
            return f"{cls}::{name}("

        # Engine bodies only get the symbol-checked resolution below: their bare calls may be hand-ported names.
        if is_game:
            source = BARE_SELF_CALL.sub(bare_self_sub, source)
        # Bare calls to statics/free functions of the owner's class or namespace (ss::Player::create, ss::IdentityMatrix):
        # Ghidra omits the qualifier inside the namespace. Resolved against the flattened ELF symbol names.
        known = load_flattened_symbols()
        head_part, brace, body_part = source.partition("{")

        def bare_call_sub(match):
            name = match.group(1)
            if name in BARE_SELF_CALL_KEEP or name in C_KEYWORDS or name in OPAQUE_TYPE_SKIP or name.startswith(
                    ("lift_", "FUN_", "cocos2d_", "std", "__", "NEON_", "LAB_", "thunk_")):
                return match.group(0)
            for scope in (cls, cls.rsplit("::", 1)[0] if "::" in cls else None):
                if scope and mangle_engine_name(f"{scope}::{name}") in known:
                    if scope.startswith("cocos2d"):
                        # Engine calls were flattened before this point; flatten this one directly.
                        engine_names.add(f"{scope}::{name}")
                        return mangle_engine_name(f"{scope}::{name}") + "("
                    return f"{scope}::{name}("
            return match.group(0)

        body_part = re.sub(r"(?<![\w:.>&~])([A-Za-z_]\w*)\(", bare_call_sub, body_part)
        source = head_part + brace + body_part

    def game_scope_sub(match):
        qualified = match.group(1)
        parts = qualified.split("::")
        if parts[-1].startswith("~"):
            qualified = "::".join(parts[:-1]) + "::dtor"
        # Inside a namespace Ghidra prints sibling classes unqualified (SsEffectBehavior::~SsEffectBehavior in
        # ss::SsEffectNode::~SsEffectNode); the namespaced name is the one the ELF defines.
        if owner_namespace and owner_namespace != "std" \
                and mangle_engine_name(qualified) not in load_flattened_symbols() \
                and mangle_engine_name(f"{owner_namespace}::{qualified}") in load_flattened_symbols():
            qualified = f"{owner_namespace}::{qualified}"
        engine_names.add(qualified)
        return mangle_engine_name(qualified) + "("

    source = GAME_SCOPE_CALL.sub(game_scope_sub, source)

    def data_sub(match):
        data_names.add(match.group(1))
        return match.group(1)

    source = CODE_ADDRESS.sub(r"lift_code_addr(\1)", source)
    source = FUNCTION_ADDRESS_VALUE.sub(r"\1lift_code_addr((const void *)\2);", source)
    source = DATA_SYMBOL.sub(data_sub, source)
    # Globals Ghidra names by their ELF symbol (no DAT_/PTR_ prefix) resolve to their data-image address.
    named = named_object_symbols()
    for ident in set(re.findall(r"(?<![\w.>])&?\b([A-Za-z_]\w*)\b", source)):
        if ident in named and not re.search(rf"\b{re.escape(ident)}\s*\(", source):
            data_names.add(f"{ident}@{named[ident]:#x}")
    # Members of classes with no declaration become free functions, so `self` stays a parameter.
    source = OWN_CLASS_MEMBER.sub(
        lambda m: f"{m.group(1)}_{'dtor_' if m.group(2) else ''}{m.group(3)}", source
    )
    source = erase_bare_template_pointers(source)
    return source


def erase_bare_template_pointers(source: str) -> str:
    """Ghidra drops the std:: qualifier inside std scopes; pointers to those types become void *."""
    out = []
    pos = 0
    while True:
        match = BARE_TEMPLATE.search(source, pos)
        if not match:
            out.append(source[pos:])
            break
        end = match.end()
        if end < len(source) and source[end] == "<":
            depth = 0
            k = end
            while k < len(source):
                if source[k] == "<":
                    depth += 1
                elif source[k] == ">":
                    depth -= 1
                    if depth == 0:
                        break
                k += 1
            end = k + 1
        if re.match(r"\s*\*", source[end:]):
            out.append(source[pos:match.start()])
            out.append("void")
        else:
            out.append(source[pos:end])
        pos = end
    return "".join(out)


def byte_address_incomplete_pointers(text: str, sized: dict) -> str:
    """Ghidra scales `p + N` by the type's size; for types it could not size (size 1), N is a byte offset."""
    types_of: dict = {}
    for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\*\s*(\w+)\s*[,;)=]", text):
        types_of.setdefault(m.group(2), set()).add(m.group(1))
    names = []
    for var, types in types_of.items():
        if len(types) != 1:
            continue
        (typ,) = types
        if typ[0].isupper() or typ == "cocos2d_Self":
            names.append(var)
    if not names:
        return text
    alternation = "|".join(re.escape(n) for n in sorted(names, key=len, reverse=True))
    return re.sub(
        rf"(?<![\w.>])({alternation})\s*\+\s*(?=[\w(])",
        lambda m: f"((unsigned char *){m.group(1)}) + ",
        text,
    )


# A statement "Class::Class(obj);" is a constructor call on an existing object. Parsed as-is it declares
# a variable named "obj" and collides with the local. Classes with a registered constructor body are
# called by vaddr, since their stub names are variadic. Other classes are opaque blobs with no modeled
# constructor, so the call is dropped and the object is kept as an unused reference. The vaddrs are the
# constructor bodies at Ghidra 0x8xxxxx (vaddr = Ghidra - 0x100000), not the 0x3xxxxx thunks.
CTOR_ON_OBJECT = re.compile(r"^(\s*)(\w+)::\2\s*\(\s*(\w+)\s*\)\s*;", re.MULTILINE)
CTOR_BODY_VADDR = {
    "Renderer": 0x77CE64,  # renderer_ctor.cpp
    "TextureCache": 0x787ABC,  # generated/0x887abc.c
    "Scheduler": 0x74FED8,  # generated/0x84fed8.c
    "ActionManager": 0x7B7CA8,  # generated/0x8b7ca8.c
    "GLView": 0x72D490,  # generated/0x82d490.c
    "EventDispatcher": 0x740338,  # event_dispatcher_port.cpp
    "EventListener": 0x7D5CE4,  # generated/0x8d5ce4.c
}


def _ctor_on_object(m: re.Match) -> str:
    cls = m.group(2)
    if cls in CTOR_BODY_VADDR:
        return f"{m.group(1)}lift_fcall(0x{CTOR_BODY_VADDR[cls]:x}UL, (void *){m.group(3)});"
    return f"{m.group(1)}(void){m.group(3)};"


def rewrite_ctor_on_object(text: str) -> str:
    return CTOR_ON_OBJECT.sub(_ctor_on_object, text)


# libc++ logic_error is not a modeled blob; construct it in place with placement new.
LOGIC_ERROR_CTOR = re.compile(r"std::logic_error::logic_error\s*\(\s*(\w+)\s*,\s*(\w+)\s*\)\s*;")
LOGIC_ERROR_TYPE = re.compile(r"(?<![:\w])logic_error\b")


def rewrite_logic_error(text: str) -> str:
    text = LOGIC_ERROR_CTOR.sub(r"new (\1) std::logic_error(\2);", text)
    return LOGIC_ERROR_TYPE.sub("std::logic_error", text)


# Ghidra names the libc setjmp buffer __jmp_buf_tag. Map it to jmp_buf: a jmp_buf local is passed to
# setjmp by name, and a jmp_buf pointer (png_set_longjmp_fn result) is dereferenced.
JMP_BUF_PTR_DECL = re.compile(r"__jmp_buf_tag \*(\w+)")
SETJMP_ADDR_LOCAL = re.compile(r"setjmp\(&(\w+)\)")


def rewrite_jmp_buf(text: str) -> str:
    if "__jmp_buf_tag" in text:
        ptr_names = set(JMP_BUF_PTR_DECL.findall(text))
        text = JMP_BUF_PTR_DECL.sub(r"jmp_buf *\1", text)
        text = re.sub(r"\(__jmp_buf_tag \*\)", "(jmp_buf *)", text)
        text = SETJMP_ADDR_LOCAL.sub(r"setjmp(\1)", text)
        for name in ptr_names:
            text = re.sub(rf"setjmp\({name}\)", f"setjmp(*{name})", text)
        text = re.sub(r"\b__jmp_buf_tag\b", "jmp_buf", text)
    # longjmp takes the jmp_buf itself; Ghidra passes its address, which is the same storage.
    # Runs after the type rename so the cast it matches is already jmp_buf *.
    return re.sub(r"longjmp\(\(jmp_buf \*\)\(([^()]+)\),", r"longjmp(*(jmp_buf *)(\1),", text)


# *PTR_name_XXXXXXXX: Ghidra uses two meanings for PTR_ labels. If the file also takes &PTR_name, the label is
# an object and *PTR_name is its first byte. Otherwise the pointer slot at XXXXXXXX holds a vaddr, and the
# byte is at that vaddr.
PTR_SLOT_DEREF = re.compile(r"\*(PTR_\w+_([0-9a-f]{8}))\b")


PTR_SLOT_STORE = re.compile(r"^(\s*)(PTR_\w+_[0-9a-f]{8}) = (.+);$", re.M)
DATA_POINTER_STORE = re.compile(r"^(\s*)(DAT_[0-9a-f]{8}) = (\(\w+ \*\))([^;]+);", re.M)


def cast_data_pointer_stores(text: str) -> str:
    """Stores a pointer into a DAT_ slot as 8 bytes, matching the 8-byte lift_load reads of that slot."""
    return DATA_POINTER_STORE.sub(
        lambda m: f"{m.group(1)}*(uint64_t *)&{m.group(2)} = (uint64_t)({m.group(3)}{m.group(4)});", text
    )


DATA_SINGLETON_NULL_COMPARE = re.compile(r"\b(DAT_[0-9a-f]{8}) (==|!=) \(([\w:]+ \*)\)0x0")


PTR_S_BYTE_READ = re.compile(r"(?<![\w)])\*(PTR_s_\w+)")
PTR_S_ADDRESS_ADD = re.compile(r"\(&(PTR_s_\w+)\)\s*\+")


def rewrite_ptr_s_value_reads(text: str) -> str:
    """A PTR_s_ slot holds the host address of its static object, so reads of the object go through it.

    "*(T *)&PTR_s_x" is never Ghidra output; by this point it is only the slot load ADDRESS_OF_DATA_PTR emitted
    ("(*(unsigned char **)&PTR_x) + off"), which must not be loaded twice.
    """
    text = PTR_S_BYTE_READ.sub(r"(*(unsigned char *)lift_load(&\1, 0, 8))", text)
    return PTR_S_ADDRESS_ADD.sub(r"((char *)lift_load(&\1, 0, 8)) +", text)


# *(T *)PTR_x reads a T through the address stored in slot x (a data variable), so it loads the slot first.
# Stores, function-pointer slots, vtables, and labels that name objects keep their existing lowering.
TYPED_PTR_SLOT_READ = re.compile(
    r"\*\((?!code\b|void\b)([A-Za-z_][\w ]*?\s*\*+)\)PTR_(?!s_|vtable_|__stack_chk_guard)(\w+_[0-9a-f]{8})\b(?!\s*=(?!=))"
)


def rewrite_typed_ptr_slot_reads(text: str) -> str:
    object_labels = set(re.findall(r"&(PTR_\w+_[0-9a-f]{8})\b", text))

    def sub(m: re.Match) -> str:
        label = f"PTR_{m.group(2)}"
        if label in object_labels:
            return m.group(0)
        return f"*({m.group(1)})lift_load(&{label}, 0, 8)"

    return TYPED_PTR_SLOT_READ.sub(sub, text)


# A DAT_ global used as a Ref argument is a pointer value. DAT_ is a byte lvalue, so load its 8 bytes.
REF_DATA_ARG = re.compile(
    r"(cocos2d_Ref_(?:retain|release)\()(?:\(Ref \*\))?(DAT_[0-9a-f]{8})\)"
)


def rewrite_ref_data_args(text: str) -> str:
    return REF_DATA_ARG.sub(r"\1(Ref *)lift_load(&\2, 0, 8))", text)


def rewrite_data_pointer_singletons(text: str) -> str:
    """Treats a DAT_ slot compared against a typed null as an 8-byte pointer singleton. Body only."""
    head, sep, body = text.partition("{")
    if not sep:
        return text
    types = {}
    for m in DATA_SINGLETON_NULL_COMPARE.finditer(body):
        types.setdefault(m.group(1), m.group(3))
    for name, ty in types.items():
        body = re.sub(
            rf"\b{name} (==|!=) \({re.escape(ty)}\)0x0",
            lambda m, name=name, ty=ty: f"({ty})lift_load(&{name}, 0, 8) {m.group(1)} ({ty})0x0",
            body,
        )
        body = re.sub(rf"\breturn {name};", f"return ({ty})lift_load(&{name}, 0, 8);", body)
        body = re.sub(
            rf"^(\s*){name} = (\w+);",
            rf"\1*(uint64_t *)&{name} = (uint64_t)\2;",
            body,
            flags=re.M,
        )
    return head + sep + body


SELF_OFFSET_PTR_COMPARE = re.compile(r"(\(\(unsigned char \*\)\w+\) \+ 0x[0-9a-f]+) (==|!=) (\w+)(?=[;) ])")
PTR_LABEL_ADDR_LOCAL = re.compile(r"^(\s*)(\w+) = &(PTR_\w+_[0-9a-f]{8});", re.M)


VOID_SLOT_STORE = re.compile(r"^(\s*)(\w+\[[^\]\n]+\]) = (pvVar\d+);", re.M)


def cast_void_slot_stores(text: str) -> str:
    """Stores a void * local into an 8-byte integer slot as its address value. Body only."""
    head, sep, body = text.partition("{")
    if not sep:
        return text
    body = VOID_SLOT_STORE.sub(lambda m: f"{m.group(1)}{m.group(2)} = (uint64_t)(uintptr_t){m.group(3)};", body)
    return head + sep + body


IMAGE_FLAG_LOCAL_COMPARE = re.compile(r"\b(IVar\d+) (==|!=) \(Image\)0x0\b")
IMAGE_SELF_FIELD_COMPARE = re.compile(r"\bself\[(0x[0-9a-f]+|\d+)\] (==|!=) \(Image\)0x0\b")
IMAGE_SELF_FIELD_STORE = re.compile(r"\bself\[(0x[0-9a-f]+|\d+)\](\s*=(?!=))")
IMAGE_SELF_FIELD_READ = re.compile(r"\bself\[(0x[0-9a-f]+|\d+)\]")
SENTINEL_DAT_COMPARE = re.compile(r"\(undefined8 \*\*\)(\w+) == &(DAT_\w+)")


def _image_field(offset: str) -> str:
    return f"(*(uint64_t *)(((unsigned char *)self) + {offset}))"


def rewrite_image_flags_and_sentinels(text: str) -> str:
    """Body-only. Ghidra types some 8-byte flags as `Image` and compares tree sentinels to DAT addresses."""
    head, sep, body = text.partition("{")
    if not sep or not re.search(r"\bImage \*self\b", head):
        return text
    body = IMAGE_SELF_FIELD_COMPARE.sub(lambda m: f"{_image_field(m.group(1))} {m.group(2)} 0", body)
    body = IMAGE_SELF_FIELD_STORE.sub(lambda m: f"{_image_field(m.group(1))}{m.group(2)}", body)
    body = IMAGE_SELF_FIELD_READ.sub(lambda m: _image_field(m.group(1)), body)
    body = IMAGE_FLAG_LOCAL_COMPARE.sub(r"lift_load(&\1, 0, 8) \2 0", body)
    body = SENTINEL_DAT_COMPARE.sub(r"(undefined8 **)\1 == (undefined8 **)&\2", body)
    return head + sep + body




BYTE_SELF_FIELD_READ = re.compile(r"\(byte\)self\[(0x[0-9a-f]+|\d+)\]")
VALUE_FIRST_BYTE = re.compile(r"\(byte\)\*self\b|\*self (!=|==) \(Value\)0x0\b")


def rewrite_value_first_byte_reads(text: str) -> str:
    """Body-only. Ghidra's *self on a Value * is the first byte of its union payload."""
    head, sep, body = text.partition("{")
    if not sep or not re.search(r"\bValue \*self\b", head):
        return text
    body = VALUE_FIRST_BYTE.sub(
        lambda m: "*(unsigned char *)self" if m.group(1) is None else f"*(unsigned char *)self {m.group(1)} 0",
        body,
    )
    return head + sep + body


def rewrite_class_byte_field_reads(text: str) -> str:
    """Body-only. Ghidra's (byte)self[N] is a byte offset into a class-typed self."""
    head, sep, body = text.partition("{")
    if not sep or not re.search(r"\w+ \*self\b", head):
        return text
    body = BYTE_SELF_FIELD_READ.sub(lambda m: f"((unsigned char *)self)[{m.group(1)}]", body)
    return head + sep + body


BARE_LABEL_RETURN = re.compile(r"^(\s*)return (PTR_\w+_[0-9a-f]{8});", re.M)
SHADER_PRECISION_LITERAL = re.compile(r'\(char \*\)\("(precision (?:highp|mediump) float)\);')


def rewrite_shader_precision_literals(text: str) -> str:
    """Ghidra prints the shader precision prefix as \"(char *)(\"precision highp float);\" but the binary holds \"precision highp float;\"."""
    return SHADER_PRECISION_LITERAL.sub(lambda m: f'(char *)"{m.group(1)};', text)


LIFT_STRING_STD_QUALIFIER = re.compile(r"\bstd::\s*(lift_string_\w+)")


def rewrite_lift_string_std_qualifier(text: str) -> str:
    """Body-only. Ghidra splits the namespace from shim names that are not in std."""
    head, sep, body = text.partition("{")
    if not sep:
        return text
    body = LIFT_STRING_STD_QUALIFIER.sub(r"\1", body)
    return head + sep + body


# Ghidra stores a steady_clock time_point as its integer count, and calls a trivially copyable
# class's operator= as a static function on two object pointers.
STEADY_CLOCK_NOW = re.compile(r"std::chrono::steady_clock::now\(\)")
SIZE_OPERATOR_ASSIGN = re.compile(r"\bSize::operator=\(\(Size \*\)\((.*?)\),\(Size \*\)(&\w+)\);")


def rewrite_clock_and_size_assign(text: str) -> str:
    """Body-only. Stores the clock count, and copies Size through its pointers."""
    head, sep, body = text.partition("{")
    if not sep:
        return text
    body = STEADY_CLOCK_NOW.sub("std::chrono::steady_clock::now().time_since_epoch().count()", body)
    body = SIZE_OPERATOR_ASSIGN.sub(r"*(Size *)(\1) = *(Size *)\2;", body)
    return head + sep + body


# String and unknown-data labels are macros for one byte, so indexing one needs its address.
LABEL_ARRAY_INDEX = re.compile(r"(?<![&\w])((?:_UNK_|s_)\w+)\[")


def rewrite_label_array_indexing(text: str) -> str:
    """Body-only. Indexes a label through its address, e.g. s_x[7] becomes (&s_x)[7]."""
    head, sep, body = text.partition("{")
    if not sep:
        return text
    body = LABEL_ARRAY_INDEX.sub(r"(&\1)[", body)
    return head + sep + body



def rewrite_bare_label_returns(text: str) -> str:
    """Body-only. A bare PTR_ object label returned from a pointer-returning function is the object's address."""
    head, sep, body = text.partition("{")
    if not sep or not re.search(r"\*\s*\w+\s*\(", head):
        return text
    body = BARE_LABEL_RETURN.sub(lambda m: f"{m.group(1)}return (undefined *)&{m.group(2)};", body)
    return head + sep + body


# Ghidra types some locals undefined8 * and others undefined1 *; C++ rejects relational compares between them.
PUVAR_LHS_COMPARE = re.compile(r"(?<!\(void \*\))(?<!\*)\b(puVar\d+) (<=?|>=?) ")
PUVAR_RHS_COMPARE = re.compile(r"((?:<=?|>=?) )(?<!\(void \*\))\b(puVar\d+)\b(?! [+-])")


def rewrite_pointer_compares_and_labels(text: str) -> str:
    """Casts self-offset compares to void * and PTR_ label addresses to the declared undefined ** type. Body only."""
    head, sep, body = text.partition("{")
    if not sep:
        return text
    body = SELF_OFFSET_PTR_COMPARE.sub(lambda m: f"(void *)({m.group(1)}) {m.group(2)} (void *){m.group(3)}", body)
    body = PUVAR_LHS_COMPARE.sub(lambda m: f"(void *){m.group(1)} {m.group(2)} ", body)
    body = PUVAR_RHS_COMPARE.sub(lambda m: f"{m.group(1)}(void *){m.group(2)}", body)
    undef_pp_locals = set(re.findall(r"undefined \*\*\s*(\w+)\b", head + body))

    body = PTR_LABEL_ADDR_LOCAL.sub(
        lambda m: f"{m.group(1)}{m.group(2)} = (undefined **)&{m.group(3)};" if m.group(2) in undef_pp_locals else m.group(0),
        body,
    )
    return head + sep + body


def rewrite_ptr_slot_derefs(text: str, data_names: set) -> str:
    object_labels = set(re.findall(r"&(PTR_\w+_[0-9a-f]{8})\b", text))

    def store(m: re.Match) -> str:
        if m.group(2) in HAND_PORTED_DATA or m.group(2) not in data_names:
            return m.group(0)
        return f"{m.group(1)}*(uint64_t *)&{m.group(2)} = (uint64_t)({m.group(3)});"
    text = PTR_SLOT_STORE.sub(store, text)

    def sub(m: re.Match) -> str:
        if m.group(1) in HAND_PORTED_DATA or m.group(1) not in data_names:
            return m.group(0)
        if m.group(1) in object_labels:
            return m.group(1)
        return f"LIFT_DATA_PTR_BYTE({int(m.group(2), 16) - GHIDRA_TO_VADDR:#x})"
    return PTR_SLOT_DEREF.sub(sub, text)


# A derived constructor calls its base constructor on self. The base body is cocos2d_Ref_Ref (0x84f440),
# which sets the reference count, so the call must stay.
REF_BASE_CTOR = re.compile(r"\bRef::Ref\(\(Ref \*\)(\w+)\);")


def rewrite_ref_base_ctor(text: str) -> str:
    return REF_BASE_CTOR.sub(r"cocos2d_Ref_Ref((Ref *)\1);", text)


# Ref::release tail-calls the deleting destructor through the vtable slot with `self` as its receiver.
# Ghidra drops that argument, so the destructor would receive a stale register value.
REF_RELEASE_DTOR_CALL = re.compile(
    r"(lift_icall\(\(void \*\)\(\*\(long \*\)\(\(unsigned char \*\)self\) \+ 8\))\);"
)


def rewrite_ref_release_receiver(text: str) -> str:
    if "void __thiscall cocos2d_Ref_release(Ref *self)" not in text:
        return text
    return REF_RELEASE_DTOR_CALL.sub(r"\1, self);", text)


# StateBlock::create runs the Ref base constructor, which Ghidra drops to "(void)self;". Ghidra also stores
# the one-byte flags with 8-byte writes, and the write at +0xe clobbers the 0x201 word at +0x10.
STATE_BLOCK_BYTE_STORE = re.compile(r"\*\(uint64_t \*\)\(\(char \*\)\(\(unsigned char \*\)self\) \+ (0x14|0xe|0x28)\) = (0x[01]);")


def rewrite_state_block_create(text: str) -> str:
    if "Ref * cocos2d_RenderState_StateBlock_create(void)" not in text:
        return text
    text = text.replace("(void)self;", "lift_fcall(0x74f440UL, (void *)self);", 1)
    return STATE_BLOCK_BYTE_STORE.sub(lambda m: f"*(unsigned char *)(((unsigned char *)self) + {m.group(1)}) = {int(m.group(2), 16)};", text)


# Director::init stores the scheduled functor's captured ActionManager at +0x8, which Ghidra drops.
DIRECTOR_FUNCTOR_VTABLE_STORE = re.compile(
    r"^(\s*)(\(\*\(\(undefined \*\*\)\(\(char \*\)frame_90 \+ 0x0\)\)\) = \(\*\(unsigned char \*\*\)&PTR_vtable_00bc5e50\) \+ 0x10;)$",
    re.MULTILINE,
)


def rewrite_director_init_functor_capture(text: str) -> str:
    if "cocos2d_Director_init(Director *self)" not in text:
        return text
    return DIRECTOR_FUNCTOR_VTABLE_STORE.sub(
        lambda m: f"{m.group(0)}\n{m.group(1)}*(ActionManager **)((char *)frame_90 + 0x8) = pAStack_88;", text
    )


# Ghidra drops the owner of a base-constructor call, leaving "FileUtils(this);". Each class has a real
# constructor body that initializes its fields, so the call is rewritten to that body, not dropped.
ENGINE_BASE_CTORS = {
    "FileUtils": "cocos2d_FileUtils_FileUtils",
    "Director": "cocos2d_Director_Director",
    "Configuration": "cocos2d_Configuration_Configuration",
    "FrameBuffer": "cocos2d_experimental_FrameBuffer_FrameBuffer",
    "GLProgramState": "cocos2d_GLProgramState_GLProgramState",
    "RenderTexture": "cocos2d_RenderTexture_RenderTexture",
}
BARE_ENGINE_CTOR = re.compile(r"^(\s*)(" + "|".join(ENGINE_BASE_CTORS) + r")\((\w+)\);", re.MULTILINE)


def rewrite_bare_engine_ctor(text: str) -> str:
    return BARE_ENGINE_CTOR.sub(lambda m: f"{m.group(1)}{ENGINE_BASE_CTORS[m.group(2)]}(({m.group(2)} *){m.group(3)});", text)


# Ghidra prints intra-class member calls without their owner. The owner comes from a cast on the
# first argument, or from the enclosing function's "self" type when the argument is self.
BARE_MEMBER_CALL = re.compile(r"(?<![\w:.>])(clear|init|removeUpdateFromHash)\(\s*(\(\w+ \*\))?(self\b)?")


def rewrite_bare_member_calls(text: str) -> str:
    self_type = re.search(r"\b(\w+) \*self\b", text)

    def qualify(m: re.Match) -> str:
        name, cast, selfarg = m.group(1), m.group(2), m.group(3)
        if cast:
            owner = cast[1 : cast.index(" ")]
        elif selfarg and self_type:
            owner = self_type.group(1)
        else:
            return m.group(0)
        return f"cocos2d_{owner}_{name}({cast or ''}{selfarg or ''}"

    return BARE_MEMBER_CALL.sub(qualify, text)


# cacheEnv has one owner in the reachable set (cocos2d::JniHelper), and its JavaVM argument
# is not a cast on self, so BARE_MEMBER_CALL cannot infer the owner.
BARE_JNIHELPER_CALL = re.compile(r"(?<![\w:.>])cacheEnv\(")


PTHREAD_GETSPECIFIC_ASSIGN = re.compile(r"(\w+) = pthread_getspecific\(")


FLAG_BYTE_CLASSES = "StateBlock|Scene|Renderer|EventDispatcher|Scheduler"
FLAG_BYTE_ACCESS = re.compile(r"\bself\[(0x[0-9a-f]+|\d+)\](\s*(?:=(?!=)|!=|==)\s*)\((?:" + FLAG_BYTE_CLASSES + r")\)")


def rewrite_state_block_setters(text: str) -> str:
    """Accesses a one-byte flag field on a forward-only or blob-sized engine object as a byte.

    The engine objects cannot be subscripted or cast to the class type, so the flag is read and written as a byte.
    """
    if not re.search(r"\b(?:" + FLAG_BYTE_CLASSES + r") \*self\b", text):
        return text
    return FLAG_BYTE_ACCESS.sub(r"((byte *)self)[\1]\2(byte)", text)


def rewrite_jnihelper_calls(text: str) -> str:
    # pthread_getspecific returns void*. Its assignments are typed by the local they fill.
    text = PTHREAD_GETSPECIFIC_ASSIGN.sub(r"\1 = (decltype(\1))pthread_getspecific(", text)
    return BARE_JNIHELPER_CALL.sub("cocos2d_JniHelper_cacheEnv(", text)


# Engine classes that stay forward-only (no sized layout) cannot be named in a call. Their methods
# are opaque C stubs in engine_stubs.h, so the call goes to that symbol.
FORWARD_ONLY_OWNERS = {
    "RenderState::StateBlock": "RenderState_StateBlock",
    "StateBlock": "RenderState_StateBlock",
    "RenderState": "RenderState",
    "PoolManager": "PoolManager",
    "FileUtilsAndroid": "FileUtilsAndroid",
    "GLProgramCache": "GLProgramCache",
    "Event": "Event",
    "Data": "Data",
}
FORWARD_ONLY_STATIC_CALL = re.compile(
    r"\b(RenderState::StateBlock|StateBlock|RenderState|PoolManager|FileUtilsAndroid|GLProgramCache|Event|Data)::(\w+)\("
)


def _split_top_level_args(args: str) -> list:
    parts, depth, start = [], 0, 0
    for i, c in enumerate(args):
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif c == "," and depth == 0:
            parts.append(args[start:i].strip())
            start = i + 1
    parts.append(args[start:].strip())
    return parts


def _rewrite_calls(text: str, head: re.Pattern, build) -> str:
    """Rewrites each call matched by `head` (which ends at its opening paren). `build` returns None to keep the call."""
    out, pos = [], 0
    while True:
        m = head.search(text, pos)
        if not m:
            break
        depth, i = 0, m.end() - 1
        while True:
            if text[i] == "(":
                depth += 1
            elif text[i] == ")":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        repl = build(m, _split_top_level_args(text[m.end() : i]))
        if repl is None:
            out.append(text[pos : i + 1])
        else:
            out.append(text[pos : m.start()])
            out.append(repl)
        pos = i + 1
    out.append(text[pos:])
    return "".join(out)


EXPLICIT_DTOR_HEAD = re.compile(r"\b(\w+)::\s*~\s*\1\s*\(")
VECTOR_FN_ELEMENT = "std::function<void()>"
VECTOR_FN_HEAD = re.compile(
    rf"std::\s*vector<{re.escape(VECTOR_FN_ELEMENT)},\s*std::allocator<{re.escape(VECTOR_FN_ELEMENT)}>>::\s*(\w+)\("
)
VOID_PTR_CAST = re.compile(r"^\(\s*void\s*\*\s*\)\s*(.*)$", re.S)


def rewrite_explicit_member_calls(text: str) -> str:
    """Turns X::~X((X *)p) and vector::method((void *)p, ...) into calls on an object at p."""

    def build_dtor(m, args):
        if len(args) != 1:
            return None
        return f"({args[0]})->~{m.group(1)}()"

    def build_vector(m, args):
        cast = VOID_PTR_CAST.match(args[0]) if args else None
        if not cast:
            return None
        vector_type = f"std::vector<{VECTOR_FN_ELEMENT}>"
        return f"(({vector_type} *)({cast.group(1)}))->{m.group(1)}({', '.join(args[1:])})"

    text = _rewrite_calls(text, EXPLICIT_DTOR_HEAD, build_dtor)
    return _rewrite_calls(text, VECTOR_FN_HEAD, build_vector)


def rewrite_nested_event_types(text: str) -> str:
    # EventListenerVector and DirtyFlag are declared at namespace scope in engine_stubs.h, not as members.
    # Only the body is rewritten: the signature keeps its qualifier so the out-of-class skip check still sees it.
    head, sep, body = text.partition("{")
    return head + sep + NESTED_EVENT_TYPE.sub(r"\1", body)


LIST_ENTRY_BYTE_STORE = re.compile(r"\(\*\(_listEntry \*\*\)(\([^;()]*\)|[^;()]*)\)\[(0x[0-9a-f]+|\d+)\] = \(_listEntry\)")


def rewrite_list_entry_byte_stores(text: str) -> str:
    """Writes the flag byte of a _listEntry (an incomplete Ghidra type) at its byte offset."""
    return LIST_ENTRY_BYTE_STORE.sub(r"((byte *)(*(_listEntry **)\1))[\2] = (byte)", text)


VALUE_SCALAR_STORE = re.compile(r"\*(\w+) = \(Value\)([^;]+);")
VALUE_ZERO_COMPARE = re.compile(r"\*(\w+) == \(Value\)0x0\b")
# An 8-byte pointer-slot read compared against a pointer variable needs the variable's pointer type.
POINTER_SLOT_COMPARE = re.compile(r"\b(\w+) (!=|==) lift_load\((&[^,()]+), 0, 8\)")
VECTOR_SLOW_PUSH_BACK = re.compile(
    r"std::\s*vector<\s*([^<>,]+?)\s*,\s*std::allocator<[^>]*>\s*>\s*::\s*__push_back_slow_path<[^>]*>\s*\("
)


# Inlined vector<T*>::__append(n) (resize growth by n value-initialised elements).
VECTOR_APPEND = re.compile(
    r"std::\s*vector<\s*([^<>,]+?)\s*,\s*std::allocator<[^>]*>\s*>\s*::\s*__append\s*\("
)


STABLE_SORT_CALL = re.compile(r"std::\s*__stable_sort<([^;]*?)>\s*\(\s*(\w+),\s*(\w+),\s*(&\w+),[^;]*;", re.S)
STABLE_SORT_ELEMENT = re.compile(r"__wrap_iter<\s*((?:\w+::)*\w+)\*\*\s*>")
SIGNATURE_CLASS_RETURN = re.compile(r"^(\w+)\s*\*\s*__thiscall", re.M)
SELF_FIELD_RETURN = re.compile(r"return \(\(unsigned char \*\)self\) \+ ([^;]+);")


def rewrite_stable_sorts(text: str) -> str:
    """Inlined libc++ __stable_sort over Class** with a function-pointer comparator becomes a helper call."""

    def repl(m: re.Match) -> str:
        element = STABLE_SORT_ELEMENT.search(m.group(1))
        if not element or "bool(*&)(" not in m.group(1):
            return m.group(0)
        return f"lift_stable_sort_pointers<{element.group(1)}>({m.group(2)}, {m.group(3)}, {m.group(4)});"

    return STABLE_SORT_CALL.sub(repl, text)


def cast_self_field_returns(text: str) -> str:
    """Returns the address of a field of self, typed as the signature's class-pointer return type."""
    head, sep, body = text.partition("{")
    ret = SIGNATURE_CLASS_RETURN.search(head)
    if not ret:
        return text
    return head + sep + SELF_FIELD_RETURN.sub(
        lambda m: f"return ({ret.group(1)} *)(((unsigned char *)self) + {m.group(1)});", body
    )


POOL_MANAGER_GET_INSTANCE_FILE = "0x837530.c"


def return_pool_manager_singleton(text: str) -> str:
    """Ghidra drops the singleton return of PoolManager::getInstance, and its existence check reads the host
    symbol instead of the loaded slot the body stores into (so the singleton is recreated on every call)."""
    text = text.replace("void cocos2d_PoolManager_getInstance(void)", "PoolManager * cocos2d_PoolManager_getInstance(void)", 1)
    text = text.replace("static_cast<void (*)()>(&cocos2d_PoolManager_getInstance)", "static_cast<PoolManager *(*)()>(&cocos2d_PoolManager_getInstance)", 1)
    text = text.replace("lVar3 = *(long *)&PTR_s_singleInstance_00bc3138;", "lVar3 = *(long *)puVar2;", 1)
    return text.replace("  return;\n}", "  return (PoolManager *)lVar3;\n}", 1)


TREE_METHODS = {"find", "__find_equal", "destroy", "__emplace_unique_key_args", "__insert_node_at", "erase",
                "__remove_node_pointer", "__lower_bound", "__upper_bound", "__find_leaf_high", "__find_leaf_low"}


def rewrite_tree_calls(text: str) -> str:
    """Inlined libc++ std::map<std::string, T*> internals become lift_tree_* calls (ndk_map.h), which reproduce the
    __tree node layout (left, right, parent, is_black, 24-byte key, 8-byte mapped value)."""
    out, pos = [], 0
    pattern = re.compile(r"std::\s*__tree\s*<")
    while True:
        m = pattern.search(text, pos)
        if m is None:
            break
        depth, i = 0, m.end() - 1
        while i < len(text):
            if text[i] == "<":
                depth += 1
            elif text[i] == ">":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        args = re.sub(r"\s+", "", text[m.end():i])
        tail = re.match(r"\s*::\s*(\w+)\s*(?:<[^()]*?>)?\s*\(", text[i + 1:])
        if tail is None or not args.startswith("std::__value_type<lift_string,") or tail.group(1) not in TREE_METHODS:
            out.append(text[pos:i + 1])
            pos = i + 1
            continue
        out.append(text[pos:m.start()] + f"lift_tree_{tail.group(1).lstrip('_')}(")
        pos = i + 1 + tail.end()
    out.append(text[pos:])
    text = "".join(out)
    text = re.sub(r"std::\s*__tree_remove<[^()]*?>\s*\(", "lift_tree_remove(", text)
    # The node pointer the slot holds is typed void *; field reads offset it in bytes.
    text = re.sub(r"\*(pp_Var\d+) \+ ", r"(char *)*\1 + ", text)
    return text


VECTOR_ASSIGN_PTR = re.compile(r"std::\s*vector<\s*([^<>,]+?\*)\s*,\s*std::allocator<[^>]*>\s*>\s*::\s*assign<[^>]*>\s*\(")


def rewrite_vector_slow_push_backs(text: str) -> str:
    """Inlined libc++ vector growth calls in a body become typed push_back helper calls.

    The signature is left alone: libc++ member definitions are skipped by signature.
    """
    head, sep, body = text.partition("{")
    body = VECTOR_SLOW_PUSH_BACK.sub(r"lift_vector_push_back<\1>(", body)
    body = VECTOR_APPEND.sub(r"lift_vector_append<\1>(", body)
    body = VECTOR_ASSIGN_PTR.sub("lift_vector_assign_ptr(", body)
    body = rewrite_tree_calls(body)
    return head + sep + body


def rewrite_value_scalar_casts(text: str) -> str:
    """Value is a blob, so scalar (Value) casts become helper calls that write its first 8 bytes.
    Pointer-slot reads compared with a pointer variable are cast to that variable's type."""
    text = VALUE_SCALAR_STORE.sub(r"lift_value_set_scalar(\1, (long)(\2));", text)
    text = VALUE_ZERO_COMPARE.sub(r"lift_value_is_zero(\1)", text)
    return POINTER_SLOT_COMPARE.sub(r"\1 \2 (decltype(\1))lift_load(\3, 0, 8)", text)


def rewrite_forward_only_static_calls(text: str) -> str:
    text = FORWARD_ONLY_STATIC_CALL.sub(
        lambda m: f"cocos2d_{FORWARD_ONLY_OWNERS[m.group(1)]}_{m.group(2)}(", text
    )
    # Ghidra prints a same-class call to Director::setDefaultValues without its owner. That body is a
    # hand port registered under this vaddr (director_set_default_values.cpp), so it is called by vaddr.
    text = re.sub(r"(?<![\w:])setDefaultValues\((?=this\b|self\b)", "lift_fcall(0x73bea8UL, ", text)
    # cocos2d_EventListenerCustom_create returns an EventListener *; Ghidra stores it in an undefined8 local.
    text = re.sub(
        r"(\w+) = cocos2d_EventListenerCustom_create\(", r"\1 = (undefined8)cocos2d_EventListenerCustom_create(", text
    )
    # Explicit in-place constructor calls (X::X(ptr, ...)) are not valid C++; their stubs are cocos2d_X_X.
    return EXPLICIT_CTOR_CALL.sub(lambda m: f"cocos2d_{m.group(1)}_{m.group(1)}(", text)


EXPLICIT_CTOR_CALL = re.compile(r"\b(Size|Color4F|Color4B|Rect|Vec3|AutoreleasePool|EventCustom|Event)::\1\(")


VEC_RETURN_SIG = re.compile(r"^undefined1\s+\[16\]\s+(?:__thiscall\s+)?", re.M)


def lift_vector_registers(text: str) -> str:
    text = VEC_RETURN_SIG.sub("lift_vreg ", text)
    text = VEC_DECL.sub(r"lift_vreg \1;", text)
    text = VEC_PTR_CAST.sub("lift_vreg *", text)
    text = VEC_LANE.sub(r"LIFT_LANE(\1, \2, \3)", text)
    text = VEC_ODD_WRITE.sub(r"lift_vreg_write_part(\1, \2, \3, \4);", text)
    text = VEC_PART_READ.sub(r"lift_vreg_read_part(\1, \2, \3)", text)
    return VEC_INDEX.sub(r"LIFT_LANE(\1, \2, 1)", text)


# Ghidra reads a data symbol as a value when it is cast to a scalar type: "(int)DAT_x" is a load of
# an int at DAT_x, not a pointer-to-int conversion. The symbol is declared as an array, so the cast
# becomes a typed load.
SCALAR_DATA_CAST = re.compile(
    r"\((int|uint|char|uchar|short|ushort|long|ulong|longlong|ulonglong|byte)\)\s*((?:_?DAT|_?UNK|PTR)_\w+)\b"
)


MEMBER_STUBS = ROOT / "analysis" / "engine_member_stubs.tsv"


def load_member_stubs() -> dict:
    members: dict = {}
    if not MEMBER_STUBS.exists():
        return members
    for line in MEMBER_STUBS.read_text().splitlines()[1:]:
        owner, member = line.split("\t")
        members.setdefault(owner, []).append(member)
    return members


# Fixed-arity members with a body that forwards to a registered host port. Variadic `(...)` declarations
# are wrong on Apple arm64, where variadic arguments go on the stack and named parameters are read from registers.
FIXED_ARITY_MEMBERS = {
    ("Scheduler", "schedulePerFrame"): (
        "static long schedulePerFrame(void *self, void *fn, void *target, int priority, bool paused) "
        "{ return lift_fcall(0x7517c0UL, self, fn, target, priority, paused); }"
    ),
    ("Director", "getInstance"): "static long getInstance(void) { return lift_fcall(0x73b614UL); }",
    ("Configuration", "getInstance"): "static long getInstance(void) { return lift_fcall(0x738ea0UL); }",
    ("Configuration", "supportsNPOT"): "static long supportsNPOT(void *self) { return lift_fcall(0x739000UL, self); }",
    ("Configuration", "supportsPVRTC"): "static long supportsPVRTC(void *self) { return lift_fcall(0x739008UL, self); }",
    ("Configuration", "supportsETC"): "static long supportsETC(void *self) { return lift_fcall(0x739010UL, self); }",
    ("Configuration", "supportsS3TC"): "static long supportsS3TC(void *self) { return lift_fcall(0x739018UL, self); }",
    ("Configuration", "supportsATITC"): "static long supportsATITC(void *self) { return lift_fcall(0x739020UL, self); }",
    ("Configuration", "supportsBGRA8888"): "static long supportsBGRA8888(void *self) { return lift_fcall(0x739028UL, self); }",
    ("Configuration", "supportsShareableVAO"): "static long supportsShareableVAO(void) { return lift_fcall(0x739038UL); }",
    ("EventDispatcher", "addEventListenerWithFixedPriority"): (
        "static long addEventListenerWithFixedPriority(void *self, void *listener, int priority) "
        "{ return lift_fcall(0x742834UL, self, listener, priority); }"
    ),
}


def nested_struct_body(owner: str, nested: dict) -> str:
    inner = " ".join(f"struct {name} {{ unsigned char lift_bytes[{size:#x}]; }};" for name, size in sorted(nested.items()))
    return f"struct {owner} {{ {inner} }};"


def struct_body(name: str, size: int, members: dict) -> str:
    decls = "".join(
        f" {FIXED_ARITY_MEMBERS[(name, m)]}" if (name, m) in FIXED_ARITY_MEMBERS else f" static long {m}(...);"
        for m in sorted(members.get(name, []))
    )
    return f"struct {name} {{ unsigned char lift_bytes[{size:#x}];{decls} }};"


def typed_data_loads(text: str) -> str:
    return SCALAR_DATA_CAST.sub(r"*(\1 *)\2", text)


# Functions replaced by hand ports under native_port/lift/. Their lifted bodies are not emitted.
# Android copies of these runtime functions are not lifted. Several are halt or GOT-thunk bodies that
# would interpose the host libc. Each one is bound to the host function at runtime (host_symbols.cpp).
HOST_SYMBOLS = {
    "malloc", "free", "calloc", "realloc", "memcpy", "memmove", "memset", "memcmp", "memchr",
    "strlen", "strcmp", "strncmp", "strcpy", "strncpy", "strcat", "strchr", "strrchr", "strstr",
    "__strchr_chk", "__memcpy_chk", "__memmove_chk", "__memset_chk", "__strcpy_chk", "__strcat_chk",
    "fread", "fwrite", "fprintf", "sprintf", "snprintf", "vsnprintf", "printf", "puts", "fputs",
    "fopen", "fclose", "fseek", "ftell", "fflush", "fgets", "fgetc", "fputc", "getc", "feof", "ferror",
    "exit", "abort", "getenv", "atoi", "atof", "strtol", "strtoul", "strtod", "qsort", "time", "clock",
    "clock_gettime", "gettimeofday", "usleep", "nanosleep",
    "fmod", "fmodf", "pow", "powf", "sqrt", "sqrtf", "fabs", "fabsf", "floor", "floorf", "ceil", "ceilf",
    "sin", "cos", "log", "exp",
    "pthread_self", "pthread_getspecific", "pthread_setspecific", "pthread_key_create",
    "pthread_mutex_lock", "pthread_mutex_unlock", "pthread_once",
    "__cxa_guard_acquire", "__cxa_guard_release", "__cxa_throw", "__stack_chk_fail",
    "sscanf", "setjmp", "longjmp", "logf", "tanf", "__strlen_chk",
}
# OpenGL, EGL, NDK asset and window entry points. ANGLE and the NDK shim provide them at runtime.
HOST_IMPORT = re.compile(r"^(?:gl|egl)[A-Z]\w*$|^A(?:Asset|Configuration|NativeWindow)_\w+$|^__android_log_\w+$")
# Fortify wrappers that the host libc may not export. The extra size argument is ignored by the plain function.
HOST_SYMBOL_ALIASES = {
    "__strchr_chk": "strchr", "__memcpy_chk": "memcpy", "__memmove_chk": "memmove", "__memset_chk": "memset",
    "__strcpy_chk": "strcpy", "__strcat_chk": "strcat", "__strlen_chk": "strlen",
}

HAND_PORTED = {
    "0x83ee94.c",  # cocos2d::DisplayLinkDirector::mainLoop body, in display_link_mainloop.cpp
    "0x8be414.c",  # cocos2d::Camera::getRenderOrder body, in cocos2d_camera.cpp
    "0x6f4364.c",  # cocos2d::FileUtilsAndroid::init body, in file_utils_android.cpp
    "0x83bea8.c",  # cocos2d::Director::setDefaultValues body, in director_set_default_values.cpp
    "0x87ce64.c",  # cocos2d::Renderer::Renderer body, in renderer_ctor.cpp
    "0x3cac80.c",  # its vtable/PLT thunk, which drops self, so renderer_ctor.cpp registers its address too
    "0x859718.c",  # cocos2d::Value::asString body
    "0x3c62d0.c",  # its vtable thunk
    "0x6f6f78.c",  # cocos2d::JniHelper::cacheEnv, returns the JNIEnv* the lifter dropped
    "0x3d86c0.c",  # cacheEnv thunk through a GOT slot, duplicate of the jni_helper.cpp port
    "0x6f6f1c.c",  # cocos2d::JniHelper::setJavaVM, in jni_helper.cpp
    "0x6f6d28.c",  # cocos2d::JniHelper::getEnv, in jni_helper.cpp (lifted version dropped the return value)
    "0x3cb3f0.c",  # getEnv thunk through a GOT slot, replaced by the jni_helper.cpp port
    "0x3b7530.c",  # cocos_android_app_init trampoline through a GOT slot; the real body is 0x3deb4c
    "0x3c6a80.c",  # Camera::getRenderOrder vtable thunk; the real body is 0x8be414
    "0x3d1140.c",  # __cxa_allocate_exception PLT thunk; the host C++ runtime provides the symbol
    "0xd91880.c",  # __cxa_allocate_exception PLT thunk, second copy
    "0x40ea94.c",  # throws an exception object; hand port in lift/std_throw.cpp
    "0x6f5558.c",  # JNI_OnLoad, in jni_onload.cpp
    "0x3deb4c.c",  # cocos_android_app_init, in jni_onload.cpp
    "0x3deba0.c",  # AppDelegate ctor, in jni_onload.cpp
    "0x6f1e58.c",  # cocos2d::Application ctor, in jni_onload.cpp
    "0x3c8a00.c",  # Application ctor thunk, duplicate of 0x6f1e58
    "0x3cbde0.c",  # Ref::Ref thunk through a GOT slot; the body is 0x84f440 (cocos2d_Ref_Ref)
    "0x3bcd80.c",  # Event::Event PLT thunk; the body is 0x83fd84, in event_ctor.cpp
    "0x3ce8f0.c",  # FileUtils ctor thunk through a GOT slot; the body is 0x825414
    "0x3cc990.c",  # Configuration ctor thunk through a GOT slot; the body is 0x837e10
    "0x3b52a0.c",  # Director ctor thunk through a GOT slot; the body is 0x83b6a0
    "0x3cbf70.c",  # FrameBuffer ctor thunk through a GOT slot; the body is 0x88d838
    "0x3c7590.c",  # AppDelegate ctor thunk through a GOT slot, duplicate of 0x3deba0
    "0x6f6df8.c",  # _detachCurrentThread, static in jni_helper.cpp
    "0x86fe54.c",  # GLProgramCache::reloadDefaultGLPrograms body, in gl_program_cache.cpp
    "0x86e3ec.c",  # GLProgramCache::loadDefaultGLPrograms body, in gl_program_cache.cpp (replaces the libc++ emplace chain)
    "0x3c6dd0.c",  # typed loadDefaultGLPrograms thunk through a GOT slot, defined in gl_program_cache.cpp
    "0x8382f8.c",  # Configuration::gatherGPUInfo body, in configuration_gpu_info.cpp (uses a Value mirror and std::string keys)
    "0x837f84.c",  # Configuration::init body, in configuration_gpu_info.cpp (same Value mirror)
    "0x3b5bc0.c",  # Configuration::init thunk through a GOT slot; the body is 0x837f84
    "0x86f1fc.c",  # GLProgramCache::loadDefaultGLProgram body, in gl_program_cache.cpp
    "0x870d0c.c",  # GLProgramCache::getGLProgram body, in gl_program_cache.cpp (map lookup at cache+0x10)
    "0x3d2920.c",  # typed reloadDefaultGLPrograms thunk, defined in gl_program_cache.cpp
    "0x3d0d60.c",  # typed loadDefaultGLProgram thunk, defined in gl_program_cache.cpp
    "0x3c3f10.c",  # GLProgram::reset thunk through a GOT slot; the body is 0x86c7a8
    "0x3c0f00.c",  # GLProgram::updateUniforms thunk; the body is 0x86a634
    "0x3b4c10.c",  # GLProgram::link thunk; the body is 0x86a57c
    "0x3cdc90.c",  # GLProgram::initWithByteArrays(char*, char*) thunk; the body is 0x86b05c
    "0x3c7510.c",  # GLProgram::initWithByteArrays(char*, char*, string&) thunk; the body is 0x86a208
    "0x86c7a8.c",  # GLProgram::reset body, hand-ported in gl_program.cpp
    "0x86a57c.c",  # GLProgram::link body, hand-ported in gl_program.cpp
    "0x86a634.c",  # GLProgram::updateUniforms body, hand-ported in gl_program.cpp
    "0x86bb18.c",  # GLProgram::updateUniformLocation body, hand-ported in gl_program.cpp (bool return)
    "0x3c0950.c",  # GLProgram::updateUniformLocation thunk; the body is 0x86bb18
    "0x86b8c8.c",  # GLProgram::getUniformLocation body, hand-ported in gl_program.cpp (drops the GLint return)
    "0x3d3280.c",  # unzGoToFirstFile64 PLT thunk; the body is 0x897708 (zip_file.cpp calls it)
    "0x3d6240.c",  # unzGetFilePos PLT thunk; the body is 0x897c90
    "0x848134.c",  # sort-three by map count, in sort_by_count.cpp
    "0x8483f0.c",  # sort-four by map count, in sort_by_count.cpp
    "0x848628.c",  # six-arg sort-four plus bubble insert, in sort_by_count.cpp
    "0x86b2f0.c",  # GLProgram::parseVertexAttribs body, in gl_program_slots.cpp
    "0x86b52c.c",  # GLProgram::parseUniforms body, in gl_program_slots.cpp
    "0x85d1dc.c",  # ZipFile::setFilter body, in zip_file.cpp
    "0x896b48.c",  # unzGetCurrentFileInfo64 body, in unz_reader.cpp (forwarded by ghidra_shim.h)
    "0x897c90.c",  # unzGetFilePos body, in unz_reader.cpp
    "0x9b9d9c.c",  # zlib inflateInit2_, in zlib_inflate.cpp (zalloc/zfree are real function pointers there)
    "0x9bc25c.c",  # zlib inflateEnd, in zlib_inflate.cpp
    "0x9b9ea4.c",  # zlib inflateInit_ (decompile dropped its parameters), in zlib_inflate.cpp
    "0x3c3e10.c",  # inflateInit_ import thunk; the real symbol is defined in zlib_inflate.cpp
    # libjpeg PLT thunks named like their real bodies (jcopy_sample_rows @ 0x98fcf8, jdiv_round_up @ 0x98fcd0).
    # The thunks would redefine those names with the wrong signature or asm label; the bodies are kept.
    "0x3d64b0.c", "0x3bd790.c",
    "0x3cbe30.c", "0xd916d8.c",  # pthread_key_create import thunk (0xd916d8 is undecodable halt_baddata); the host libc symbol is used
    "0x3c9400.c",  # pthread_self import thunk; the host libc symbol is used
    "0x3bf5f0.c",  # cocos2d_utils_atof GOT thunk; the body is 0x864dd8
    "0x3d6090.c",  # cocos2d_Value_asDouble GOT thunk; the body is 0x859594
    "0x859594.c",  # cocos2d::Value::asDouble body, in value_as_double.cpp
    "0x3ea158.c", "0x3df284.c",  # libc++ __throw_out_of_range and __throw_length_error bodies, in std_throw.cpp
    # libpng transform-helper import thunks; each defines the same name as its body (0x96fbb4, ...).
    "0x3cdfc0.c", "0x3cff70.c", "0x3d1a30.c", "0x3d54b0.c", "0x3b8420.c", "0x3ba7a0.c",
    "0x953908.c",  # png_muldiv body, in png_math.cpp
    "0x953b60.c",  # png_reciprocal body, in png_math.cpp
    "0x9559c8.c",  # png_reciprocal2 body, in png_math.cpp
    "0x955a28.c",  # png_gamma_8bit_correct body, in png_math.cpp
    "0x955aa0.c",  # png_gamma_16bit_correct body, in png_math.cpp
    "0x960214.c",  # png_set_read_fn body, in png_read_state.cpp
    "0x96bb54.c",  # png_read_chunk_header body, in png_read_state.cpp
    "0x96e5d0.c",  # png_set_sPLT body, in png_read_state.cpp
    "0x9586f4.c",  # png_free_jmpbuf body, in png_read_state.cpp
    "0x955680.c",  # png_icc_set_sRGB body, in png_icc.cpp
    "0x955cb0.c",  # png_build_gamma_table body, in png_gamma_table.cpp
    "0x950f0c.c",  # png_create_png_struct body, in png_create_struct.cpp
    "0x96ccf8.c",  # png_read_start_row body, in png_read_rows.cpp
    "0x96c9cc.c",  # png_read_finish_row body, in png_read_rows.cpp
    "0x9682c0.c",  # FUN_009682c0 zstream init, in png_read_rows.cpp
    "0x97afa0.c",  # png_init_filter_functions_neon body, in png_filters_neon_init.cpp
    "0x3ff3a0.c",  # Lib_CRISoundManager::stopBGM body, stubbed in lib_cri_sound_manager_stopbgm_port.cpp
    "0x4d5a14.c",  # VirtualPad::setDispCtrl body, stubbed in virtual_pad_set_disp_ctrl_port.cpp
}
# Address-named functions whose typed forwarder ghidra_shim.h declares, so no variadic prelude.
SHIM_FORWARDED_FUNCTIONS = {"FUN_00896b48"}
# Engine functions declared by ghidra_shim.h instead of as variadic stubs.
FREE_FUNCTIONS_WITH_ENGINE_COMMENTS = {
    "0x897708.c", "0x897c90.c", "0x837a00.c", "0x87c430.c", "0x87c750.c", "0x87c83c.c",
    "0x84abec.c",
}
# Engine stubs return void* unless listed here. GLint-returning calls use long, matching their struct declarations.
ENGINE_STUB_RETURN_TYPES = {
    "cocos2d_Camera_getRenderOrder": "int",
    "cocos2d_GLProgram_getUniformLocation": "long",
    "cocos2d_Data_getSize": "long",
    "cocos2d_EventListenerCustom_create": "long",
    "cocos2d_FileUtilsAndroid_init": "long",
    "cocos2d_call_zseek64": "long",
    "cocos2d_call_ztell64": "long",
}
HAND_PORTED_ENGINE = {
    "cocos2d_GLView_setFrameSize",
    "cocos2d_GLProgram_updateUniformLocation",
    "cocos2d_GLProgram_getUniformLocation",
    "cocos2d_Value_asString",
    "cocos2d_JniHelper_cacheEnv",
    "cocos2d_JniHelper_setJavaVM",
    "cocos2d_GLProgramCache_loadDefaultGLProgram",
    "cocos2d_GLProgramCache_reloadDefaultGLPrograms",
    "cocos2d_GLProgramCache_loadDefaultGLPrograms",
    "cocos2d_Configuration_init",
    "cocos2d_GLProgram_parseVertexAttribs",
    "cocos2d_GLProgram_parseUniforms",
    "cocos2d_ZipFile_setFilter",
    "cocos2d_Director_initMatrixStack",
    "cocos2d_Director_setProjection",
    "cocos2d_EventDispatcher_EventDispatcher",
    # Hand-ported frame chain (native_port/lift/*_port.cpp). Their generated bodies are excluded from the build.
    "cocos2d_Director_drawScene",
    "cocos2d_Renderer_render",
    "cocos2d_Scheduler_update",
    # Declared as typed C++ overloads after the extern "C" block (see SIZE_OVERLOADS).
    "cocos2d_Size_Size",
}
# Size constructor shapes seen at call sites: zero-init, (w, h), and copy from another Size.
# Callers pick an overload by argument types, so one variadic symbol cannot serve all three.
SIZE_OVERLOADS = (
    "struct Size;",
    "void cocos2d_Size_Size(Size *self);",
    "void cocos2d_Size_Size(Size *self, float width, float height);",
    "void cocos2d_Size_Size(Size *self, Size *src);",
)
# Hand-ported or generated Director methods called from other generated files. Their bodies are defined
# elsewhere, so the stub header needs a typed prototype for the call sites.
DIRECTOR_PROTOTYPES = (
    "void cocos2d_Director_initMatrixStack(struct Director *self);",
    "void cocos2d_Director_setProjection(struct Director *self, int projection);",
)
# JniHelper state defined by native_port/lift/jni_helper.cpp, declared with real types in ghidra_shim.h.
HAND_PORTED_DATA = {"DAT_00d53d60", "PTR__psJavaVM_00bc0d70"}
# zlib symbols that the lifted tree calls by C name. The typed definitions get an asm label (see
# label_c_symbols), so the symbol is unmangled without clashing with the shim's extern "C" variadics.
C_LABEL_SYMBOLS = frozenset({
    # Engine bodies whose trap stub was the only definer of their C label (see matching/trap_stub_names.txt).
    "cocos2d_Application_run", "cocos2d_AutoreleasePool_AutoreleasePool", "cocos2d_Data_getBytes",
    "cocos2d_Data_getSize", "cocos2d_Director_setGLDefaultValues", "cocos2d_Director_setOpenGLView",
    "cocos2d_DrawPrimitives_init", "cocos2d_EventCustom_EventCustom", "cocos2d_EventDispatcher_dispatchEvent",
    "cocos2d_EventListenerCustom_create", "cocos2d_Event_Event", "cocos2d_FileUtilsAndroid_init",
    "cocos2d_GLProgramCache_getGLProgram", "cocos2d_GLProgramCache_init", "cocos2d_GLProgram_getUniformLocation",
    "cocos2d_GLViewImpl_create", "cocos2d_GL_invalidateStateCache", "cocos2d_PoolManager_getCurrentPool",
    "cocos2d_Rect_Rect", "cocos2d_Ref_retain",
    "cocos2d_RenderState_StateBlock_create", "cocos2d_RenderState_StateBlock_setBlend",
    "cocos2d_RenderState_StateBlock_setBlendDst", "cocos2d_RenderState_StateBlock_setBlendSrc",
    "cocos2d_RenderState_StateBlock_setDepthFunction", "cocos2d_RenderState_StateBlock_setDepthTest",
    "cocos2d_Scheduler_removeUpdateFromHash", "cocos2d_VolatileTextureMgr_reloadAllTextures",
    "cocos2d_call_zopen64", "cocos2d_call_zseek64", "cocos2d_call_ztell64", "cocos2d_fill_fopen64_filefunc",
    "cocos2d_network__preloadJavaDownloaderClass", "cocos2d_RenderState_StateBlock_restore",
    "cocos2d_RenderState_StateBlock_setDepthWrite", "cocos2d_RenderState_initialize", "jpeg_destroy", "png_get_io_ptr",
    "inflate", "inflateInit_", "inflateReset", "inflateReset2", "inflateResetKeep",
    "adler32", "crc32", "uncompress", "FUN_009bc9b0", "FUN_009c2608", "FUN_00848628",
    # libpng functions declared extern "C" in image_lib_stubs.h. Clean definitions only.
    "png_app_error", "png_app_warning", "png_benign_error", "png_calculate_crc", "png_calloc",
    "png_check_IHDR", "png_check_fp_number", "png_check_fp_string", "png_chunk_benign_error",
    "png_chunk_error", "png_chunk_report", "png_chunk_unknown_handling", "png_chunk_warning",
    "png_colorspace_set_chromaticities", "png_colorspace_set_gamma",
    "png_colorspace_set_rgb_coefficients", "png_colorspace_set_sRGB", "png_colorspace_sync",
    "png_colorspace_sync_info", "png_combine_row", "png_crc_error", "png_crc_finish", "png_crc_read",
    "png_create_read_struct_2", "png_destroy_gamma_table", "png_destroy_info_struct",
    "png_destroy_png_struct", "png_do_read_interlace", "png_error", "png_format_number", "png_free",
    "png_free_data", "png_free_default", "png_gamma_correct", "png_gamma_significant",
    "png_get_uint_31", "png_handle_IEND", "png_handle_IHDR", "png_handle_PLTE",
    "png_handle_as_unknown", "png_handle_bKGD", "png_handle_cHRM", "png_handle_gAMA",
    "png_handle_hIST", "png_handle_iCCP", "png_handle_iTXt", "png_handle_oFFs", "png_handle_pCAL",
    "png_handle_pHYs", "png_handle_sBIT", "png_handle_sCAL", "png_handle_sPLT", "png_handle_sRGB",
    "png_handle_tEXt", "png_handle_tIME", "png_handle_tRNS", "png_handle_unknown",
    "png_handle_zTXt", "png_icc_check_header", "png_icc_check_length", "png_icc_check_tag_table",
    "png_longjmp", "png_malloc", "png_malloc_base", "png_malloc_warn", "png_read_IDAT_data",
    "png_read_data", "png_read_filter_row", "png_read_finish_IDAT", "png_read_row", "png_read_sig",
    "png_read_transform_info", "png_realloc_array", "png_safecat", "png_set_IHDR", "png_set_PLTE",
    "png_set_bKGD", "png_set_hIST", "png_set_interlace_handling", "png_set_oFFs", "png_set_pCAL",
    "png_set_pHYs", "png_set_sBIT", "png_set_sCAL_s", "png_set_tIME", "png_set_tRNS",
    "png_set_text_2", "png_set_unknown_chunks", "png_sig_cmp", "png_start_read_image", "png_warning",
    "png_zfree", "png_zstream_error",
    # libpng transform helpers called by 0x963518 through extern "C" declarations.
    "png_do_bgr", "png_do_check_palette_indexes", "png_do_invert", "png_do_packswap",
    "png_do_strip_channel", "png_do_swap",
    # libpng bodies with typed prototypes in IMAGE_PROTOTYPES. Hand ports declare these extern "C".
    "png_reset_crc", "png_set_mem_fn", "png_check_chunk_name", "png_init_read_transformations",
    "png_malloc_array", "png_set_error_fn", "png_do_read_transformations", "png_user_version_check",
    # Address-named bodies that 0x963518 calls; their typed prototypes are in FUNCTION_PROTOTYPES.
    "FUN_0096026c", "FUN_00960480",
    # libjpeg and remaining libpng entry points declared extern "C" in image_lib_stubs.h. Their
    # definitions were generated as C++ (mangled), leaving the declared C names undefined.
    "jdiv_round_up", "jinit_1pass_quantizer", "jinit_2pass_quantizer", "jinit_arith_decoder",
    "jinit_color_deconverter", "jinit_d_coef_controller", "jinit_d_main_controller",
    "jinit_d_post_controller", "jinit_huff_decoder", "jinit_input_controller", "jinit_inverse_dct",
    "jinit_marker_reader", "jinit_master_decompress", "jinit_memory_mgr", "jinit_merged_upsampler",
    "jinit_upsampler", "jpeg_CreateDecompress", "jpeg_abort", "jpeg_alloc_huff_table",
    "jpeg_alloc_quant_table", "jpeg_calc_output_dimensions", "jpeg_consume_input",
    "jpeg_core_output_dimensions", "jpeg_destroy_decompress", "jpeg_free_large", "jpeg_free_small",
    "jpeg_get_large", "jpeg_get_small", "jpeg_mem_available", "jpeg_mem_init", "jpeg_mem_term",
    "jpeg_open_backing_store", "jpeg_read_header", "jpeg_read_scanlines", "jpeg_start_decompress",
    "jpeg_std_error", "png_create_info_struct", "png_create_read_struct", "png_destroy_read_struct",
    "png_get_bit_depth", "png_get_color_type", "png_get_image_height", "png_get_image_width",
    "png_get_rowbytes", "png_get_valid", "png_read_end", "png_read_image", "png_read_info",
    "png_read_update_info", "png_set_expand_gray_1_2_4_to_8", "png_set_longjmp_fn", "png_set_packing",
    "png_set_palette_to_rgb", "png_set_strip_16", "png_set_tRNS_to_alpha",
})
# Typed prototypes for address-named functions defined in other files. A variadic declaration would
# not match the definition's signature, and variadic arguments are passed differently on arm64 Darwin.
FUNCTION_PROTOTYPES = {
    "FUN_0096026c": "void FUN_0096026c(uint *, long)",
    "FUN_00960480": "void FUN_00960480(uint, undefined1, char *, byte *, long)",
    # Hand-ported in png_read_rows.cpp; must match its typed definition or the call will not link.
    "FUN_009682c0": "long FUN_009682c0(long, undefined4)",
}
# zlib CRC and inflate tables. Each is copied from libMyGame.so at its vaddr into zlib_tables.cpp.
ZLIB_TABLE_SYMBOLS = ("DAT_00a6b670", "DAT_00a6c270", "DAT_00a6d700", "DAT_00a6df00", "DAT_00a6df80")
ZLIB_TABLE_BYTES = 0x1000


# Value::asString returns std::string through a hidden return slot, which the lifter drops. The
# slot and the receiver are fixed by the arm64 code at each call site (verified in the disassembly
# of Director::setDefaultValues: site 1 sets x8 = sp, site 2 sets x8 = sp + 0x40, and x0 is the
# Value* returned by the preceding getValue). Each entry is (pattern, replacement) for one site.
ASSTRING_SRET_SITES = {
    "0x83bea8.c": [
        (
            "  Configuration::getValue(this_00,(void *)local_50,local_68);\n  cocos2d_Value_asString();",
            "  pVVar7 = (Value *)Configuration::getValue(this_00,(void *)local_50,local_68);\n"
            "  cocos2d_Value_asString(local_90, pVVar7);",
        ),
        (
            "  Configuration::getValue(this_00,(void *)local_68,aVStack_78);\n  cocos2d_Value_asString();",
            "  pVVar7 = (Value *)Configuration::getValue(this_00,(void *)local_68,aVStack_78);\n"
            "  cocos2d_Value_asString(local_50, pVVar7);",
        ),
    ],
}


def recover_asstring_sret(text: str, name: str) -> str:
    for old, new in ASSTRING_SRET_SITES.get(name, []):
        if text.count(old) != 1:
            raise ValueError(f"{name}: asString site pattern matched {text.count(old)} times")
        text = text.replace(old, new)
    return text


STACK_CHK_FAIL_CALL = re.compile(r"__stack_chk_fail\s*\([^;{}]*\);")
UNDEFINED8_PTR_DECL = re.compile(r"\bundefined8\s*\*\s*(\w+)\s*[;,=]")
POINTER_STORE = re.compile(r"^(\s*)\*(\w+) = (\w+ \+ [^;]+);", re.M)


def fix_pointer_stores_and_stack_check(text: str) -> str:
    """Repairs two Ghidra output patterns that the C++ compiler rejects.

    __stack_chk_fail is declared with no parameters, so its call takes none. A store of a
    pointer into an undefined8 slot needs an explicit integer cast; only slots declared as
    undefined8 * are cast, so pointer-typed destinations keep their type.
    """
    text = STACK_CHK_FAIL_CALL.sub("__stack_chk_fail();", text)
    slots = set(UNDEFINED8_PTR_DECL.findall(text))
    text = POINTER_STORE.sub(
        lambda m: f"{m.group(1)}*{m.group(2)} = (undefined8)({m.group(3)});" if m.group(2) in slots else m.group(0),
        text,
    )
    # A pointer stored through an undefined8 * slot needs an explicit integer conversion.
    for slot in slots:
        text = re.sub(rf"^(\s*)(\*{slot}|{slot}\[[^\]\n]+\]) = (?!\(undefined8\))([^;\n]+);", rf"\1\2 = (undefined8)(\3);", text, flags=re.M)
    return text


DATA_LABEL_STORE = re.compile(r"\*\(undefined \*\*\)\(([^;]+)\) = &(DAT_\w+);")
PTR_ALIGN_NEGATE = re.compile(r"-\(int\)(\w+) & 0xf\b")
PTR_TO_INT = re.compile(r"\(int\)(?:\((p\w*Var\d+ \+ \w+)\)|(p\w*Var\d+)\b)")


def fix_pointer_casts(text: str) -> str:
    """Repairs pointer conversions the C++ compiler rejects in Ghidra output.

    A data label's address is an array pointer, so it is cast to the undefined * slot type. A
    pointer negated to find its 16-byte alignment is widened to an integer of pointer size before
    the mask; (int) would truncate it. Pointer-valued offsets cast to (int) go through intptr_t
    first, which keeps the same 32-bit result that Ghidra's arithmetic expects.
    """
    text = DATA_LABEL_STORE.sub(lambda m: f"*(undefined **)({m.group(1)}) = (undefined *)&{m.group(2)};", text)
    text = PTR_TO_INT.sub(
        lambda m: f"(int)(intptr_t)({m.group(1)})" if m.group(1) else f"(int)(intptr_t){m.group(2)}",
        text,
    )
    return PTR_ALIGN_NEGATE.sub(lambda m: f"(unsigned int)(-(unsigned long)({m.group(1)}) & 0xf)", text)


# Ghidra switch-table data names -> entry count, from the dispatch bounds checks. zlib inflate
# guards the mode with `cmp w2, #0x1e` / `b.ls` (modes 0-30 reach the table). libjpeg read_markers
# indexes marker-1 with a cmp against 0xfd (254 entries); its base is set by adrp/add in its prologue.
SWITCH_TABLE_ENTRIES = {"switchdataD_00a6d6c0": 31, "switchdataD_00a6907c": 254}
SWITCH_TABLE_REF = re.compile(r"\((?:&)?(switchD_\w+)::(switchdata\w+)\)\[")
GHIDRA_TO_VADDR = 0x100000
LIBRARY_PATH = ROOT / "extracted" / "lib" / "arm64-v8a" / "libMyGame.so"


# zlib's UPDATE macro calls adler32(check, buf, len) or crc32(check, buf, len) with the same len. Ghidra
# drops the len from the crc32 branch, so it is copied from the adler32 call in the same block.
ZLIB_CRC_MISSING_LEN = re.compile(
    r"adler32\((\*\(undefined8 \*\)\(\w+ \+ 6\)),((?:\([^()]*\))?[^,()]+),(\w+)\);(\s*\}\s*else \{\s*\w+ = )crc32\(\1,\2\);"
)
# inflateReset passes only the stream; Ghidra dropped the argument from the inflateResetKeep call.
ZLIB_RESET_KEEP_CALL = re.compile(r"inflateResetKeep\(\);")
ZLIB_INIT_WINDOW_BITS = re.compile(r'inflateInit2_\([^,()]+(?:\([^()]*\))?[^,()]*,(\w+),"1\.2\.8"')
ZLIB_RESET2_CALL = re.compile(r"inflateReset2\(([^,()]+(?:\([^()]*\))?[^,()]*)\);")


def fix_zlib_call_args(text: str) -> str:
    text = ZLIB_CRC_MISSING_LEN.sub(
        lambda m: f"adler32({m.group(1)},{m.group(2)},{m.group(3)});{m.group(4)}crc32({m.group(1)},{m.group(2)},{m.group(3)});",
        text,
    )
    # inflateReset2 reuses the windowBits that inflateInit2_ was given in the same function.
    init = ZLIB_INIT_WINDOW_BITS.search(text)
    if init:
        text = ZLIB_RESET2_CALL.sub(lambda m: f"inflateReset2({m.group(1)},{init.group(1)});", text)
    return ZLIB_RESET_KEEP_CALL.sub("inflateResetKeep(param_1);", text)


# Ghidra computes the row pointers as long at the call site, but FUN_00960480 takes char * and byte *.
FUN_00960480_PTR_ARGS = re.compile(
    re.escape("FUN_00960480(") + r"([^,]+),([^,]+),(" + re.escape("(long)param_2 + 0x11") + r"),("
    + re.escape("*(long *)(param_1 + 0x260) + 1") + r"),"
)


JCOPY_SAMPLE_ROWS_CALL = re.compile(r"(?<!void )jcopy_sample_rows\(([^,]+),([^,]+),([^,]+),")


def fix_pointer_call_args(text: str) -> str:
    text = JCOPY_SAMPLE_ROWS_CALL.sub(
        lambda m: f"jcopy_sample_rows((long)({m.group(1)}),{m.group(2)},(long)({m.group(3)}),", text
    )
    return FUN_00960480_PTR_ARGS.sub(
        lambda m: f"FUN_00960480({m.group(1)},{m.group(2)},(char *)({m.group(3)}),(byte *)({m.group(4)}),", text
    )


def fix_switch_tables(text: str) -> str:
    """Drops the address-of in lookups of known switch tables so they index the table, not a row."""
    return SWITCH_TABLE_REF.sub(
        lambda m: f"({m.group(1)}::{m.group(2)})[" if m.group(2) in SWITCH_TABLE_ENTRIES else m.group(0),
        text,
    )


# libc++ __emplace_unique_key_args for an std::unordered_map<cocos2d::Node*, int>, emitted across
# several lines. Groups: table base register, key slot holding a Node** (the key is read through it).
NODE_INT_EMPLACE = re.compile(
    r"std::\s*__hash_table<.*?>\s*::\s*__emplace_unique_key_args<cocos2d::Node\*,[^()]*?>\s*"
    r"\(\s*\(Node \*\*\)\((\w+) \+ 0x88\),\s*\(piecewise_construct_t \*\)[\w&]+,\s*"
    r"\(void \*\)&DAT_\w+,\s*\(void \*\)&(\w+)\s*\)",
    re.S,
)


def rewrite_node_int_emplace(text: str) -> str:
    """Routes Node*->int map inserts through ndk_umap::emplace_unique, which reproduces libc++ node layout.

    The value is value-initialized to 0, as libc++ does for an empty piecewise construct argument.
    """
    return NODE_INT_EMPLACE.sub(
        lambda m: (
            f"(long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)({m.group(1)} + 0x88), "
            f"(void *)**(cocos2d::Node ***)&{m.group(2)}, 0)"
        ),
        text,
    )


def switch_table_definitions(text: str) -> str:
    """Emits the halfword jump tables referenced by fix_switch_tables.

    Entries are signed 16-bit case offsets, read from the binary at vaddr = Ghidra address minus
    GHIDRA_TO_VADDR (file offset equals vaddr in this library).
    """
    referenced = {(m.group(1), m.group(2)) for m in SWITCH_TABLE_REF.finditer(text)}
    referenced = {(ns, name) for ns, name in referenced if name in SWITCH_TABLE_ENTRIES}
    if not referenced:
        return ""
    data = LIBRARY_PATH.read_bytes()
    out = []
    for ns, name in sorted(referenced):
        count = SWITCH_TABLE_ENTRIES[name]
        vaddr = int(name.rsplit("_", 1)[1], 16) - GHIDRA_TO_VADDR
        values = struct.unpack_from(f"<{count}h", data, vaddr)
        body = ", ".join(str(v) for v in values)
        out.append(f"namespace {ns} {{ const short {name}[{count}] = {{{body}}}; }}\n")
    return "".join(out)


def c_label_attr(name: str, emitted_fun: frozenset) -> str:
    return f' LIFT_C_LABEL("{name}")' if name in C_LABEL_SYMBOLS or name in emitted_fun else ""


FUN_DEFINITION_NAME = re.compile(r"^[^\n;{}]*\b(FUN_[0-9a-f]{8})\s*\([^;{}]*?\)\s*\{", re.M)
LABEL_REF = re.compile(r"\bLAB_([0-9a-f]{8})\b")
FUN_DEFINITION_HEAD = re.compile(r"^([^\n;{}]*?\b)(FUN_[0-9a-f]{8})(\s*\([^;{}]*?\))(?=\s*\{)", re.M)


def label_fun_definitions(text: str, names: frozenset) -> str:
    """Adds an asm-labeled prototype before each FUN_ definition in NAMES.

    Cross-file callers declare the function variadic, which mangles differently from the typed
    definition. Labeling both sides resolves them to the same unmangled symbol. The definition
    keeps its name, so calls within the same file still resolve.
    """
    def add_prototype(m: re.Match) -> str:
        # A definition has only a return type before its name; a call inside an if-condition does not.
        if m.group(2) not in names or not re.fullmatch(r"[\w \t\*]*", m.group(1)):
            return m.group(0)
        return f'{m.group(1)}{m.group(2)}{m.group(3)} LIFT_C_LABEL("{m.group(2)}");\n{m.group(0)}'

    return FUN_DEFINITION_HEAD.sub(add_prototype, text)


def label_c_symbols(text: str) -> str:
    """Gives each C_LABEL_SYMBOLS definition the C symbol NAME via a typed asm-labeled prototype.

    Clang rejects an asm label placed on a definition, so the label goes on a prototype with the
    same signature; the definition is then renamed to lift_c_NAME and emits the unmangled NAME.
    """
    for sym in sorted(C_LABEL_SYMBOLS):
        text = re.sub(
            rf"^((?:[A-Za-z_][\w \t\*]*\n)?)([^\n;()]*\b){re.escape(sym)}(\s*\([^;{{}}]*?\))(\s*)\{{",
            lambda m, s=sym: (
                f'{m.group(1)}{m.group(2)}lift_c_{s}{m.group(3)} LIFT_C_LABEL("{s}");\n'
                f'{m.group(1)}{m.group(2)}lift_c_{s}{m.group(3)}{m.group(4)}{{'
            ),
            text,
            count=1,
            flags=re.M,
        )
    return text


def zlib_table_definitions() -> str:
    data = LIBRARY_PATH.read_bytes()
    out = ["// Generated by matching/lift_boot.py from libMyGame.so. zlib CRC and inflate tables."]
    for name in ZLIB_TABLE_SYMBOLS:
        vaddr = int(name.rsplit("_", 1)[1], 16) - GHIDRA_TO_VADDR
        window = data[vaddr:vaddr + ZLIB_TABLE_BYTES].ljust(ZLIB_TABLE_BYTES, b"\0")
        body = ", ".join(str(b) for b in window)
        out.append(f"unsigned char {name}[{ZLIB_TABLE_BYTES:#x}] = {{{body}}};")
    return "\n".join(out) + "\n"


FUNCTION_HEADER = re.compile(r"^// (~?\w+) @ 0x([0-9a-f]+)$", re.M)
# NEON row filters the port installs through the png_struct filter table. Their generated bodies have these
# exact signatures, so the header declares them typed rather than variadic, and they can be registered.
IMAGE_PROTOTYPES = {
    "png_read_filter_row_up_neon": "void png_read_filter_row_up_neon(long, undefined8 *, undefined8 *)",
    "png_read_filter_row_sub3_neon": "void png_read_filter_row_sub3_neon(long, undefined8 *)",
    "png_read_filter_row_avg3_neon": "void png_read_filter_row_avg3_neon(long, undefined8 *, undefined8 *)",
    "png_read_filter_row_paeth3_neon": "void png_read_filter_row_paeth3_neon(long, undefined8 *, ulong *)",
    "png_read_filter_row_sub4_neon": "void png_read_filter_row_sub4_neon(long, undefined4 *)",
    "png_read_filter_row_avg4_neon": "void png_read_filter_row_avg4_neon(long, undefined4 *, undefined4 *)",
    "png_read_filter_row_paeth4_neon": "void png_read_filter_row_paeth4_neon(long, undefined4 *, undefined4 *)",
    "png_reset_crc": "void png_reset_crc(long)",
    "png_set_mem_fn": "void png_set_mem_fn(long, undefined8, undefined8, undefined8)",
    "png_check_chunk_name": "void png_check_chunk_name(undefined8, undefined8)",
    "png_init_read_transformations": "void png_init_read_transformations(long)",
    "png_malloc_array": "undefined8 png_malloc_array(undefined8, int, ulong)",
    "png_set_error_fn": "void png_set_error_fn(long, undefined8, undefined8, undefined8)",
    "jdiv_round_up": "long jdiv_round_up(long, long)",
    "jcopy_sample_rows": "void jcopy_sample_rows(long, int, long, int, int, uint)",
    "png_do_read_transformations": "void png_do_read_transformations(long, uint *)",
    "png_user_version_check": "void png_user_version_check(long, long)",
}
FUNCTION_DEFINITION = re.compile(r"^([^;\n]*?)\b(\w+)\s*\(([^;{}()]*)\)\s*\{", re.M)
CALLING_CONVENTION = re.compile(r"\b__(?:thiscall|cdecl|stdcall|fastcall)\b\s*")
C_KEYWORDS = frozenset({"if", "while", "for", "switch", "return", "sizeof", "do", "else"})


def function_registration(text: str) -> str:
    """Registers this file's function under its original vaddr, so lift_icall/lift_fcall can find it.

    The address is cast to the definition's own type: image_lib_stubs.h declares some of these
    names variadic, so a bare &name is ambiguous.
    """
    header = FUNCTION_HEADER.search(text)
    if not header:
        return ""
    definition = FUNCTION_DEFINITION.search(text, header.end())
    if not definition:
        return ""
    ret = CALLING_CONVENTION.sub("", definition.group(1)).strip()
    if not ret:
        # Ghidra wraps long signatures: the return type and calling convention sit on the previous line.
        previous = text[:definition.start()].rstrip("\n").rsplit("\n", 1)[-1]
        if not previous.strip().startswith(("/*", "//")):
            ret = CALLING_CONVENTION.sub("", previous).strip()
    name = definition.group(2)
    # Engine destructors (cocos2d_*) are registered by hand ports; game and ss:: destructors are reached through
    # vtable slot 1 (Ref::release's delete) and register like any other body.
    if header.group(1).startswith("~") and not name.startswith("thunk_") and name.startswith("cocos2d_"):
        return ""
    # C-labeled bodies are reached by direct call; registering them would need a lift_c_ rename that is not emitted.
    if name in C_LABEL_SYMBOLS:
        return ""
    params = definition.group(3).strip()
    # Skip shapes the cast cannot express reliably; those functions stay unregistered.
    if "..." in params or re.search(r"[()\[\]]", ret) or "::" in ret:
        return ""
    prelude = "".join(p.read_text() for p in (ROOT / "native_port").rglob("*.h"))
    if name in C_KEYWORDS or not ret:
        return ""
    param_types = []
    if params and params != "void":
        for part in params.split(","):
            param_types.append(re.sub(r"\s*\b\w+$", "", part.strip()))
    if definition.group(2) not in IMAGE_PROTOTYPES and re.search(rf"\b{re.escape(name)}\s*\(", prelude):
        # A variadic `(...)` declaration is safe: the static_cast below selects the typed overload.
        # A typed declaration with the same parameter types is also safe.
        decls = re.findall(rf"^[^\n;(){{}}]*\b{re.escape(name)}\s*\(([^;{{}}()]*)\)\s*;", prelude, re.M)
        if re.search(rf"^template <class\.\.\. A> inline long {re.escape(name)}\(A\.\.\. a\)", prelude, re.M):
            decls.append("...")

        def decl_matches(d: str) -> bool:
            s = d.strip()
            if s == "...":
                return True
            if s in ("", "void"):
                return not param_types
            return [re.sub(r"\s*\b\w+$", "", p.strip()) for p in s.split(",")] == param_types

        if not decls or not all(decl_matches(d) for d in decls):
            return ""
    fn_type = f"{ret} (*)({', '.join(param_types)})"
    vaddr = int(header.group(2), 16) - GHIDRA_TO_VADDR
    return f"static lift_fn_register lift_reg_{name}({vaddr:#x}UL, (void *)static_cast<{fn_type}>(&{name}));\n"


THUNK_ICALL_BODY = re.compile(r"\{\s*lift_icall\(\(void \*\)&PTR_\w+[^;]*;\s*(?:return;\s*)?\}")


def dedupe_thunk_names(out_dir) -> int:
    """Renames tail-call thunks whose C name another generated file also defines.

    Ghidra names a thunk after the function it jumps to, so the thunk and the real body define the
    same symbol and the link sees neither. The thunk keeps its vaddr registration under a unique name.
    """
    names: dict[str, list[Path]] = {}
    thunks: dict[Path, str] = {}
    for path in sorted(out_dir.glob("*.c")):
        text = path.read_text()
        definition = FUNCTION_DEFINITION.search(text)
        if not definition:
            continue
        name = definition.group(2)
        names.setdefault(name, []).append(path)
        if THUNK_ICALL_BODY.match(text, definition.end() - 1):
            thunks[path] = name
    renamed = 0
    for path, name in thunks.items():
        if len(names[name]) < 2:
            continue
        unique = f"thunk_{path.stem}"
        text = path.read_text()
        text = text.replace(f"lift_reg_{name}(", f"lift_reg_{unique}(")
        text = re.sub(rf"\b{re.escape(name)}\b", unique, text)
        if f"lift_reg_{unique}(" not in text:
            text += function_registration(text)
        path.write_text(text)
        renamed += 1
    return renamed


LABELED_DECLARATION = re.compile(r'^[^\n;]*?\b(\w+)\s*\([^;{}()]*\)\s*LIFT_C_LABEL\("([^"]+)"\)\s*;', re.M)


def dedupe_label_definitions(out_dir) -> int:
    """Keeps one definition per asm label when two lifted library copies define the same symbol.

    The binary carries two copies of some libraries (for example libjpeg at 0x3xxxxx and 0x98xxxx).
    Both lift to a body with the same LIFT_C_LABEL, which the linker rejects. The first file in
    sorted order keeps the label; later copies drop it and rename their identifier so their own
    registration and local calls still resolve by vaddr.
    """
    owners: dict[str, list[tuple[Path, str]]] = {}
    texts: dict[Path, str] = {}
    for path in sorted(out_dir.glob("*.c")):
        text = path.read_text()
        texts[path] = text
        for m in LABELED_DECLARATION.finditer(text):
            ident, label = m.group(1), m.group(2)
            if re.search(rf"^[^\n;{{}}=]*\b{re.escape(ident)}\s*\([^;{{}}()]*\)\s*\{{", text, re.M):
                owners.setdefault(label, []).append((path, ident))
    renamed = 0
    for label, defs in owners.items():
        # A tail-call thunk must not keep the label over the real body it jumps to.
        defs.sort(key=lambda d: bool(THUNK_ICALL_BODY.search(texts[d[0]])))
        for path, ident in defs[1:]:
            # A multi-line prototype can carry its label on a line the rename would not touch, so the label is dropped first.
            new = f"{ident}__{path.stem}"
            text = re.sub(rf'\s*LIFT_C_LABEL\("{re.escape(label)}"\)', "", texts[path])
            lines = text.split("\n")
            lines = [
                line if line.lstrip().startswith("//")
                else re.sub(rf"\b{re.escape(ident)}\b", new, line)
                for line in lines
            ]
            texts[path] = "\n".join(lines)
            path.write_text(texts[path])
            renamed += 1
    return renamed


def _param_arity(params: str) -> int:
    params = params.strip()
    return 0 if params in ("", "void") else params.count(",") + 1


def dedupe_definition_names(out_dir, hand_dir) -> int:
    """Renames unlabeled C definitions that clash with another generated file or a hand port.

    Ghidra names a thunk after the function it reaches, and some copies decode as bad data. Only the
    definition header and its static registration are renamed, so calls in the body still reach the
    kept definition. A name that a hand port defines has no kept generated copy.
    """
    hand_names = {
        (m.group(2), _param_arity(m.group(3)))
        for path in hand_dir.glob("*.cpp")
        for m in C_FUNCTION_DEF.finditer(path.read_text())
    }
    copies: dict[tuple[str, str], list[tuple[Path, str]]] = {}
    for path in sorted(out_dir.glob("*.c")):
        text = path.read_text()
        definition = FUNCTION_DEFINITION.search(text)
        if not definition or definition.group(2).startswith("FUN_"):
            continue
        # C++ overloads share a name and differ in arity, so arity is part of the key.
        copies.setdefault((definition.group(2), _param_arity(definition.group(3))), []).append((path, text))
    renamed = 0
    for (name, arity), defs in copies.items():
        is_hand = (name, arity) in hand_names
        if len(defs) < 2 and not is_hand:
            continue
        keep = None if is_hand else next((p for p, t in defs if "halt_baddata" not in t), defs[0][0])
        for path, text in defs:
            if path == keep:
                continue
            new = f"{name}__{path.stem}"
            lines = []
            for line in text.split("\n"):
                header = re.match(rf"^(?:[A-Za-z_][^\n;]*\b)?{re.escape(name)}\b", line) and not line.startswith(("//", "/*", " "))
                registration = re.search(rf"&{re.escape(name)}\)", line)
                if header or registration:
                    line = re.sub(rf"\b{re.escape(name)}\b", new, line)
                lines.append(line)
            path.write_text("\n".join(lines))
            renamed += 1
    return renamed


VARIADIC_C_DECL = re.compile(r'^(?:extern "C" )?(?:long|lift_vreg) (\w+)\(\.\.\.\)([^;\n]*);\n', re.M)
# Parameter lists may wrap onto following lines (hand ports are clang-formatted).
C_FUNCTION_DEF = re.compile(r'^(?:extern "C" )?([A-Za-z_][\w *]*?)\s*(\w+)\(([^();{}]*)\)\s*\{', re.M)
# Callers pass integers where the generated body takes pointers, so the typed prototype breaks them.
TYPED_PROTOTYPE_EXCLUDED = {"s3tc_decode", "atitc_decode", "etc1_decode_image", "etc1_decode_block"}
# KNOWN BAD: libjpeg helpers whose callers (0x9890b8, 0x99ae60, 0x99b1f0, 0x99b3f8, 0x99f594) lost every argument in
# the decompile ("FUN_x()"). They stay variadic so the tree builds, but those calls pass garbage and must be
# hand-fixed from the disassembly before the JPEG decode path is exercised. Reported on every typed pass.
DROPPED_ARGUMENT_CALLEES = {"FUN_00986bac", "FUN_0099aa9c", "FUN_0099f3fc"}

# Ghidra's database gives CSSBPManager::GetSSBP(int) no receiver, so every caller is decompiled as
# "GetSSBP((int)manager)" and the slot index (mov w1, #N before the bl) is lost. The index per calling function,
# read from the disassembly; the generator appends it to each GetSSBP call in that body.
# (Ghidra address of the caller, flattened callee name) -> literal arguments to append.
DROPPED_CALL_ARGUMENTS = {
    (0x422974, "CSSBPManager_GetSSBP"): "7",  # CVPDataBase::createLoadLogo
    (0x4bb6f0, "CSSBPManager_GetSSBP"): "5",  # CommonDialog
    (0x4bd71c, "CSSBPManager_GetSSBP"): "5",  # CommonDialog::addLittleWindowUILine1
    (0x4bc104, "CSSBPManager_GetSSBP"): "5",  # CommonDialog
    (0x4be250, "CSSBPManager_GetSSBP"): "5",  # CommonDialog
    # FUN_003e51a8 is CSprSSBP's bounded strcpy (dst, size, <x2 unused>, src), variadic after x2, so Ghidra drops
    # the source (mov x3 before the bl). A tuple gives one literal per call in body order.
    (0x3e4508, "FUN_003e51a8"): "0, param_1",                     # CSprSSBP(char const*, int): the name
    (0x3e624c, "FUN_003e51a8"): ("0, param_2", "0, param_1"),     # checkConfig: config string, then name
}


def append_dropped_arguments(text: str, ghidra_addr: int) -> str:
    """Appends the DROPPED_CALL_ARGUMENTS literals to each matching call in this body."""
    for (addr, callee), extra in DROPPED_CALL_ARGUMENTS.items():
        if addr != ghidra_addr:
            continue
        pattern = re.compile(rf"(?<![\w.>:]){re.escape(callee)}\s*\(")
        out, pos, index = [], 0, 0
        while True:
            m = pattern.search(text, pos)
            if m is None:
                break
            close = matching_paren(text, m.end() - 1)
            if close is None:
                break
            literal = extra if isinstance(extra, str) else extra[min(index, len(extra) - 1)]
            index += 1
            args = text[m.end():close].strip()
            out.append(text[pos:m.end()] + (f"{args}, {literal}" if args else literal) + ")")
            pos = close + 1
        out.append(text[pos:])
        text = "".join(out)
    return text
# Ghidra types these bodies' pointer argument as long, but every caller passes a pointer.
TYPED_PARAM_OVERRIDES = {
    "etc1_pkm_get_width": "void *param_1",
    "etc1_pkm_get_height": "void *param_1",
}
# Typed signatures for C-name externals with no generated definition. The hand bridge in
# native_port/lift/zip_utils_bridge.cpp provides the definition.
TYPED_SIGNATURE_OVERRIDES = {
    "inflateMemoryWithHint": ("long", "unsigned char *, long, unsigned char **, long *, long"),
    # Inlined std::sort over the font corner-name table; hand-ported in lift/font_corner_table_sort_port.cpp.
    "FUN_004b7b2c": ("void", "unsigned int *, unsigned int *"),
    # CSprSSBP's bounded strcpy (vsprintf "%s" of the x3 argument); hand-ported in lift/cspr_ssbp_strcpy_port.cpp.
    "FUN_003e51a8": ("void", "char *, unsigned long, long, const char *"),
    # std::function::operator() on an empty target: __throw_bad_function_call. Hand-ported alongside it.
    "FUN_0040ea94": ("void", "void"),
}
# Decoders whose C-name callers pass a mix of long and pointer arguments. Callers get a macro that
# casts each argument and forwards to a typed bridge in native_port/lift/texture_decode_bridge.cpp.
TYPED_MACRO_BRIDGES = {
    "s3tc_decode": "s3tc_decode_bridge",
    "atitc_decode": "atitc_decode_bridge",
}


CALL_QUALIFIERS = {"__thiscall", "__cdecl", "__stdcall", "__fastcall", "const", "volatile"}
C_TYPE_WORDS = {
    "void", "char", "short", "int", "long", "unsigned", "signed", "bool", "float", "double",
    "size_t", "ssize_t", "uintptr_t", "intptr_t", "uint8_t", "uint16_t", "uint32_t", "uint64_t",
    "int8_t", "int16_t", "int32_t", "int64_t", "byte", "uchar", "ushort", "uint", "ulong",
    "ulonglong", "undefined", "undefined1", "undefined2", "undefined4", "undefined8",
}


def _c_type_ok(piece: str, known: set) -> bool:
    """True when a C parameter or return type can be declared in the engine header.

    Pointers may name any declared type. By-value parameters are limited to scalar types, because
    a by-value struct's ABI depends on a layout that the opaque byte-array bodies don't provide.
    """
    ids = [i for i in re.findall(r"[A-Za-z_]\w*", piece) if i not in CALL_QUALIFIERS]
    if len(ids) >= 2 and ids[-1] not in C_TYPE_WORDS and ids[-1] not in known:
        ids = ids[:-1]  # trailing identifier is the parameter name
    if not ids or not all(i in C_TYPE_WORDS or i in known for i in ids):
        return False
    return "*" in piece or all(i in C_TYPE_WORDS for i in ids)


# Typed prototypes whose generated definition's self type does not match every caller's object.
ENGINE_PROTOTYPE_OVERRIDES = {
    "cocos2d_EventCustom_EventCustom": "void cocos2d_EventCustom_EventCustom(void *self,void *param_1)",
    "cocos2d_EventListenerCustom_init": "uint cocos2d_EventListenerCustom_init(EventListenerCustom *self,void *param_1,function *param_2)",
    "cocos2d_Director_setOpenGLView": "void cocos2d_Director_setOpenGLView(Director *self,GLView *param_1)",
    "cocos2d_RenderState_StateBlock_setBlendSrc": "void cocos2d_RenderState_StateBlock_setBlendSrc(StateBlock *self,int param_2)",
    "cocos2d_RenderState_StateBlock_setBlendDst": "void cocos2d_RenderState_StateBlock_setBlendDst(StateBlock *self,int param_2)",
    "cocos2d_RenderState_StateBlock_setDepthFunction": "void cocos2d_RenderState_StateBlock_setDepthFunction(StateBlock *self,int param_2)",
}


def engine_typed_prototypes(out_dir, wanted: set, known: set) -> dict:
    """Maps engine symbols to (typed signature, extern "C" flag) of their generated definition.

    engine_stubs.h declares these as variadic. Callers then pass arguments in the stack convention,
    but the definition reads them from registers on Apple arm64. Only names whose definitions all share
    one usable signature are returned. Overloads (e.g. Value(Value*) and Value(int)) and unusable
    definitions keep the variadic declaration. The flag keeps the prototype's linkage equal to the
    definition's, since C++ definitions are mangled and must be declared outside extern "C".
    """
    overrides = {name: proto for name, proto in ENGINE_PROTOTYPE_OVERRIDES.items() if name in wanted}
    signatures: dict[str, set] = {}
    c_linked: set[str] = set()
    excluded = cmake_excluded_addresses()
    for path in sorted(out_dir.glob("*.c")):
        # A body CMake excludes is not linked, so its (often mistyped) signature must not become the prototype.
        if re.fullmatch(r"0x[0-9a-f]+", path.stem) and int(path.stem, 16) in excluded:
            continue
        text = path.read_text()
        for name in overrides:
            if f'LIFT_C_LABEL("{name}")' in text:
                c_linked.add(name)
        for m in C_FUNCTION_DEF.finditer(text):
            name = m.group(2)
            if name not in wanted:
                continue
            if m.group(0).startswith('extern "C"') or f'LIFT_C_LABEL("{name}")' in text:
                c_linked.add(name)
            signatures.setdefault(name, set()).add(_typed_definition(text, m, name, known))
    protos = dict(overrides)
    for name, sigs in signatures.items():
        if name in protos or None in sigs:
            continue
        if len(sigs) == 1:
            protos[name] = next(iter(sigs))
        elif name not in c_linked:
            # Several C++-linkage bodies (CSprSSBP(char const*, int) and CSprSSBP(int)) are plain overloads: declare
            # each on one line so the header keeps one declaration line per name.
            by_types = {_parameter_types(sig): sig for sig in sorted(sigs)}
            protos[name] = "; ".join(by_types.values())
    return {name: (proto, name in c_linked) for name, proto in protos.items()}


def _parameter_types(proto: str) -> tuple:
    """The parameter list of a prototype with the parameter names removed, for overload comparison."""
    params = proto[proto.index("(") + 1:proto.rindex(")")]
    return tuple(re.sub(r"\b\w+$", "", p.strip()).strip() for p in params.split(",") if p.strip())


def _typed_definition(text: str, m, name: str, known: set):
    """Returns the typed prototype of one generated definition, or None when it cannot be declared."""
    if "halt_baddata" in text[m.end():m.end() + 200]:
        return None
    # A generated body can return void where callers use a value, so the table replaces only that case.
    ret = " ".join(t for t in m.group(1).split() if t not in CALL_QUALIFIERS)
    if ret == "void":
        ret = ENGINE_STUB_RETURN_TYPES.get(name, ret)
    params = m.group(3).strip()
    if "..." in params or not _c_type_ok(ret, known):
        return None
    if params in ("", "void"):
        # Zero-argument generated bodies return void, but callers often use a value. Keep them untyped.
        if ret == "void":
            return None
        plist = "void"
    elif all(_c_type_ok(p, known) for p in params.split(",")):
        plist = params
    else:
        return None
    return f"{ret} {name}({plist})"


LIFT_C_LABELED_DEF = re.compile(r'lift_c_\w+\(([^()]*)\)\s*LIFT_C_LABEL\("(\w+)"\)')
RETURN_TYPE_BEFORE = re.compile(r"\b(?:void|long|int|bool|uint|byte|float|double|char|short|ulong|size_t|lift_vreg|undefined\d*)\s*\**\s*$")
CMAKE_EXCLUDED_BLOCK = re.compile(r"set\(LIFT_GAME_EXCLUDED\b(.*?)\n\)", re.S)


def cmake_excluded_addresses() -> set:
    """Addresses listed in LIFT_GAME_EXCLUDED; their generated bodies are not linked."""
    block = CMAKE_EXCLUDED_BLOCK.search((ROOT / "native_port" / "CMakeLists.txt").read_text())
    if block is None:
        return set()
    body = "\n".join(line.split("#", 1)[0] for line in block.group(1).splitlines())
    return {int(tok, 16) for tok in re.findall(r"\b0x([0-9a-fA-F]+)\b", body)}


def split_top_level(args: str) -> list:
    """Splits a C argument list on commas outside parentheses, brackets, braces, and string literals."""
    if not args.strip():
        return []
    parts, depth, quote, start, i = [], 0, None, 0, 0
    while i < len(args):
        c = args[i]
        if quote:
            if c == "\\":
                i += 1
            elif c == quote:
                quote = None
        elif c in "\"'":
            quote = c
        elif c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "," and depth == 0:
            parts.append(args[start:i].strip())
            start = i + 1
        i += 1
    parts.append(args[start:i].strip())
    return parts


def matching_paren(text: str, open_idx: int):
    depth, quote, i = 0, None, open_idx
    while i < len(text):
        c = text[i]
        if quote:
            if c == "\\":
                i += 1
            elif c == quote:
                quote = None
        elif c in "\"'":
            quote = c
        elif c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return None


def labeled_c_arities(paths) -> dict:
    """Maps each LIFT_C_LABEL name to its argument count; None when definitions disagree or are variadic."""
    arities: dict = {}
    for path in paths:
        for m in LIFT_C_LABELED_DEF.finditer(path.read_text()):
            params = m.group(1).strip()
            count = None if "..." in params else (0 if params in ("", "void") else len(split_top_level(params)))
            name = m.group(2)
            arities[name] = count if name not in arities or arities[name] == count else None
    return arities


def wrap_typed_calls(text: str, arities: dict) -> str:
    """Casts every argument of a call to a fixed-arity image-library name to long.

    A typed declaration plus long-cast arguments makes C++ pick the typed overload. Calls whose argument
    count differs from the definition are left unchanged so the compiler reports them.
    """
    names = sorted(arities, key=len, reverse=True)
    if not names:
        return text
    pattern = re.compile(r"(?<![\w.>:])(" + "|".join(map(re.escape, names)) + r")\s*\(")
    out, pos = [], 0
    while True:
        m = pattern.search(text, pos)
        if m is None:
            break
        if RETURN_TYPE_BEFORE.search(text, max(pos, m.start() - 40), m.start()):
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        close = matching_paren(text, m.end() - 1)
        if close is None:
            break
        args = split_top_level(text[m.end():close])
        if len(args) != arities[m.group(1)]:
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        casted = [f"(long)({wrap_typed_calls(arg, arities)})" for arg in args]
        out.append(text[pos:m.start()] + f"{m.group(1)}({', '.join(casted)})")
        pos = close + 1
    out.append(text[pos:])
    return "".join(out)


def typed_image_calls(out_dir, native_dir, image_names: set) -> dict:
    """Gives the image-library names fixed-arity prototypes in the generated caller files.

    Returns the arity map used for the header. Excluded generated bodies are not linked, so they do not
    define a signature. Names with conflicting or variadic definitions keep their variadic prototype.
    """
    excluded = cmake_excluded_addresses()
    definitions = [p for p in sorted(out_dir.glob("*.c"))
                   if not re.fullmatch(r"0x[0-9a-f]+", p.stem) or int(p.stem, 16) not in excluded]
    definitions += sorted(native_dir.glob("*.cpp"))
    typed = {name: n for name, n in labeled_c_arities(definitions).items()
             if name in image_names and n is not None and name not in IMAGE_PROTOTYPES}
    if not typed:
        return typed
    for path in sorted(out_dir.glob("*.c")):
        text = path.read_text()
        for name in typed:
            text = re.sub(rf'^(?:extern "C" )?long {re.escape(name)}\(\.\.\.\);\n', "", text, flags=re.M)
        new_text = wrap_typed_calls(text, typed)
        if new_text != path.read_text():
            path.write_text(new_text)
    return typed


def param_types(params: str) -> list:
    """Parameter type list of a C parameter string ("long *param_1,int param_2" -> ["long *", "int"])."""
    types = []
    for part in split_top_level(params):
        part = part.strip()
        if not part or part == "void":
            continue
        # Drop the trailing identifier; keep pointer stars with the type.
        types.append(re.sub(r"\s*\b\w+$", "", part).strip() or part)
    return types


def cast_call_args(text: str, name: str, types: list) -> str:
    """Casts every argument of each `name(...)` call to the declared parameter type when the arity matches.

    Declarations and definitions (a return type precedes the name) are left alone, and so are calls with a
    different argument count, which the compiler then reports.
    """
    pattern = re.compile(rf"(?<![\w.>:]){re.escape(name)}\s*\(")
    out, pos = [], 0
    while True:
        m = pattern.search(text, pos)
        if m is None:
            break
        if RETURN_TYPE_BEFORE.search(text, max(pos, m.start() - 40), m.start()):
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        close = matching_paren(text, m.end() - 1)
        if close is None:
            break
        args = split_top_level(text[m.end():close])
        if len(args) != len(types):
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        casted = [a.strip() if a.strip().startswith(f"({t})(") else f"({t})({a.strip()})" for t, a in zip(types, args)]
        out.append(text[pos:m.start()] + f"{name}({', '.join(casted)})")
        pos = close + 1
    out.append(text[pos:])
    return "".join(out)


TYPED_FUN_EXTERN = re.compile(r'^extern "C" ([\w \*]+?) (FUN_[0-9a-f]+)\(([^()\n]*)\)([^;\n]*);\n', re.M)


def typed_external_prototypes(out_dir) -> int:
    """Replaces variadic C-name prototypes with the typed signature of the generated body.

    A variadic prototype is a different C++ overload from a typed definition, so the definition
    gets mangled and the C symbol stays undefined. It also passes arguments in the wrong registers
    on Apple arm64. Names without a usable typed body keep their variadic prototype.
    """
    texts = {path: path.read_text() for path in sorted(out_dir.glob("*.c"))}
    # FUN_ bodies are typed too: a variadic caller declaration puts the arguments on the stack on Apple arm64
    # while the body reads registers. LAB_ names are code labels, not callables.
    variadic_names = {
        m.group(1) for text in texts.values() for m in VARIADIC_C_DECL.finditer(text)
        if not m.group(1).startswith("LAB_") and m.group(1) not in TYPED_PROTOTYPE_EXCLUDED
        and m.group(1) not in DROPPED_ARGUMENT_CALLEES
    }
    for name in sorted(DROPPED_ARGUMENT_CALLEES):
        print(f"typed_external_prototypes: {name} kept variadic; its callers dropped the arguments (KNOWN BAD, see DROPPED_ARGUMENT_CALLEES)")
    # FUN_ externs typed by an earlier pass stay candidates, so the pass is idempotent.
    variadic_names |= {m.group(2) for text in texts.values() for m in TYPED_FUN_EXTERN.finditer(text)} - DROPPED_ARGUMENT_CALLEES
    typed: dict[str, tuple] = {}
    for path, text in texts.items():
        for m in C_FUNCTION_DEF.finditer(text):
            name, params = m.group(2), m.group(3).strip()
            if name not in variadic_names or name in typed or "..." in params or params == "void":
                continue
            body = text[m.end():m.end() + 200]
            if "halt_baddata" in body:
                continue
            if name in TYPED_PARAM_OVERRIDES:
                params = TYPED_PARAM_OVERRIDES[name]
            typed[name] = (path, m.group(1).strip(), params, m.group(0))
    for name, (ret, params) in TYPED_SIGNATURE_OVERRIDES.items():
        typed[name] = (None, ret, params, None)
    # A FUN_ body whose decompile returns void but whose callers use a value cannot be typed consistently; its
    # callers keep the variadic declaration and the name is reported for hand attention.
    value_used = set()
    for text in texts.values():
        for name in re.findall(r"(?:=|return|\(\w[\w \*]*\))\s*(FUN_[0-9a-f]+)\s*\(", text):
            value_used.add(name)
    for name in [n for n in typed if n.startswith("FUN_") and typed[n][1].split()[-1] == "void" and n in value_used]:
        print(f"typed_external_prototypes: {name} returns void but a caller uses its value; kept variadic")
        del typed[name]
    changed = 0
    for path, text in texts.items():
        original = text
        for m in list(VARIADIC_C_DECL.finditer(original)):
            name = m.group(1)
            if name in HOST_C_PROTOTYPES:
                # host_c_bridge.h, included by ghidra_shim.h, provides the typed wrapper.
                text = text.replace(m.group(0), "", 1)
                continue
            if name in TYPED_MACRO_BRIDGES and f"lift_reg_{name}(" not in original:
                bridge = TYPED_MACRO_BRIDGES[name]
                text = text.replace(m.group(0), (
                    f'extern "C" void {bridge}(void *, void *, int, int, int);\n'
                    f"#define {name}(a, b, c, d, e) {bridge}((void *)(a), (void *)(b), (c), (d), (e))\n"
                ), 1)
                continue
            if name not in typed:
                continue
            def_path, ret, params, def_header = typed[name]
            if def_path == path:
                text = text.replace(m.group(0), "", 1)
                if not def_header.startswith('extern "C" '):
                    text = text.replace(def_header, 'extern "C" ' + def_header, 1)
            else:
                text = text.replace(m.group(0), f'extern "C" {ret} {name}({params}){m.group(2)};\n', 1)
                if name.startswith("FUN_"):
                    text = cast_call_args(text, name, param_types(params))
        # Typed FUN_ externs from an earlier pass: cast their call arguments too, and revert the ones whose
        # body is no longer typable to the variadic declaration.
        for m in list(TYPED_FUN_EXTERN.finditer(text)):
            name, params, suffix = m.group(2), m.group(3), m.group(4)
            if name in typed and typed[name][0] != path:
                text = cast_call_args(text, name, param_types(params))
            elif name not in typed:
                text = text.replace(m.group(0), f"long {name}(...){suffix};\n", 1)
        if text != original:
            path.write_text(text)
            changed += 1
    return changed


def write_host_c_bridge_header() -> None:
    """Writes host_c_bridge.h from HOST_C_PROTOTYPES (see the table's comment)."""
    lines = [
        "// Generated by matching/lift_boot.py from HOST_C_PROTOTYPES. Do not edit by hand.",
        "//",
        "// Each host C entry point gets an asm-labelled typed declaration (lift_host_NAME) and a template",
        "// wrapper with the C name. Generated bodies call the wrapper, which casts every argument to the",
        "// declared type, so the call uses the real ABI regardless of how loosely Ghidra typed the arguments.",
        "// Hand ports may still declare the C function with its exact signature; that overload coexists with",
        "// the template and wins on an exact match.",
        "#pragma once",
        "",
        "#include <cstdint>",
        "#include <cstring>",
        "#include <type_traits>",
        "",
        "#ifndef LIFT_C_LABEL",
        "#define LIFT_ASM_STR_(x) #x",
        "#define LIFT_ASM_STR(x) LIFT_ASM_STR_(x)",
        "#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)",
        "#endif",
        "",
        "// Casts one call argument to the declared parameter type. Integers and pointers convert through",
        "// uintptr_t; a 32-bit integer passed for a float is the decompiler's undefined4 view of the float's",
        "// bits, so it is reinterpreted rather than converted. A byte passed for a pointer is a data-symbol",
        "// macro used where its address was meant, which is a generator bug, so it does not compile.",
        "template <class T, class A>",
        "inline T lift_host_arg(A a) {",
        "    if constexpr (std::is_pointer_v<T>) {",
        "        static_assert(!(std::is_integral_v<A> && sizeof(A) == 1), \"byte passed where a pointer is expected\");",
        "        if constexpr (std::is_pointer_v<A> || std::is_null_pointer_v<A>) {",
        "            return (T)a;",
        "        } else {",
        "            return (T)(uintptr_t)a;",
        "        }",
        "    } else if constexpr (std::is_floating_point_v<T>) {",
        "        if constexpr (std::is_integral_v<A> && sizeof(A) == sizeof(T)) {",
        "            T bits;",
        "            std::memcpy(&bits, &a, sizeof bits);",
        "            return bits;",
        "        } else {",
        "            return (T)a;",
        "        }",
        "    } else {",
        "        if constexpr (std::is_pointer_v<A>) {",
        "            return (T)(uintptr_t)a;",
        "        } else {",
        "            return (T)a;",
        "        }",
        "    }",
        "}",
        "",
    ]
    for name, (ret, params) in HOST_C_PROTOTYPES.items():
        lines.append(f'extern "C" {ret} lift_host_{name}({", ".join(params) or "void"}) LIFT_C_LABEL("{name}");')
        if params:
            tparams = ", ".join(f"class A{i}" for i in range(len(params)))
            args = ", ".join(f"A{i} a{i}" for i in range(len(params)))
            casts = ", ".join(f"lift_host_arg<{p}>(a{i})" for i, p in enumerate(params))
            lines.append(f"template <{tparams}> inline {ret} {name}({args}) {{ return lift_host_{name}({casts}); }}")
        else:
            lines.append(
                f"template <class... Unused> inline {ret} {name}(Unused...) {{"
                f' static_assert(sizeof...(Unused) == 0, "{name} takes no arguments"); return lift_host_{name}(); }}'
            )
        lines.append("")
    HOST_C_BRIDGE_PATH.write_text("\n".join(lines))


def write_host_symbols(bindings: list) -> None:
    """Writes the host bindings for Android copies of runtime functions that the generator skipped."""
    lines = [
        "// Generated by matching/lift_boot.py. Binds the original vaddr of each runtime function to the host implementation.",
        "#include <dlfcn.h>",
        "#include <cstdio>",
        '#include "native_port/lift/fn_table.h"',
        "",
        "namespace {",
        "struct lift_host_binding {",
        "    lift_host_binding(unsigned long vaddr, const char *name, const char *fallback) {",
        "        void *fn = dlsym(RTLD_DEFAULT, name);",
        "        if (!fn && fallback) {",
        "            fn = dlsym(RTLD_DEFAULT, fallback);",
        "        }",
        "        if (!fn) {",
        '            std::fprintf(stderr, "lift: host symbol %s not found (vaddr 0x%lx)\\n", name, vaddr);',
        "            return;",
        "        }",
        "        lift_fn_table()[vaddr] = fn;",
        "    }",
        "};",
        "}  // namespace",
        "",
    ]
    for name, vaddr in sorted(set(bindings), key=lambda b: b[1]):
        fallback = HOST_SYMBOL_ALIASES.get(name)
        fallback_arg = f'"{fallback}"' if fallback else "nullptr"
        lines.append(f'static const lift_host_binding lift_host_{vaddr:x}({vaddr:#x}UL, "{name}", {fallback_arg});')
    (ROOT / "native_port" / "lift" / "host_symbols.cpp").write_text("\n".join(lines) + "\n")


CLASS_VALUE_RETURN = re.compile(r"^(\w+)(\s+__thiscall\s+\w+\()", re.M)
BYTE_DEREF_CLASS_PTR = re.compile(r"\(byte\)\*(\w+)\b(?![\[(])")
LOCAL_PARTIAL = re.compile(r"\b([A-Za-z_]\w*)\._(\d+)_(\d+)_")
RETURN_DATA_ADDRESS = re.compile(r"\breturn &((?:DAT|PTR|UNK)_\w+);")
GETINSTANCE_ASSIGN = re.compile(r"^(\s*)(\w+) = (cocos2d_\w+_(?:getInstance|create)\(\));", re.M)
INT_CAST_POINTER_LOCAL = re.compile(r"\(int\)(this_\d+|self|p[A-Za-z]Var\d+|p\w*Stack_\w+)\b")


def rewrite_game_class_bodies(text: str, class_names: set) -> str:
    """Fixes the decompiler idioms that game-class bodies (opaque, blob-sized classes) hit.

    - A class name used as a by-value return type is Ghidra guessing; the body returns a byte, so it becomes
      unsigned long.
    - "var[0x49]" on a class-typed pointer is a byte offset (the class has no layout), so it indexes bytes.
    - "(byte)*ptr" on a class pointer reads its first byte.
    - "local._4_4_" is the 4-byte lane at offset 4 of the local.
    - "return &DAT_x;" takes the definition's return type.
    - "lVar = X_getInstance();" / "lVar = X_create();" keep the integer local Ghidra chose.
    - "(int)ptr_local" at a call keeps the whole pointer; the decompiler mistyped the parameter.
    """
    head, sep, body = text.partition("{")
    if not sep:
        return text
    m = CLASS_VALUE_RETURN.search(head)
    if m and m.group(1) in class_names:
        head = head[: m.start(1)] + "unsigned long" + head[m.end(1):]
    if class_names:
        class_alt = "|".join(sorted(map(re.escape, class_names)))
        ptr_vars = set(re.findall(rf"\b(?:{class_alt}) \*(\w+)\b", head + body))
        for var in ptr_vars:
            # Indexing and + arithmetic on a layout-less class pointer are in bytes.
            body = re.sub(rf"(?<![\w.>]){re.escape(var)}\[([^\[\]]+)\]", rf"((unsigned char *){var})[\1]", body)
            body = re.sub(rf"(?<![\w.>*&]){re.escape(var)}\s*\+\s*(?!=)", rf"((unsigned char *){var}) + ", body)
            body = re.sub(rf"(?<![\w)*\s])\*{re.escape(var)}\b(?![\w\[(.-])", rf"(*(unsigned char *){var})", body)
            body = re.sub(rf"(?<=[=(,!&|<>+\-*/?:] )\*{re.escape(var)}\b(?![\w\[(.-])", rf"(*(unsigned char *){var})", body)
            body = re.sub(rf"^(\s*)\*{re.escape(var)}\b(?![\w\[(.-])", rf"\1(*(unsigned char *){var})", body, flags=re.M)
        # "*(Cls *)expr" reads the byte at expr (a bool/enum Ghidra typed with the class).
        body = re.sub(rf"\*\((?:{class_alt}) \*\)", "*(unsigned char *)", body)
        # Register temporaries (XVarN) of a class type are scalars: Ghidra types a bool/enum with the class.
        body = re.sub(rf"^(\s+)(?:{class_alt}) ([A-Z]Var\d+);$", r"\1unsigned char \2;", body, flags=re.M)
        # "(Cls)value" stored into or compared with one of those bytes is a byte cast.
        body = re.sub(rf"\((?:{class_alt})\)(?=\s*[\w(!~-])", "(unsigned char)", body)
        # A by-value parameter or local of a layout-less class is the byte (enum/bool) Ghidra typed with the class.
        unsized = "|".join(sorted(map(re.escape, class_names - set(GAME_OBJECT_SIZES) - set(COCOS_BLOB_SIZES))))
        if unsized:
            head = re.sub(rf"(?<![\w*])(?:{unsized}) (\w+)(?=\s*[,)])", r"unsigned char \1", head)
            body = re.sub(rf"^(\s+)(?:{unsized}) (\w+);$", r"\1unsigned char \2;", body, flags=re.M)
    # Ghidra's basic_string is a layout-less 1-byte type, so "+ n" and "[n]" on a lift_string pointer are byte
    # offsets into the 24-byte blob (size word at +8, data pointer at +0x10, short data at +1).
    for var in set(re.findall(r"\blift_string \*(\w+)\b", head + body)):
        body = re.sub(rf"(?<![\w.>]){re.escape(var)}\[([^\[\]]+)\]", rf"((unsigned char *){var})[\1]", body)
        body = re.sub(rf"(?<![\w.>*&]){re.escape(var)}\s*\+\s*(?!=)", rf"((unsigned char *){var}) + ", body)
    body = BYTE_DEREF_CLASS_PTR.sub(r"*(unsigned char *)\1", body)
    body = re.sub(r"\b([A-Za-z_]\w*)\._(\d+)_3_ =\s*([^;]+);", r"lift_store_n(&\1, \2, 3, (uint64_t)(\3));", body, flags=re.S)
    body = re.sub(r"\b([A-Za-z_]\w*)\._(\d+)_3_\b", r"lift_load(&\1, \2, 3)", body)
    body = LOCAL_PARTIAL.sub(
        lambda m: f"(*(uint{int(m.group(3)) * 8}_t *)((char *)&{m.group(1)} + {m.group(2)}))"
        if m.group(3) in ("1", "2", "4", "8") else m.group(0),
        body,
    )
    definition = C_FUNCTION_DEF.search(head + "{")
    if definition:
        ret = " ".join(t for t in definition.group(1).split() if t not in CALL_QUALIFIERS)
        body = RETURN_DATA_ADDRESS.sub(rf"return ({ret})&\1;", body)
    body = GETINSTANCE_ASSIGN.sub(r"\1\2 = (decltype(\2))\3;", body)
    body = INT_CAST_POINTER_LOCAL.sub(r"(long)(uintptr_t)\1", body)
    # A local that receives a widened pointer (VAR = (long)(uintptr_t)...) must itself be pointer-width, or the
    # store truncates the pointer back to 32 bits. Ghidra declared it as a 32-bit integer; promote it to long.
    for var in set(re.findall(r"\b(\w+) = \(long\)\(uintptr_t\)", body)):
        body = re.sub(rf"^(\s+)(?:u?int|undefined4)\s+{re.escape(var)};$", rf"\1long {var};", body, flags=re.M)
    return head + sep + body


DROPPED_RETURN_CHECK = re.compile(r"__stack_chk_fail\((\w+)\);")


def recover_dropped_return(text: str) -> str:
    """A void body that passes a local to __stack_chk_fail(VAR) returns VAR: Ghidra lost the x0 result but kept the
    value live into the epilogue. Runs on the raw decompile: the return type becomes unsigned long and every
    `return;` returns VAR."""
    m = DROPPED_RETURN_CHECK.search(text)
    if m is None:
        return text
    var = m.group(1)
    head, sep, body = text.partition("{")
    if not sep:
        return text
    signature = re.sub(r"/\*.*?\*/", "", head, flags=re.S)
    if not re.search(r"(?m)^void\b", signature):
        return text
    # The last "void" at a line start in the head is this definition's return type.
    idx = head.rfind("\nvoid")
    if idx < 0:
        if not head.startswith("void"):
            return text
        idx = -1
    head = head[:idx + 1] + "unsigned long" + head[idx + 1 + 4:]
    body = body.replace(f"__stack_chk_fail({var});", "__stack_chk_fail();")
    body = re.sub(r"\breturn;", f"return {var};", body)
    return head + sep + body


BYTE_FLAG_GETTER = re.compile(r"^([A-Z]\w*) (__thiscall )?(\w+)\((\1 \*self)\)\s*\n\s*\{\s*\n\s*return self\[(0x[0-9a-f]+|\d+)\];", re.M)


def byte_flag_getter_return(text: str) -> str:
    """A getter Ghidra types as returning its own (byte-typed) class returns the flag byte at that offset as bool
    (Texture2D::hasPremultipliedAlpha, Configuration::supportsNPOT)."""
    return BYTE_FLAG_GETTER.sub(lambda m: f"bool {m.group(2) or ''}{m.group(3)}({m.group(4)})\n\n{{\n  return ((unsigned char *)self)[{m.group(5)}] != 0;", text)


def final_pointer_casts(text: str) -> str:
    """Casts that depend on rewrites made late in the pipeline (byte arithmetic on class pointers)."""
    # A destructor run over array elements by byte offset takes the element class pointer.
    text = re.sub(r"\b((?:cocos2d_|ss_)?(\w+)_dtor)\((\(\(unsigned char \*\)\w+\) [^;]*?)\);", r"\1((\2 *)(\3));", text)
    # "*(T **)(...) = ((unsigned char *)x) + n;" stores a byte-offset address into a typed pointer slot.
    text = re.sub(r"(\*\(([\w ]+?\*)\*\)\([^;\n]*?\)) = (\(\(unsigned char \*\)[^;\n]*);", r"\1 = (\2)(\3);", text)
    # Comparisons between a byte-offset address and a class pointer compare addresses.
    text = re.sub(r"(\(\(unsigned char \*\)\w+\)(?: \+ [\w* ]+?)?) (==|!=) \((\w+) \*\)(?=\s*\(?\w)", r"\1 \2 (unsigned char *)", text)
    text = re.sub(r"\b([A-Za-z_]\w*) (==|!=) (\(\(unsigned char \*\)\w+\) \+ )", r"(unsigned char *)\1 \2 \3", text)
    text = re.sub(r"(\(\(unsigned char \*\)\w+\)(?: \+ [\w* ]+?)+) (==|!=) ([A-Za-z_]\w*)\)", r"\1 \2 (unsigned char *)\3)", text)
    text = re.sub(r"(\(\(unsigned char \*\)\w+\)(?: \+ [\w* ]+?)+) (==|!=) \((\w+) \*\)\(", r"\1 \2 (unsigned char *)(", text)
    # "(*((T **)(...))) = lift_new(n)" and "(*((T **)(...))) + off": a class pointer read back from a slot.
    text = re.sub(r"(\(\*\(\((\w+) \*\*\)\([^;=]*?\)\)\)) = lift_new\(", r"\1 = (\2 *)lift_new(", text)
    text = re.sub(r"(\(\*\(\(\w+ \*\*\)\((?:[^()]|\([^()]*\))*\)\)\)) \+ ", r"((unsigned char *)\1) + ", text)
    # "(lift_string)0" stored into a string blob's first byte is the short-form size byte.
    text = re.sub(r"\(lift_string\s*\)(?=\s*[\w(])", "(unsigned char)", text)
    # Indexing a void * local (a map node Ghidra left untyped) is in bytes.
    text = re.sub(r"(?<![\w.>])(p_Var\d+)\[", r"((unsigned char *)\1)[", text)
    # "p = ((unsigned char *)p) + n;" walks a typed pointer in bytes; keep its type.
    text = re.sub(r"\b(\w+) = \(\(unsigned char \*\)\1\) \+ ([^;\n]*);", r"\1 = (decltype(\1))(((unsigned char *)\1) + \2);", text)
    # "lVar = Name(...)" / "uVar = Name(...)": a call result Ghidra kept in an integer temporary; pointers convert.
    text = re.sub(r"\b([lu]Var\d+) = ((?!lift_|sizeof\b|return\b)[A-Za-z_]\w*\()", r"\1 = (decltype(\1))\2", text)
    return text


class LiftContext:
    """Shared state accumulated while lifting rows: declaration sets for the headers and registrations."""

    def __init__(self, shim_text: str, emitted_fun: frozenset):
        self.shim_text = shim_text
        self.emitted_fun = emitted_fun
        self.engine_names: set = set()
        self.data_names: set = set()
        self.opaque_names: set = set()
        self.sized = load_measured_sizes()
        self.image_names: set = set()
        self.cocos_types: set = set()
        self.libcxx_skipped: list = []
        self.host_bindings: list = []
        self.label_refs: set = set()


def lift_row(decomp_dir, cols: list, ctx: LiftContext) -> bool:
    """Lifts one decompiled function into OUT_DIR. Returns True when a body file was written."""
    shim_text = ctx.shim_text
    emitted_fun = ctx.emitted_fun
    engine_names = ctx.engine_names
    data_names = ctx.data_names
    opaque_names = ctx.opaque_names
    sized = ctx.sized
    image_names = ctx.image_names
    cocos_types = ctx.cocos_types
    libcxx_skipped = ctx.libcxx_skipped
    host_bindings = ctx.host_bindings
    label_refs = ctx.label_refs
    src = decomp_dir / cols[2]
    dst = OUT_DIR / cols[2]
    host_header = FUNCTION_HEADER.search(src.read_text())
    # Only PLT stubs and external symbols are host functions: a game function in .text (vaddr 0x2d8820-0x8c7118)
    # can share a short name with one (Scene::exit, RenderQueue::realloc, DrawPrimitives::free, cocos2d::log).
    host_va = int(host_header.group(2), 16) - GHIDRA_TO_VADDR if host_header else 0
    if host_header and not (0x2d8820 <= host_va < 0x8c7118) and (
            host_header.group(1) in HOST_SYMBOLS or HOST_IMPORT.match(host_header.group(1))):
        dst.unlink(missing_ok=True)
        host_bindings.append((host_header.group(1), int(host_header.group(2), 16) - GHIDRA_TO_VADDR))
        return False
    text = typed_data_loads(rewrite_jnihelper_calls(rewrite_bare_member_calls(rewrite_bare_engine_ctor(rewrite_ref_base_ctor(rewrite_logic_error(rewrite_ctor_on_object(lift_vector_registers(byte_address_incomplete_pointers(
        rewrite(recover_dropped_return(src.read_text()), engine_names, data_names, opaque_names, sized), sized
    )))))))))
    text = rewrite_ref_release_receiver(text)
    text = rewrite_state_block_create(text)
    text = rewrite_director_init_functor_capture(text)
    text = recover_asstring_sret(text, cols[2])
    text = fix_pointer_stores_and_stack_check(text)
    text = fix_pointer_casts(text)
    text = fix_switch_tables(text)
    text = fix_zlib_call_args(text)
    text = fix_pointer_call_args(text)
    text = rewrite_node_int_emplace(text)
    text = rewrite_jmp_buf(text)
    text = rewrite_nested_event_types(text)
    text = rewrite_forward_only_static_calls(text)
    text = rewrite_explicit_member_calls(text)
    text = rewrite_state_block_setters(text)
    text = rewrite_list_entry_byte_stores(text)
    text = rewrite_value_scalar_casts(text)
    text = rewrite_vector_slow_push_backs(text)
    text = rewrite_stable_sorts(text)
    text = cast_self_field_returns(text)
    text = cast_void_slot_stores(text)
    text = rewrite_image_flags_and_sentinels(text)
    text = rewrite_class_byte_field_reads(text)
    text = rewrite_value_first_byte_reads(text)
    text = rewrite_bare_label_returns(text)
    text = rewrite_lift_string_std_qualifier(text)
    text = rewrite_clock_and_size_assign(text)
    text = rewrite_label_array_indexing(text)
    text = rewrite_shader_precision_literals(text)
    text = rewrite_ptr_s_value_reads(text)
    text = rewrite_data_pointer_singletons(text)
    text = rewrite_pointer_compares_and_labels(text)
    text = rewrite_ptr_slot_derefs(text, data_names)
    text = cast_data_pointer_stores(text)
    text = cast_object_label_arithmetic(text)
    text = read_lift_string_first_byte(text)
    text = cast_void_pointer_arithmetic(text)
    text = cast_pointer_truncations(text)
    if cols[2] == POOL_MANAGER_GET_INSTANCE_FILE:
        text = return_pool_manager_singleton(text)
    text = rewrite_game_class_bodies(text, set(sized) | opaque_names)
    text = final_pointer_casts(text)
    text = byte_flag_getter_return(text)
    text = recover_dropped_return(text)
    text = append_dropped_arguments(text, int(cols[1], 16))
    # The decompiler's header comment repeats the demangled name (e.g. "(cocos2d::Node*)"), so only the
    # declaration itself decides whether this is an out-of-class libc++/engine member definition.
    signature = re.sub(r"/\*.*?\*/", "", text.split("{", 1)[0], flags=re.S)
    # Free functions whose decompiler header comment names cocos2d:: types (the unz bodies), not members.
    if cols[2] not in FREE_FUNCTIONS_WITH_ENGINE_COMMENTS and re.search(r"\b(?:std|cocos2d)::|\blift_string_\w+\s*\(", signature):
        # Out-of-class definitions of libc++ or engine members cannot compile: the engine
        # classes are not declared and their layouts are unknown. lift_string helpers
        # stay opaque, so their bodies are skipped and the shim declarations are used.
        libcxx_skipped.append(f"{cols[2]}\t{' '.join(signature.split())[:200]}")
        dst.unlink(missing_ok=True)
        return False
    image_names.update(IMAGE_LIB_CALL.findall(text))
    # Incomplete declarations only: lets bodies name cocos2d types without knowing layouts.
    cocos_types.update(COCOS_TYPE_REF.findall(text))
    # Calls to address-named functions defined in other files, and NEON intrinsics, need a
    # variadic prototype in this translation unit. Variadic matches the engine stub convention.
    defined_here = set(FUN_DEF.findall(text.split("{", 1)[0]))
    needed = sorted(
        name for name in (set(FUN_REF.findall(text)) | set(NEON_REF.findall(text))) - defined_here - SHIM_FORWARDED_FUNCTIONS
        # The shim declares the NEON helpers with real types; a variadic redeclaration would be a second overload.
        if not re.search(rf"\b{re.escape(name)}\s*\(", shim_text)
    )
    vector_results = set(NEON_VECTOR_RESULT.findall(text))
    c_api_names = sorted(
        name for name in set(C_API_REF.findall(text)) - defined_here
        # pthread.h (included by the shim) declares pthread_*, so a variadic redeclaration conflicts.
        # host_c_bridge.h (included by the shim) provides the HOST_C_PROTOTYPES wrappers.
        if not name.startswith("pthread_") and name not in HOST_C_PROTOTYPES
        and not re.search(rf"\b{re.escape(name)}\s*\(", shim_text)
    )
    def defined_in(qualified: str) -> bool:
        # A definition has a body after its parameter list; a prototype ends with ';'.
        return re.search(rf"^[^\n;()]*\b{re.escape(qualified)}\s*\([^;{{}}]*?\)\s*\{{", text, re.M) is not None

    external = [
        name for name in EXTERNAL_FUNCTIONS
        if re.search(rf"\b{name}\s*\(", text) and not defined_in(name)
        and not re.search(rf"\b{name}\s*\(", shim_text)
    ]
    namespaces: dict[str, set[str]] = {}
    for ns, name in NAMESPACED_CALL.findall(text):
        if not defined_in(f"{ns}::{name}"):
            namespaces.setdefault(ns, set()).add(name)
    prelude = "".join(
        f"{FUNCTION_PROTOTYPES[name]}{c_label_attr(name, emitted_fun)};\n" if name in FUNCTION_PROTOTYPES
        else f"{'lift_vreg' if name in vector_results else 'long'} {name}(...){c_label_attr(name, emitted_fun)};\n"
        for name in needed
    ) + "".join(
        f'extern "C" {C_API_PROTOTYPES[name]};\n' if name in C_API_PROTOTYPES
        else f'extern "C" long {name}(...);\n'
        for name in c_api_names
    )
    prelude += "".join(f"{EXTERNAL_PROTOTYPES.get(name, f'long {name}(...)')};\n" for name in external)
    prelude += "".join(
        "".join(f"namespace {part} {{ " for part in ns.split("::"))
        + " ".join(f"long {n}(...);" for n in sorted(names))
        + " }" * (ns.count("::") + 1) + "\n"
        for ns, names in sorted(namespaces.items())
    )
    prelude += switch_table_definitions(text)
    if "cocos2d_Ref_Ref((Ref *)" in text:
        prelude += "void cocos2d_Ref_Ref(Ref *self);\n"
    for cls, ctor in ENGINE_BASE_CTORS.items():
        if f"{ctor}(({cls} *)" in text:
            prelude += f"void {ctor}({cls} *self);\n"
    if "zlib_filefunc64_def_s" in text:
        prelude += "using zlib_filefunc64_def_s = zlib_filefunc64_32_def_s;\n"
    if re.search(r"\bunz_file_pos_s\b", text):
        prelude += "struct unz_file_pos_s;\n"
    if re.search(r"\b_JavaVM\b", text):
        prelude += "struct _JavaVM;\n"
    ndk_include = '#include "native_port/lift/ndk_umap.h"\n' if "ndk_umap::" in text else ""
    label_refs.update(LABEL_REF.findall(text))
    dst.write_text(
        '#include "native_port/lift/ghidra_shim.h"\n'
        '#include "native_port/lift/engine_stubs.h"\n'
        '#include "native_port/lift/image_lib_stubs.h"\n'

        + prelude
        + label_c_symbols(label_fun_definitions(text, emitted_fun - C_LABEL_SYMBOLS))
        + function_registration(text)
    )
    return True


def main() -> int:
    rows: list = []
    for decomp_dir in DECOMP_DIRS:
        index = decomp_dir / "index.tsv"
        if not index.exists():
            print(f"missing {index}", file=sys.stderr)
            return 1
        rows.extend((decomp_dir, line) for line in index.read_text().splitlines()[1:])

    OUT_DIR.mkdir(parents=True, exist_ok=True)
    written = 0

    shim_text = (ROOT / "native_port" / "lift" / "ghidra_shim.h").read_text()
    # Address-named functions that a generated file defines. Hand-ported files keep their own C++ linkage.
    emitted_fun: set = set()
    for decomp_dir, line in rows:
        cols = line.split("\t")
        if len(cols) < 4 or cols[3] != "ok" or cols[2] in HAND_PORTED:
            continue
        emitted_fun.update(FUN_DEFINITION_NAME.findall((decomp_dir / cols[2]).read_text()))
    emitted_fun -= SHIM_FORWARDED_FUNCTIONS
    emitted_fun = frozenset(emitted_fun)
    ctx = LiftContext(shim_text, emitted_fun)
    seen: set = set()
    for decomp_dir, line in rows:
        cols = line.split("\t")
        if len(cols) < 4 or cols[3] != "ok" or cols[2] in seen:
            continue
        seen.add(cols[2])
        if cols[2] in HAND_PORTED:
            (OUT_DIR / cols[2]).unlink(missing_ok=True)
            continue
        if lift_row(decomp_dir, cols, ctx):
            written += 1

    engine_names, data_names, opaque_names, sized = ctx.engine_names, ctx.data_names, ctx.opaque_names, ctx.sized
    image_names, cocos_types, libcxx_skipped = ctx.image_names, ctx.cocos_types, ctx.libcxx_skipped
    host_bindings, label_refs = ctx.host_bindings, ctx.label_refs

    dedupe_thunk_names(OUT_DIR)
    dedupe_label_definitions(OUT_DIR)
    dedupe_definition_names(OUT_DIR, ROOT / "native_port" / "lift")
    write_host_symbols(host_bindings)
    write_host_c_bridge_header()
    typed_external_prototypes(OUT_DIR)
    image_arities = typed_image_calls(OUT_DIR, ROOT / "native_port" / "lift", image_names)

    excluded_addresses = cmake_excluded_addresses()
    alias_lines = [
        f'LIFT_ALIAS_LABEL("LAB_{addr}", "FUN_{addr}");'
        for addr in sorted(label_refs)
        if f"FUN_{addr}" in emitted_fun and int(addr, 16) not in excluded_addresses
    ]
    (OUT_DIR / "label_aliases.c").write_text(
        "// Generated by matching/lift_boot.py. Code-address labels that resolve to lifted FUN_ bodies.\n"
        '#include "native_port/lift/ghidra_shim.h"\n\n'
        + "\n".join(alias_lines)
        + "\n"
    )

    shim_text = (ROOT / "native_port" / "lift" / "ghidra_shim.h").read_text()
    header_types = (
        opaque_names | set(sized) | set(LIBRARY_BLOB_SIZES) | set(COCOS_BLOB_SIZES) | cocos_types
        | set(TYPEDEF_ELEMENT_TYPES) | set(re.findall(r"\b(?:struct|class) (\w+)", shim_text))
        | set(re.findall(r"typedef[^;]*?\b(\w+);", shim_text))
    )
    engine_wanted = {mangle_engine_name(n) for n in engine_names} - HAND_PORTED_ENGINE
    override_wanted = set(ENGINE_PROTOTYPE_OVERRIDES) & {mangle_engine_name(n) for n in engine_names}
    typed_engine = engine_typed_prototypes(OUT_DIR, engine_wanted | override_wanted, header_types)

    lines = [
        "#pragma once",
        "",
        "// Generated by matching/lift_boot.py. Declarations only; no definitions yet.",
        '#include "native_port/lift/ghidra_shim.h"',
        '#include "native_port/lift/data_image.h"',
        "",
        'extern "C" {',
    ]
    for name in sorted(engine_names):
        mangled = mangle_engine_name(name)
        if mangled in HAND_PORTED_ENGINE or mangled in typed_engine:
            continue
        lines.append(f"{ENGINE_STUB_RETURN_TYPES.get(mangled, 'void*')} {mangled}(...);")

    lines.append("void* lift_new(unsigned long);")
    lines.append("void lift_delete(void*);")
    lines.append("}")
    lines.extend(SIZE_OVERLOADS)
    lines.extend(DIRECTOR_PROTOTYPES)
    lines.append("")
    # Byte-array bodies: field layout is unknown, but the size is measured from allocations.
    # Member functions are declaration-only (variadic, no bodies) so call sites compile.
    members = load_member_stubs()
    for name, size in sorted(sized.items()):
        lines.append(struct_body(name, size, members))
    for name, size in sorted(LIBRARY_BLOB_SIZES.items()):
        lines.append(struct_body(name, size, members))
    for name, size in sorted(COCOS_BLOB_SIZES.items()):
        lines.append(struct_body(name, size, members))
    # FILE comes from <cstdio> via ghidra_shim.h, so it must not be forward-declared here.
    for name in sorted(opaque_names - set(sized) - set(LIBRARY_BLOB_SIZES) - set(TYPEDEF_ELEMENT_TYPES) - {"FILE"}):
        lines.append(f"struct {name};")
    for owner, nested in sorted(NESTED_ELEMENT_TYPES.items()):
        lines.append(nested_struct_body(owner, nested))
    lines.append("")
    for name, ctype in sorted(TYPEDEF_ELEMENT_TYPES.items()):
        lines.append(f"typedef {ctype} {name};")
    # Typed engine prototypes need the struct names above, so they follow those declarations.
    # Each prototype takes the linkage of its generated definition (C++ definitions are mangled).
    if typed_engine:
        lines.append('extern "C" {')
        for name in sorted(typed_engine):
            proto, c_linked = typed_engine[name]
            if c_linked:
                lines.append(f"{proto};")
        lines.append("}")
        for name in sorted(typed_engine):
            proto, c_linked = typed_engine[name]
            if not c_linked:
                lines.append(f"{proto};")
    # Sizes are unknown. A complete one-element type lets byte arithmetic on the address compile.
    # Each data symbol is a view of the data image at its original vaddr (Ghidra address minus 0x100000).
    # Labels (LAB_) share the name set but must stay plain names, so they keep the array declaration.
    # Names without an address (truncated template symbols) also keep it.
    for name in sorted(data_names - HAND_PORTED_DATA):
        if "@" in name:
            ident, vaddr_text = name.split("@", 1)
            lines.append(f"#define {ident} LIFT_DATA_AT({vaddr_text})")
            continue
        if not re.match(r"_*(PTR|DAT|UNK|QWORD|s)_", name) or not re.search(r"_[0-9a-f]{8}$", name):
            lines.append(f"extern unsigned char {name}[1];")
            continue
        vaddr = int(name.rsplit("_", 1)[1], 16) - GHIDRA_TO_VADDR
        lines.append(f"#define {name} LIFT_DATA_AT({vaddr:#x})")
    # Ghidra's *PTR_x reads the byte at the address stored in the pointer slot x.
    lines.append("#define LIFT_DATA_PTR_BYTE(vaddr) (*(unsigned char *)(*(std::uint64_t *)(lift_data_base + ((std::size_t)(vaddr) - LIFT_DATA_IMAGE_LO))))")
    lines.append("")
    lines.append("inline void lift_value_set_scalar(void *slot, long v) { *(long *)slot = v; }")
    lines.append("inline bool lift_value_is_zero(void *slot) { return *(long *)slot == 0; }")
    # EventDispatcher::DirtyFlag is used as a plain integer flag; the engine enum width is assumed to be int.
    lines.append("typedef int DirtyFlag;")
    lines.append("namespace cocos2d {")
    # Measured global types alias the namespace name; otherwise cocos2d::X is a separate incomplete type.
    aliased = set(COCOS_BLOB_SIZES) | (cocos_types & set(sized))
    for name in sorted(aliased):
        lines.append(f"using {name} = ::{name};")
    for name in sorted(cocos_types - aliased):
        lines.append(f"struct {name};")
    lines.append("}")
    STUB_HEADER.write_text("\n".join(lines) + "\n")

    image_lines = [
        "#pragma once",
        "",
        "// Generated by matching/lift_boot.py. libpng/libjpeg declarations; no definitions yet.",
        'extern "C" {',
    ]
    for name in sorted(image_names):
        if name in IMAGE_PROTOTYPES:
            image_lines.append(f"{IMAGE_PROTOTYPES[name]};")
        elif name in image_arities:
            params = ", ".join(["long"] * image_arities[name]) or "void"
            image_lines.append(f"long {name}({params});")
        else:
            image_lines.append(f"long {name}(...);")
    image_lines.append("}")
    IMAGE_STUB_HEADER.write_text("\n".join(image_lines) + "\n")

    LIBCXX_SKIPPED.write_text("file\tsignature\n" + "\n".join(libcxx_skipped) + "\n")
    (ROOT / "native_port" / "lift" / "zlib_tables.cpp").write_text(zlib_table_definitions())

    print(
        f"wrote {written} files, skipped {len(libcxx_skipped)} libc++ template members, "
        f"{len(engine_names)} engine stubs, {len(image_names)} image-library stubs, "
        f"{len(data_names)} data symbols"
    )
    return 0


def hand_registered_vaddrs() -> set:
    """Raw vaddrs that hand ports in native_port/lift register, so an incremental lift does not duplicate them."""
    found: set = set()
    for path in (ROOT / "native_port" / "lift").glob("*.cpp"):
        for m in re.finditer(r"lift_fn_register\s+\w+\s*\(\s*(?:0x([0-9a-fA-F]+))UL", path.read_text()):
            found.add(int(m.group(1), 16))
    return found


def insert_forward_declarations(path, lines: list) -> int:
    """Inserts missing `struct X;` lines after the header's #include block. Returns the count."""
    text = path.read_text()
    missing, seen = [], set()
    for key, line in lines:
        if key in seen or re.search(key, text):
            continue
        seen.add(key)
        missing.append(line)
    if not missing:
        return 0
    includes = list(re.finditer(r"^#include [^\n]*\n", text, re.M))
    at = includes[-1].end() if includes else 0
    path.write_text(text[:at] + "\n".join(missing) + "\n" + text[at:])
    return len(missing)


def append_missing_lines(path, lines: list, present) -> int:
    """Appends the lines whose key is not already present in the file (nor earlier in this batch). Returns the count."""
    text = path.read_text()
    missing, seen = [], set()
    for key, line in lines:
        if key in seen or present(text, key):
            continue
        seen.add(key)
        missing.append(line)
    if missing:
        path.write_text(text.rstrip("\n") + "\n" + "\n".join(missing) + "\n")
    return len(missing)


CXXFILT = "/opt/homebrew/opt/llvm/bin/llvm-cxxfilt"
ELF_SYMBOLS = ROOT / "analysis" / "elf_symbols.txt"


_NAMED_OBJECTS: dict = {}


def named_object_symbols() -> dict:
    """Plain-identifier (unmangled) OBJECT symbols -> raw vaddr. Ghidra prints these globals by name (cornerNameTable)."""
    if not _NAMED_OBJECTS:
        for line in ELF_SYMBOLS.read_text().splitlines():
            m = re.match(r"\s*\d+:\s+([0-9a-f]{16})\s+(\d+)\s+OBJECT\s+\S+\s+\S+\s+\S+\s+([A-Za-z_]\w*)$", line)
            if m and int(m.group(1), 16) and not m.group(3).startswith("_Z"):
                _NAMED_OBJECTS.setdefault(m.group(3), int(m.group(1), 16))
    return _NAMED_OBJECTS


_FLATTENED_SYMBOLS: dict = {}


def load_flattened_symbols() -> dict:
    """Flattened lift name (Class_method, ns_Class_method, Class_dtor) -> set of raw vaddrs, from the ELF symbols."""
    if _FLATTENED_SYMBOLS:
        return _FLATTENED_SYMBOLS
    rows = []
    for line in ELF_SYMBOLS.read_text().splitlines():
        m = re.match(r"\s*\d+:\s+([0-9a-f]{16})\s+(\d+)\s+FUNC\s+\S+\s+\S+\s+\S+\s+(\S+)", line)
        if m and int(m.group(1), 16):
            rows.append((int(m.group(1), 16), m.group(3)))
    demangled = subprocess.run([CXXFILT] + [r[1] for r in rows], capture_output=True, text=True).stdout.splitlines()
    table: dict = {}
    for (vaddr, mangled), dem in zip(rows, demangled):
        parts = dem.split("(", 1)[0].strip().split("::")
        if parts[-1].startswith("~"):
            parts[-1] = "dtor"
            # D1/D2 is the complete-object destructor a derived destructor or a member's owner calls; D0 deletes.
            if re.search(r"D[12]Ev$", mangled):
                _COMPLETE_DTORS.setdefault("_".join(parts), vaddr)
        table.setdefault("_".join(parts), set()).add(vaddr)
    _FLATTENED_SYMBOLS.update(table)
    return table


_COMPLETE_DTORS: dict = {}


def name_bridge_lines(names: set, defined: set) -> tuple:
    """Template bridges for lift names that no body or hand port defines under that name.

    Each bridge forwards its arguments through lift_fcall to the symbol's vaddr, so the call uses the real ABI
    and a body that is hand-registered under another name, lifted later, or still missing all resolve the same
    way (a missing one aborts with its vaddr when reached). Names with no symbol or several candidate symbols
    are returned separately for hand attention.
    """
    symbols = load_flattened_symbols()
    lines, unresolved = [], []
    for name in sorted(names - defined):
        vaddrs = symbols.get(name)
        if vaddrs is None:
            # Ghidra prints some names without their namespace (GooglePlayGamesManager::X inside fine_lib).
            suffix = [v for k, v in symbols.items() if k.endswith("_" + name)]
            vaddrs = suffix[0] if len(suffix) == 1 else None
        if vaddrs is not None and len(vaddrs) > 1 and name in BRIDGE_OVERLOADS:
            chosen = BRIDGE_OVERLOADS[name]
            if isinstance(chosen, dict):
                # Overloads of different arity: the bridge picks the vaddr by its argument count (self included).
                arms = " : ".join(f"sizeof...(A) == {n} ? {v:#x}UL" for n, v in sorted(chosen.items()))
                lines.append((name, f"template <class... A> inline long {name}(A... a) {{ return lift_fcall({arms} : 0UL, a...); }}"))
                continue
            vaddrs = {chosen}
        if vaddrs is not None and len(vaddrs) > 1 and name.endswith("_dtor"):
            complete = _COMPLETE_DTORS.get(name) or next(
                (v for k, v in _COMPLETE_DTORS.items() if k.endswith("_" + name)), None)
            if complete is not None:
                vaddrs = {complete}
        if vaddrs is None or len(vaddrs) != 1:
            unresolved.append(f"{name} ({'no symbol' if not vaddrs else 'ambiguous: ' + ', '.join(f'{v:#x}' for v in sorted(vaddrs))})")
            continue
        vaddr = next(iter(vaddrs))
        lines.append((name, f"template <class... A> inline long {name}(A... a) {{ return lift_fcall({vaddr:#x}UL, a...); }}"))
    return lines, unresolved


def defined_lift_names() -> set:
    """Function names defined by compiled generated bodies or hand ports (any linkage).

    Generated bodies excluded in CMakeLists.txt do not count, so their names get vaddr bridges.
    """
    excluded = cmake_excluded_addresses()
    generated = [p for p in OUT_DIR.glob("*.c")
                 if not re.fullmatch(r"0x[0-9a-f]+", p.stem) or int(p.stem, 16) not in excluded]
    found: set = set()
    for path in generated + list((ROOT / "native_port" / "lift").glob("*.cpp")):
        for m in C_FUNCTION_DEF.finditer(path.read_text()):
            found.add(m.group(2))
    return found


def replace_stale_variadic_decls(path, replacements: dict) -> tuple:
    """Swaps generator-appended `extern "C" T NAME(...);` lines for a better declaration.

    Returns (count, displaced): displaced maps names whose stale line sat inside the header's extern "C" block to
    the replacement, which the caller appends after the block (templates and C++-linkage prototypes cannot live
    inside it).
    """
    text = path.read_text()
    count = 0
    displaced: dict = {}

    def c_block_spans(t: str) -> list:
        spans = []
        for m in re.finditer(r'^extern "C" \{$', t, re.M):
            close = re.compile(r"^\}$", re.M).search(t, m.end())
            if close:
                spans.append((m.start(), close.end()))
        return spans

    for name, line in replacements.items():
        pattern = (rf'^(?:(?:extern "C" )?(?:long|void\*|void \*) {re.escape(name)}\(\.\.\.\);'
                   rf'|template <class\.\.\. A> inline long {re.escape(name)}\(A\.\.\. a\) \{{[^\n]*\}}'
                   rf'|(?:(?:extern "C" )?\w[\w \*]*?\b{re.escape(name)}\([^;]*?\); ?)+)$')
        spans = c_block_spans(text)

        def sub(m):
            # A typed prototype of a different arity is another overload (a hand 2-argument Node::addChild beside the
            # generated 4-argument one), not a stale line.
            existing = re.search(r"\(([^;]*?)\)\s*;", m.group(0))
            wanted_arity = re.search(r"\(([^;]*?)\)\s*;", line)
            if existing and wanted_arity and "..." not in existing.group(1) and "..." not in wanted_arity.group(1) \
                    and not line.startswith("template") \
                    and _param_arity(existing.group(1)) != _param_arity(wanted_arity.group(1)):
                return m.group(0)
            # A template (or C++-linkage prototype) cannot sit inside the extern "C" block; drop the stale line there
            # and let the appended declarations provide it after the block.
            inside = any(a <= m.start() < b for a, b in spans)
            if inside and (line.startswith("template") or not line.startswith('extern "C"')):
                displaced[name] = line
                return f"// {name}: declared after this block"
            return line

        new_text, n = re.subn(pattern, sub, text, flags=re.M)
        if n and new_text != text:
            text, count = new_text, count + n
    if count:
        path.write_text(text)
    return count, displaced


def incremental(decomp_dir) -> int:
    """Lifts the functions listed in decomp_dir/index.tsv that have no generated body yet.

    Unlike main(), nothing existing is rewritten: only new 0x<addr>.c files are written, and the
    declaration headers, label aliases, and host bindings receive only the entries they lack. Rows whose
    vaddr a hand port already registers are skipped. Hand edits in engine_stubs.h and generated/ survive.
    """
    # Accepts the decompile directory or a specific index file inside it (to lift a subset of a batch).
    index = decomp_dir if decomp_dir.is_file() else decomp_dir / "index.tsv"
    decomp_dir = index.parent
    if not index.exists():
        print(f"missing {index}", file=sys.stderr)
        return 1
    rows = [line.split("\t") for line in index.read_text().splitlines()[1:]]
    registered = hand_registered_vaddrs()
    before = {p: p.read_bytes() for p in OUT_DIR.glob("*.c")}

    shim_text = (ROOT / "native_port" / "lift" / "ghidra_shim.h").read_text()
    emitted_fun: set = set()
    for path in OUT_DIR.glob("0x*.c"):
        emitted_fun.update(FUN_DEFINITION_NAME.findall(path.read_text()))
    for cols in rows:
        if len(cols) >= 4 and cols[3] == "ok" and cols[2] not in HAND_PORTED:
            emitted_fun.update(FUN_DEFINITION_NAME.findall((decomp_dir / cols[2]).read_text()))
    emitted_fun -= SHIM_FORWARDED_FUNCTIONS
    ctx = LiftContext(shim_text, frozenset(emitted_fun))

    written, skipped = 0, []
    for cols in rows:
        if len(cols) < 4 or cols[3] != "ok":
            continue
        if cols[2] in HAND_PORTED or (OUT_DIR / cols[2]).exists():
            skipped.append(f"{cols[0]} (exists)")
            continue
        if int(cols[1], 16) - GHIDRA_TO_VADDR in registered:
            skipped.append(f"{cols[0]} (hand-registered)")
            continue
        if lift_row(decomp_dir, cols, ctx):
            written += 1

    dedupe_thunk_names(OUT_DIR)
    dedupe_label_definitions(OUT_DIR)
    dedupe_definition_names(OUT_DIR, ROOT / "native_port" / "lift")
    write_host_c_bridge_header()
    typed_external_prototypes(OUT_DIR)
    typed_image_calls(OUT_DIR, ROOT / "native_port" / "lift", ctx.image_names)
    changed = [p.name for p, data in before.items() if p.exists() and p.read_bytes() != data]

    # engine_stubs.h: structs and forward declarations first, then prototypes and data symbols.
    header_lines: list = []
    members = load_member_stubs()
    for name, size in sorted(ctx.sized.items()):
        header_lines.append((rf"\bstruct {re.escape(name)} \{{", struct_body(name, size, members)))
    for name in sorted(ctx.opaque_names - set(ctx.sized) - set(LIBRARY_BLOB_SIZES) - set(TYPEDEF_ELEMENT_TYPES)
                       - {"FILE"} - LIBCXX_TAG_TYPES):
        header_lines.append((rf"\bstruct {re.escape(name)}\b", f"struct {name};"))
    for owner, nested in sorted(NESTED_ELEMENT_TYPES.items()):
        header_lines.append((rf"\bstruct {re.escape(owner)} \{{", nested_struct_body(owner, nested)))
    for name in sorted(ctx.cocos_types):
        header_lines.append((rf"(?:using|struct) {re.escape(name)}\b", f"namespace cocos2d {{ struct {name}; }}"))
    header_text = STUB_HEADER.read_text()
    shim_types = set(re.findall(r"\b(?:struct|class) (\w+)", shim_text)) | set(re.findall(r"typedef[^;]*?\b(\w+);", shim_text))
    header_types = (ctx.opaque_names | set(ctx.sized) | set(LIBRARY_BLOB_SIZES) | set(COCOS_BLOB_SIZES) | ctx.cocos_types
                    | set(TYPEDEF_ELEMENT_TYPES) | shim_types | set(re.findall(r"\bstruct (\w+)", header_text)))
    wanted = {mangle_engine_name(n) for n in ctx.engine_names} - HAND_PORTED_ENGINE
    # Variadic declarations appended by earlier incremental runs are reconciled too, so a body lifted in a later
    # batch (or a vaddr bridge) replaces them.
    wanted |= set(re.findall(r'^(?:extern "C" )?(?:long|void\*|void \*) (\w+)\(\.\.\.\);$', header_text, re.M)) - HAND_PORTED_ENGINE
    bridged_before = set(re.findall(r"^template <class\.\.\. A> inline long (\w+)\(A\.\.\. a\)", header_text, re.M))
    wanted |= bridged_before - HAND_PORTED_ENGINE
    # A typed prototype taken from a body that CMake has since excluded is stale too: it gets a bridge.
    excluded = cmake_excluded_addresses()
    excluded_defs: set = set()
    for path in OUT_DIR.glob("*.c"):
        if re.fullmatch(r"0x[0-9a-f]+", path.stem) and int(path.stem, 16) in excluded:
            excluded_defs.update(m.group(2) for m in C_FUNCTION_DEF.finditer(path.read_text()))
    wanted |= excluded_defs - HAND_PORTED_ENGINE
    # Typed prototypes whose body has since been deleted or excluded (and is not hand-ported) get a bridge too.
    declared = set(re.findall(r'^(?:extern "C" )?[\w \*]+?\b(\w+)\([^;]*?\);$', header_text, re.M))
    wanted |= (declared - defined_lift_names()) - HAND_PORTED_ENGINE
    typed_engine = engine_typed_prototypes(OUT_DIR, wanted | (set(ENGINE_PROTOTYPE_OVERRIDES) & wanted), header_types)
    # A name a hand port defines takes the hand port's exact prototype: a variadic declaration would be a second
    # overload and break &name in that port.
    hand_protos: dict = {}
    # A header prototype with C++ linkage for a name whose hand port carries LIFT_C_LABEL (a C symbol) is stale.
    for path in (ROOT / "native_port" / "lift").glob("*.cpp"):
        for name in re.findall(r'LIFT_C_LABEL\("(\w+)"\)', path.read_text()):
            if re.search(rf'^(?!extern "C")[\w \*]+?\b{re.escape(name)}\([^;]*?\);$', header_text, re.M):
                wanted.add(name)
    for path in (ROOT / "native_port" / "lift").glob("*.cpp"):
        hand_text = path.read_text()
        for m in C_FUNCTION_DEF.finditer(hand_text):
            if m.group(2) in wanted and m.group(2) not in hand_protos:
                ret = " ".join(t for t in m.group(1).split() if t not in CALL_QUALIFIERS)
                # A LIFT_C_LABEL("name") declaration in the port gives the definition the C symbol.
                c_symbol = m.group(0).startswith('extern "C"') or f'LIFT_C_LABEL("{m.group(2)}")' in hand_text
                linkage = 'extern "C" ' if c_symbol else ""
                hand_protos[m.group(2)] = f"{linkage}{ret} {m.group(2)}({' '.join(m.group(3).split())});"
    # Names with no definition anywhere get a vaddr bridge; names that now have a typed prototype or a hand-port
    # prototype replace the variadic declaration an earlier batch may have appended.
    defined = defined_lift_names()
    bridge_lines, unresolved = name_bridge_lines(wanted, defined)
    bridged = {name for name, _ in bridge_lines}
    engine_decls = []
    for name in sorted(ctx.engine_names):
        mangled = mangle_engine_name(name)
        if mangled in HAND_PORTED_ENGINE or mangled in bridged:
            continue
        if mangled in hand_protos:
            line = hand_protos[mangled]
        elif mangled in typed_engine:
            proto, c_linked = typed_engine[mangled]
            line = f'extern "C" {proto};' if c_linked else f"{proto};"
        else:
            # Untyped game calls mostly feed integer temporaries, and a long converts to them without a cast.
            line = f'extern "C" {ENGINE_STUB_RETURN_TYPES.get(mangled, "long")} {mangled}(...);'
        engine_decls.append((rf"\b{re.escape(mangled)}\s*\(", line))
    header_lines.extend(engine_decls)
    better = {name: line for name, line in bridge_lines}
    better.update({name: hand_protos[name] for name in hand_protos})
    for name, (proto, c_linked) in typed_engine.items():
        if name not in hand_protos:
            better[name] = f'extern "C" {proto};' if c_linked else f"{proto};"
    # A bridge whose name now has a body (or hand port) is retired in favour of that definition's prototype; when
    # the body is an untypable zero-argument void function it falls back to the variadic default.
    for name in sorted((bridged_before & defined) - set(better)):
        better[name] = f'extern "C" {ENGINE_STUB_RETURN_TYPES.get(name, "long")} {name}(...);'
    replaced, displaced = replace_stale_variadic_decls(STUB_HEADER, better)
    header_text = STUB_HEADER.read_text()
    engine_bridges = [(rf"\b{re.escape(name)}\s*\(", line) for name, line in bridge_lines]
    header_lines.extend(engine_bridges)
    header_lines.extend((rf"\b{re.escape(name)}\s*\(", line) for name, line in sorted(displaced.items()))
    for name in sorted(ctx.data_names - HAND_PORTED_DATA):
        if "@" in name:
            ident, vaddr_text = name.split("@", 1)
            header_lines.append((rf"\b{re.escape(ident)}\b", f"#define {ident} LIFT_DATA_AT({vaddr_text})"))
            continue
        if not re.match(r"_*(PTR|DAT|UNK|QWORD|s)_", name) or not re.search(r"_[0-9a-f]{8}$", name):
            header_lines.append((rf"\b{re.escape(name)}\b", f"extern unsigned char {name}[1];"))
            continue
        vaddr = int(name.rsplit("_", 1)[1], 16) - GHIDRA_TO_VADDR
        header_lines.append((rf"\b{re.escape(name)}\b", f"#define {name} LIFT_DATA_AT({vaddr:#x})"))
    # Forward declarations go right after the includes so every appended prototype can use them.
    forward = [(k, l) for k, l in header_lines if re.fullmatch(r"struct \w+;|namespace cocos2d \{ struct \w+; \}", l)]
    header_lines = [(k, l) for k, l in header_lines if (k, l) not in forward]
    header_added = insert_forward_declarations(STUB_HEADER, forward)
    header_added += append_missing_lines(STUB_HEADER, header_lines, lambda text, key: re.search(key, text) is not None)

    image_lines = []
    for name in sorted(ctx.image_names):
        proto = IMAGE_PROTOTYPES.get(name, f"long {name}(...)")
        image_lines.append((rf"\b{re.escape(name)}\s*\(", f'extern "C" {proto};'))
    image_added = append_missing_lines(IMAGE_STUB_HEADER, image_lines, lambda text, key: re.search(key, text) is not None)

    excluded = cmake_excluded_addresses()
    alias_lines = [
        (f'"LAB_{addr}"', f'LIFT_ALIAS_LABEL("LAB_{addr}", "FUN_{addr}");')
        for addr in sorted(ctx.label_refs)
        if f"FUN_{addr}" in emitted_fun and int(addr, 16) not in excluded
    ]
    alias_added = append_missing_lines(OUT_DIR / "label_aliases.c", alias_lines, lambda text, key: key in text)

    host_lines = []
    for name, vaddr in sorted(set(ctx.host_bindings), key=lambda b: b[1]):
        fallback = HOST_SYMBOL_ALIASES.get(name)
        fallback_arg = f'"{fallback}"' if fallback else "nullptr"
        host_lines.append((f"lift_host_{vaddr:x}(",
                           f'static const lift_host_binding lift_host_{vaddr:x}({vaddr:#x}UL, "{name}", {fallback_arg});'))
    host_added = append_missing_lines(ROOT / "native_port" / "lift" / "host_symbols.cpp", host_lines,
                                      lambda text, key: key in text)

    print(f"incremental: wrote {written} bodies, skipped {len(skipped)}, "
          f"appended {header_added} engine_stubs.h lines ({len(bridge_lines)} vaddr bridges, {replaced} stale variadic "
          f"declarations replaced), {image_added} image stubs, {alias_added} label aliases, "
          f"{host_added} host bindings; {len(ctx.libcxx_skipped)} libc++ members skipped")
    for item in unresolved:
        print(f"  unresolved name: {item}")
    for item in skipped:
        print(f"  skipped: {item}")
    for item in ctx.libcxx_skipped:
        print(f"  libc++ skipped: {item}")
    if changed:
        print(f"  NOTE: dedupe passes changed {len(changed)} pre-existing generated files: {' '.join(sorted(changed))}")
    return 0


def retype_externs() -> int:
    """Applies only the host-bridge/typed-prototype pass to the existing generated tree.

    A full regeneration overwrites hand-maintained files, so this entry point rewrites the variadic
    prelude declarations in place and refreshes host_c_bridge.h without touching anything else.
    """
    write_host_c_bridge_header()
    changed = typed_external_prototypes(OUT_DIR)
    print(f"wrote {HOST_C_BRIDGE_PATH.relative_to(ROOT)} ({len(HOST_C_PROTOTYPES)} host prototypes); "
          f"retyped prelude declarations in {changed} generated files")
    return 0


if __name__ == "__main__":
    if "--retype-externs" in sys.argv[1:]:
        sys.exit(retype_externs())
    if "--incremental" in sys.argv[1:]:
        sys.exit(incremental(pathlib.Path(sys.argv[sys.argv.index("--incremental") + 1]).resolve()))
    sys.exit(main())
