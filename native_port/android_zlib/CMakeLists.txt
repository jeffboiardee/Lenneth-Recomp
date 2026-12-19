cmake_minimum_required(VERSION 3.21)
project(ValkyrieZlibAndroid LANGUAGES CXX)

# Builds the lifted zlib 1.2.8 set for Android as libvalkyrie_zlib.so. Configure with the NDK toolchain:
#   cmake -S native_port/android_zlib -B build/android_zlib -G Ninja \
#     -DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake \
#     -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-24
# The generated sources are C with Ghidra output, so they are compiled as C++ (see set_source_files_properties).
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(REPO_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../..)
set(LIFT_DIR ${REPO_ROOT}/native_port/lift)
set(GEN_DIR ${LIFT_DIR}/generated)

set(ZLIB_LIFTED_SOURCES
    ${GEN_DIR}/0x9b9f24.c
    ${GEN_DIR}/0x9b9cd0.c
    ${GEN_DIR}/0x9b9cf4.c
    ${GEN_DIR}/0x9b9c54.c
    ${GEN_DIR}/0x9b50f0.c
    ${GEN_DIR}/0x9b597c.c
    ${GEN_DIR}/0x9bc9b0.c
    ${GEN_DIR}/0x9bf6e4.c
    ${GEN_DIR}/0x9bf6f4.c
    ${GEN_DIR}/0x9c2608.c
)
set_source_files_properties(${ZLIB_LIFTED_SOURCES} PROPERTIES LANGUAGE CXX)

add_library(valkyrie_zlib SHARED
    ${ZLIB_LIFTED_SOURCES}
    ${LIFT_DIR}/zlib_inflate.cpp
    ${LIFT_DIR}/zlib_tables.cpp
)
target_include_directories(valkyrie_zlib PRIVATE ${REPO_ROOT} ${LIFT_DIR})
