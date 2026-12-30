cmake_minimum_required(VERSION 3.21)
project(ValkyrieProfileNativePort LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Sources: the tree itself on AArch64 hosts (macOS, Linux ARM64), or a translated copy in the build folder where the
# C calling convention is not AAPCS64: Windows (x64 and ARM64; long is also 32 bits there) and Linux x86-64. See
# win/translate_sources.py and win/lift_abi.h. play.ps1 refreshes the copy before each build.
set(PORT_SRC ${CMAKE_SOURCE_DIR})
set(LIFT_TRANSLATE OFF)
if(WIN32 OR (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$"))
    set(LIFT_TRANSLATE ON)
endif()
if(LIFT_TRANSLATE)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(PORT_SRC ${CMAKE_BINARY_DIR}/translated/native_port)
    execute_process(COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/win/translate_sources.py ${CMAKE_SOURCE_DIR}
        ${PORT_SRC} COMMAND_ERROR_IS_FATAL ANY)
    add_compile_definitions(_FILE_OFFSET_BITS=64)
    if(WIN32)
        add_compile_definitions(_USE_MATH_DEFINES)
    endif()
    set(LIFT_WIN_FLAGS -w -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks)
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # The hand ports lay out std::string and the containers as the game's own libc++ does (static_asserts check it).
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-stdlib=libc++>)
    add_link_options(-stdlib=libc++)
endif()

# SDL2 comes through pkg-config on macOS (Homebrew) and Linux (the distribution's libsdl2-dev), and from its CMake
# config elsewhere (MSYS2 on Windows).
if(APPLE OR CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # pkg-config avoids the SDL2 CMake config, whose @rpath imported targets fail on this toolchain.
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
    set(SDL2_TARGET PkgConfig::SDL2)
else()
    find_package(SDL2 CONFIG REQUIRED)
    set(SDL2_TARGET SDL2::SDL2)
endif()
# Host builds use the system zlib in place of the lifted zlib 1.2.8 set (native_port/lift/generated/0x9b*.c).
find_package(ZLIB REQUIRED)
# valkyrie_game uses the system libpng in place of the lifted libpng bodies (see the libpng filter below).
find_package(PNG REQUIRED)

# Prebuilt ANGLE libEGL/libGLESv2 directory. Electron's ANGLE builds are one per platform.
set(ANGLE_LIB_DIR "" CACHE PATH "Directory holding ANGLE libEGL and libGLESv2 for the gles_probe test")

# ANGLE provides OpenGL ES 2.0 + EGL across Metal (macOS), D3D11 (Windows), and Vulkan/GL (Linux)
find_path(ANGLE_INCLUDE_DIR EGL/egl.h)
find_library(EGL_LIBRARY NAMES EGL libEGL HINTS ${ANGLE_LIB_DIR})
find_library(GLESV2_LIBRARY NAMES GLESv2 libGLESv2 HINTS ${ANGLE_LIB_DIR})

add_executable(valkyrie_recomp
    ${PORT_SRC}/src/main.cpp
)

if(APPLE)
    # PkgConfig::SDL2 would add its include dirs as -isystem, and a stale x86 /usr/local SDL2 then shadows
    # the arm64 headers. Link the libraries directly and pass the SDL2 headers as plain -I instead.
    foreach(_sdl2_inc IN LISTS SDL2_INCLUDE_DIRS)
        target_compile_options(valkyrie_recomp BEFORE PRIVATE "-I${_sdl2_inc}")
    endforeach()
    target_link_libraries(valkyrie_recomp PRIVATE
        ${SDL2_LDFLAGS}
        ZLIB::ZLIB
    )
    set_target_properties(valkyrie_recomp PROPERTIES BUILD_RPATH "${SDL2_LIBRARY_DIRS}")
else()
    target_link_libraries(valkyrie_recomp PRIVATE ${SDL2_TARGET} ZLIB::ZLIB)
    # SDL2main supplies the platform entry point (WinMain) that forwards to main().
    if(WIN32)
        target_link_libraries(valkyrie_recomp PRIVATE SDL2::SDL2main)
    endif()
endif()

if(ANGLE_INCLUDE_DIR)
    target_include_directories(valkyrie_recomp PRIVATE ${ANGLE_INCLUDE_DIR})
endif()

if(EGL_LIBRARY)
    target_link_libraries(valkyrie_recomp PRIVATE ${EGL_LIBRARY})
endif()

if(GLESV2_LIBRARY)
    target_link_libraries(valkyrie_recomp PRIVATE ${GLESV2_LIBRARY})
endif()

if(APPLE)
    find_library(COCOA_LIBRARY Cocoa)
    if(COCOA_LIBRARY)
        target_link_libraries(valkyrie_recomp PRIVATE ${COCOA_LIBRARY})
    endif()
endif()

# Boot executable for the lifted libMyGame code. It links every generated body except the ones that fail to
# compile on the host. Their callers resolve to the traps in lift/trap_stubs.cpp.
# The first group failed in the boot-set regen (fail_scan: ok=1076 failed=14). The second group failed after the
# DisplayLinkDirector::mainLoop reachable set was added (mainloop regen: 79 failed; mainLoop itself is hand-ported).
set(LIFT_GAME_EXCLUDED
    # Lib_CRIMovieManager_* C API (init x2, release, prepareMovie, playMovie, isplayMovie, isPreparingMovie): replaced
    # by the host movie backend in lift/xp_movie_port.cpp (movie step 12; the wrapped CRI player is not lifted)
    0x3f7a9c 0x3f7b54 0x3f7c2c 0x3f7c98 0x3f7d04 0x3f7e48 0x3f7eb4
    # ... and the fine_lib::Lib_CRIMovieManager members behind them (init x2, release, prepareMovie, playMovie,
    # isplayMovie, isPreparingMovie), also ported there
    0x3f7338 0x3f734c 0x3f7538 0x3f75bc 0x3f75c4 0x3f760c 0x3f7654
    # EventListenerKeyboard/TouchOneByOne/TouchAllAtOnce::init and Keyboard/TouchOneByOne::create: hand-ported in
    # lift/event_listener_lambda_port.cpp (the lifted bodies build their stack std::function as scattered locals)
    0x84bac4 0x84cbfc 0x84d310 0x84b970 0x84ccdc
    # EventDispatcher::resumeEventListenersForTarget: hand-ported in lift/event_dispatcher_core_port.cpp
    0x8415c0
    # CMenuManager::Update: hand-ported in lift/cmenu_manager_port.cpp (generated body does not compile)
    0x427354
    # Node::getGlobalZOrder: float result, hand-ported in lift/node_resume_port.cpp
    0x3e12a8
    # Lib_CRISoundManager::set_reservation_sound_data overloads: hand-ported in lift/lib_cri_sound_manager_port.cpp
    0x400cdc 0x400d40 0x400dc0
    # GLProgramState destructors: hand-ported in lift/gl_program_state_dtor_port.cpp (tables hold host std::string keys)
    0x8735a8 0x87380c
    # Lib_GameCenterManager::SetAchievementID / ShowAchievementList: local achievements in lift/lib_game_center_port.cpp
    0x40152c 0x401bc4
    # Float field getters typed undefined4 by Ghidra: hand-ported in lift/float_getters_port.cpp
    0x4140fc 0x4b61cc 0x4b4c18 0x405d2c 0x7fe808 0x7fe838 0x7fe934 0x7feb60 0x7feff8 0x7ff124 0x7ff170 0x7ff1d4
    0x7ff204 0x7ff324
    # BackKeyAnimManager ctor: hand-ported in lift/back_key_anim_manager_port.cpp (lost sret Size::operator-)
    0x3e1128
    0x83c354 0x82d708 0x840338 0x843310 0x8439e4 0x843e00 0x844048 0x847858
    0x8488f0 0x86a208 0x871130 0x871408 0x871560 0x88d838 0x99e480
    0x3b8e10 0x3c9790 0x3cafc0 0x3cfac0 0x3decd0 0x7fe070 0x833798 0x834764 0x83ca04 0x83cd6c
    0x83cff8 0x83e120 0x83e294 0x83e468 0x83ebe0 0x840c00 0x843d1c 0x844400 0x84f540 0x8502d0 0x85206c
    0x852148 0x852f40 0x85fddc 0x869fe4 0x86b7a4 0x86b7c8 0x872168 0x873adc 0x87261c 0x873bbc 0x873bf4
    0x879014 0x8791b8 0x87b4f8 0x87ba18 0x87cdd8 0x87de00 0x87e614 0x87f2ec 0x8877a0 0x8877ac
    0x8897a4 0x889a50 0x88be10 0x88c184 0x88d428 0x88d534 0x8bc2c0 0x8bc884 0x8bcb54 0x8c1264 0x8c2d8c
    0x8c7860 0x8c8ed0 0x8d4a88 0x8d64fc 0x8d65a0 0x8d66c0 0x8d680c 0x8d6e90 0x8d7144 0x8d8590 0x8ee410
    0x8ee9fc 0x8eee78 0x8f4168 0x8f41ec 0x8f432c 0x8f445c 0x8f4728 0x8f6298 0x8f745c 0x8f750c 0x8f7648
    0x8f8964 0x8f8e70
    # png_error and png_longjmp are hand-ported in lift/png_error_port.cpp (generated bodies lose the libpng message or abort silently).
    0x958798 0x958774
    # EventListenerCustom::init is hand-ported in lift/event_listener_custom_port.cpp (its PLT thunk 0x3cd2e0 is superseded).
    0x84ac9c 0x3cd2e0
    # Renderer::processRenderCommand, visitRenderQueue, and fillVerticesAndIndices PLT thunks are superseded by lift/renderer_visit_queue_port.cpp (same C++ names).
    0x3b69f0 0x3cd480 0x3cf700
    # Configuration::supports* flag getters are hand-ported in lift/configuration_supports_port.cpp (generated bodies return a struct).
    0x839000 0x839008 0x839010 0x839018 0x839020 0x839028
    # CustomCommand::execute is hand-ported in lift/custom_command_execute_port.cpp (generated body drops the functor this argument).
    0x86a130
    # GL state cache (bindTexture*, useProgram, deleteProgram/Texture, blendFunc, enableVertexAttribs) is hand-ported in
    # lift/gl_state_cache_port.cpp (generated bodies call GL through variadic prototypes and drop arguments).
    0x88c348 0x88c3ac 0x88c4f8 0x88c568 0x88c23c 0x88c220 0x88c258 0x88c288 0x88c798
    # Renderer::initGLView is hand-ported in lift/renderer_init_glview_port.cpp (variadic glGenBuffers left the VBO/IBO names at 0).
    0x87d594
    # GLProgram::bindPredefinedVertexAttribs is hand-ported in lift/gl_program_bind_attribs_port.cpp (variadic glBindAttribLocation never bound a_color/a_texCoord).
    0x86b18c
    # Renderer::clear is hand-ported in lift/renderer_clear_port.cpp (variadic glClear/glClearColor raised GL_INVALID_VALUE every frame).
    0x87e7e8
    # CVPDataBase::setStringLoadLogo and (TEMP, until the SpriteStudio runtime exists) createLoadLogo are hand-ported in
    # lift/load_logo_text_port.cpp (the decompiler dropped the tail call's this; the SSAE text parts 3/4 are missing).
    0x422c0c 0x422974
    # Lifted by lift_boot.py --incremental but not compiling yet (value-type ctors into string frames, scaled subscripts,
    # CRI File System API). Their names resolve through vaddr bridges in engine_stubs.h, which abort when reached:
    # StInfoSSAE::AddAnime, Lib_CPKManager::bindCPKFiles, ScrollModule addButton/update, CommonDialogWindowBase
    # ctor/open/update, CommonDialog::addLittleWindowUILine1, cricocos2d::getResourcePath, Lib_FileManager::getOSConvertPath.
    # (ScrollModule's dtor, 0x4b40c0, is now converted from the machine code.)
    0x3e5940 0x402fb0 0x6ed3d0
    # Lib_MultiInput::onTouchBegan/Moved/Ended/Cancelled and Touch::getLocation are hand-ported in
    # lift/multi_input_touch_port.cpp (the generated bodies drop this, the bool result, and the sret Vec2).
    0x402804 0x402970 0x402a54 0x402b50 0x8542fc
    # FLabel::init, setStringFunc, the four printf-style constructors and both setString overloads are hand-ported in
    # lift/flabel_text_port.cpp (host va_list; Ghidra scrambles init's parameter order and setStringFunc's registers).
    0x4aa898 0x4aaf84 0x4aa710 0x4aaa30 0x4aabc0 0x4aad4c 0x4ab630 0x4ab770 0x4ab2b4 0x4ab988 0x4aa694
    # Lib_GameCenterManager::LoadGameCenterData is hand-ported (TEMP) in lift/save_path_port.cpp (Ghidra drops the sret
    # std::string of getSavePathStatic, leaving the path uninitialised).
    0x401214
    # SpriteStudio runtime (analysis/ss_decomp): bodies that do not compile yet. Effects (SsEffect*/FuncParticle*,
    # std::list batches, the compare functor) are not needed by the UI animations; the CSprSSBP text-part and
    # auto-bind helpers (AddFont, SetSelecterString, setFontConfig, AutoBindAnimationFromTbl, CreateSSAE_and_AutoBind)
    # are printf-style or Ghidra-mistyped and wait for hand ports. ResourceManager::addData* and Lib_SpriteStudio are
    # hand-ported (lift/ss_resource_manager_port.cpp, lift/lib_sprite_studio_port.cpp).
    # PLT thunks lifted under libc/libm names (sinf, cosf, rand): as global definitions they replaced the host
    # functions for the whole binary and returned the value through lift_icall's integer return (every sin/cos was
    # garbage, which made SpriteStudio part matrices NaN). lift/libm_plt_bindings.cpp binds the host functions instead.
    0x3bcb20 0x3b81b0 0x3cca50
    # xpLibpad::GetAnalogPosition is hand-ported in lift/xp_libpad_analog_port.cpp (the body derefs byte DAT_ globals).
    0x4ea240
    # cocos2d::Node/Sprite members lifted 2026-12-18 (goclass nodesprite) that read unassigned registers (in_x8/in_x2):
    # the sret Rect/Vec2/AffineTransform result or a hidden argument is lost. Kept out so a call aborts visibly.
    0x7fecc8 0x7feec8 0x7ff728 0x8010c4 0x8018e4 0x801924 0x8019a0 0x8019ec 0x801adc 0x801c0c
    0x802430 0x8025ec 0x8026d0 0x8027b4 0x802828 0x802904 0x831c6c 0x8320c4 0x8321e0
    # AutoBindAnimationFromTbl (0x3e56bc 0x3e5724), setFontConfig (0x3e6364) and AddFont (0x3e7698) build since the
    # __thiscall prototype fix and hand fixes (2026-12-18).
    0x403ad8 0x403d60 0x4043fc
    # _preloadJavaDownloaderClass is hand-ported in lift/network_downloader_port.cpp (the generated body needs a JVM).
    0x7ebd28
    # nativeRender is hand-ported in lift/native_render_port.cpp (the generated body drops the Director receiver).
    0x6f685c
    # Frame chain is hand-ported: Director::drawScene (lift/director_draw_scene_port.cpp), Scheduler::update
    # (lift/scheduler_update_port.cpp), and Renderer::render (lift/renderer_render_port.cpp). Their generated bodies
    # are broken (stray writes, dropped receivers, or a non-compiling std::sort/visit path).
    # Mat4::createOrthographicOffCenter is hand-ported in lift/mat4_ortho_port.cpp (the generated body forwards no arguments).
    0x3b8620
    # GLProgram::initWithByteArrays (2-arg) and compileShader are hand-ported in lift/gl_program_port.cpp (the
    # generated 2-arg calls the excluded 4-arg body through a trap).
    0x86b05c 0x86b068
    # GLProgram::use is hand-ported in lift/gl_program_use_port.cpp (the generated body calls the unported GL::useProgram trap).
    0x86b900
    # Value::Value(const char *) is hand-ported in lift/value_ctor_cstr_port.cpp (the generated body writes past its string).
    0x8581b0
    # Image::initWithImageData is hand-ported in lift/image_init_with_image_data_port.cpp (the generated body calls
    # ZipUtils helpers through variadic prototypes that resolve to trap stubs).
    0x82e9e0
    # Image::initWithPngData and the libpng sig/create chain (png_sig_cmp, png_create_read_struct, png_create_read_struct_2)
    # are hand-ported in lift/image_init_with_png_data_port.cpp. The generated bodies drop results and arguments, and
    # their libpng calls use variadic prototypes, so every PNG decode returned 0.
    0x82eddc 0x950c58 0x95cf8c 0x95cf3c 0x82ff84 0x9601ec
    # Texture2D::getPixelFormatInfoMap reads a GOT slot the data image leaves at 0; hand-ported in
    # lift/texture2d_init_with_image_port.cpp.
    0x885584
    # Unnamed (FUN_) libpng/libjpeg internals and the JPEG loader; they call libpng/libjpeg internals that the
    # system libraries do not export, so the header-name filter below cannot catch them.
    0x82f1f8 0x954fc0 0x9508a8 0x9683e8 0x9685d4 0x968ab8 0x98755c 0x985298 0x985774 0x986d58 0x98b4a8
    0x98c0c8 0x98c1d4 0x98c89c 0x98fd70 0x98ff60 0x990b4c 0x990d04 0x990f40 0x991140 0x99010c 0x9900c4
    0x99097c 0x99dfa4 0x985204 0x98523c
    # (0x82ff84 is the PNG read callback; its generated body calls png_get_io_ptr() without the png argument.)
    # (0x9601ec is png_read_data; its generated body drops buf and n, so png_read_state.cpp owns it.)
    # GLProgram::setUniformLocationWith* family is hand-ported in lift/gl_program_set_uniform_port.cpp (the generated
    # bodies call an unresolved updateUniformLocation trap and pass glUniform arguments in the wrong order).
    0x86b908 0x86bf90 0x86bff4 0x86c06c 0x86c0f8 0x86c18c 0x86c1e0 0x86c234 0x86c28c 0x86c394
    # SpriteStudio engine support: libc++ unordered_map internals / bare member calls, hand-ported in
    # lift/ss_engine_support_port.cpp and lift/gl_program_state_set_uniform_float_port.cpp.
    0x86a148 0x86a154 0x871020 0x8742f4 0x8750c8 0x8896f4
    # Texture2D::initWithData PLT thunk with no parameters; the real body is hand-ported in
    # lift/texture2d_init_with_data_port.cpp.
    0x3ba4b0
    # Sprite::sortAllChildren inlines std::sort over a lambda type; hand-ported in lift/sprite_sort_children_port.cpp.
    0x815e88
    # Texture2D::getContentSize decompiled without `this`/sret (hand-ported in lift/texture2d_content_size_port.cpp);
    # Sprite::setTexture(std::string const&) inherits the dropped call and is off the boot path.
    0x882384 0x81523c
    # CommonDialog scroll/button family off the loading-dialog path: WindowManager (BUTTON_DATA/ButtonDataMgr/
    # WINDOW_DATA/WindowFace/init), ScrollModule add*, LoopScrollAttachment, CommonDialogTextDisp::addLine(Func), and
    # Generated bodies hit incomplete nested types, pointer-to-int truncation, and float-to-pointer casts; they
    # resolve through vaddr bridges that trap if reached. (The camp dialogs createExpLvUpWin / createCharaInfo,
    # 0x4c6124 / 0x4c905c, are asm2c translations now and build.)
    # Result/item/convert dialog builders (createAtomWin/createMpConvertWin/createItemCreateWin) call an unlifted
    # helper FUN_004ca4f4, and CommonDialogTextDisp::changeLineText calls the FLabel_setString overload; all off the
    # loading-dialog path and left as trapping bridges.
    # ScissorNode::visit inlines the std::function construction/teardown for its two scissor CustomCommands,
    # which the decompiler mangles into bogus nullary calls; hand-ported in lift/scissor_node_visit_port.cpp.
    0x4b68a0
    # CommonDialogTextDisp::open(int) had its `this` receiver dropped and rebuilt from a 32-bit cast of the
    # first parameter, truncating the pointer; hand-ported in lift/common_dialog_text_disp_open_port.cpp.
    0x4bb46c
    # CommonDialogWindowBase::update() fuses two adjacent float-passing virtual calls (setPosition +
    # setOpacity) into one scrambled lift_icall; hand-ported from the disassembly in
    # lift/common_dialog_window_base_update_port.cpp.
    0x4b9c98
    # Lib_SCRISoundManager_stopSEGame/changeSEGameVolume/Pan: hand-ported in lift/lib_cri_sound_manager_port.cpp (forwarded by name
    # in lift/hand_port_symbol_forwards.cpp).
    0x3f79bc 0x3f79e0 0x3f7a34
    # CommonDialogWindowBase::windowUpdateCorner/4Line/Inner: hand-ported in lift/common_dialog_window_base_update_port.cpp
    0x4ba104 0x4ba418 0x4ba978
    # Debugs::saveBinary calls Lib_FileManager::getSavePathStatic/getOSConvertPath and FileUtils::
    # fullPathForFilename as plain pointer-argument functions, dropping their hidden sret register;
    # hand-ported in lift/debugs_save_binary_port.cpp.
    0x4a78c0
    # bootpspScene::bootpspScene chains Lib_FileManager::getOSConvertPath and cricocos2d::
    # getResourcePath, both of which drop their hidden sret register the same way (identity/move on
    # this host); hand-ported in lift/bootpsp_scene_ctor_port.cpp.
    0x418ce4
    # VpspCocosDispFrameBufferSprite::create scrambles the argument order on its setPosition/setScale
    # virtual calls (self last instead of first, the same float-heavy-call bug seen elsewhere this
    # session); hand-ported in lift/vpsp_fb_sprite_create_port.cpp.
    0x4166fc
    # xpLibgpu::Init dereferences a cocos2d singleton (s_instance @ 0xac0fd0) that isn't constructed yet
    # at this point in boot to fetch a Texture2D for two framebuffer attachments; those two attachments
    # are stubbed to texture id 0 (deferred until xpLibgpu's draw path is implemented), everything else
    # kept identical; hand-ported in lift/xplibgpu_init_port.cpp.
    0x4ece54
    # Pre-existing bulk-decompiled cocos2d GPU/texture-pipeline internals (Texture2D format conversion,
    # mipmap upload, StateBlock, Renderer/EventDispatcher ctors, and a few malformed Ghidra placeholder
    # types) that were never individually verified. Their stale .o files compiled successfully against an
    # older engine_stubs.h and were never recompiled until the TitleScene incremental lift touched that
    # shared header, which upgraded several bridges (e.g. cocos2d_Texture2D_initWithData) from permissive
    # variadic declarations to strict typed ones that don't match these old call sites' argument counts.
    # None of this is on the boot path reached so far; deferred until the real GPU/draw-path work begins.
    # (A handful of other files in this batch that were ALSO broken but whose symbols are linked against
    # by still-compiling code were fixed directly instead of excluded: see engine_stubs.h's
    # cocos2d_Vec3_cross/_subtract and cocos2d_Mat4_transformVector bridges, the PVRTDecompressPVRTC and
    # etc1_pkm_* extern "C" linkage fixes, and generated/0x4fea10.c's AfxSetApp call.)
    0x6f33c4 0x6f34b4 0x6f72d8 0x7f02e0 0x8100d0 0x82597c 0x82fb94 0x8362f4
    0x839040 0x839078 0x83d490 0x840e74 0x841764 0x842084
    0x842218 0x842480 0x8426b8 0x842b94 0x842d5c 0x843154 0x8434e4 0x843848 0x843acc
    0x844320 0x8502fc 0x85be30 0x85c030 0x85d0dc 0x85ed84 0x85edec 0x85ef54
    0x8727c8 0x872af8 0x8791f4 0x87b208 0x87b2f8 0x87dbb4 0x882450
    0x8824a8 0x8829b4 0x882b80 0x882c00 0x883160 0x883854 0x884278 0x884d44 0x886908 0x8892a4
    0x88a3bc 0x88a74c 0x88d330 0x895e18 0x89781c 0x8bc628
    0x8cb2f4 0x8d963c 0x8d9658
    # Superseded by the hand port in lift/event_ctor.cpp, which defines the same C symbol.
    0x83fd84
    # Lifted zlib 1.2.8 set (adler32, crc32, inflate*, inflate_fast, uncompress, ...). valkyrie_game binds these C
    # symbols to the system libz instead: the lifted uncompress keeps its z_stream as separate Ghidra locals (garbage
    # zalloc on the host) and the lifted inflate_fast faulted. zlib_inflate_test still builds the lifted set.
    0x9b50f0 0x9b597c 0x9b9c54 0x9b9cd0 0x9b9cf4 0x9b9f24 0x9bc9b0 0x9bf6e4 0x9bf6f4 0x9c2608
    # XpTexClutMgr_Impl (PS1 texture/CLUT cache -> GL) bodies: Ghidra bitfield types (uint7/int5), pointer-type
    # confusion, undeclared free_align/xplibgpu_ImageConvBpp4toBpp32. Need hand ports.
    # GLView::handleTouchesBegin/Move/End/Cancel/OfEndOrCancel inline libc++ std::map tree code; hand-ported in
    # lift/glview_touch_port.cpp (the touch-id map lives on the host).
    0x82da30 0x82de70 0x82de84 0x82e0ac 0x82e3dc 0x82e3f4
    # Generated bodies that a hand port also registers at the same vaddr. lift_fn_register keeps whichever static
    # initializer runs last, so the winner depended on link order; excluding the generated body makes the hand port
    # (written because the generated body was wrong) win deterministically. fn_table.h now reports duplicates.
    0x832a0c 0x832b5c 0x833b7c 0x83645c 0x8365b8 0x83d740 0x842834 0x850c28 0x85122c 0x8517c0
    0x86c41c 0x873a44 0x87e25c 0x87e8c8 0x8829a8 0x885264 0x885480 0x8d5da0 0x8d6da4 0x8d6e10 0x834574
    # asm2c re-translations of functions that already have hand ports (std::function slots in
    # lift/std_function_port.cpp, movie API in lift/xp_movie_port.cpp, sound manager, battery, Game Center, help page,
    # GPU frame): the hand ports linked later and won, so these are excluded to keep that deterministic.
    0x3f13b8 0x3f5970 0x3f5974 0x3f5978 0x3f59bc 0x3f59e0 0x3f59e4 0x3f59e8 0x3f5a0c 0x3f5a28 0x3f6cb4
    0x3f6cb8 0x3f6cfc 0x3f6d20 0x3f6d24 0x3f6d28 0x3f6d4c 0x3f6d68 0x3f6d74 0x3f6ee0 0x3f6ee4 0x3f6ee8
    0x3f6f2c 0x3f6f50 0x3f6f54 0x3f6f58 0x3f6f7c 0x3f6f98 0x3f710c 0x3f7110 0x3f7154 0x3f7178 0x3f717c
    0x3f7180 0x3f71a4 0x3f71c0 0x3f71cc 0x3f76c0 0x3f77f0 0x3f8454 0x3f8458 0x3f849c 0x3f84c0 0x3f84c4
    0x3f84c8 0x3f84ec 0x3f8508 0x3f8514 0x3f8680 0x3f8684 0x3f8688 0x3f86cc 0x3f86f0 0x3f86f4 0x3f86f8
    0x3f8720 0x3f873c 0x40048c 0x4004c4 0x4004f0 0x4009d8 0x400bfc 0x400c74 0x401cb0 0x402c20 0x402c24
    0x402c68 0x402c8c 0x402c90 0x402c94 0x402cb8 0x402cd4 0x402ce0 0x402ce4 0x402d28 0x402d4c 0x402d50
    0x402d54 0x402d78 0x402d94 0x402da0 0x402da4 0x402de8 0x402e0c 0x402e10 0x402e14 0x402e38 0x402e54
    0x43a244 0x4a898c 0x4a8990 0x4a89b4 0x4a89c4 0x4a89c8 0x4a8ac0 0x4a8adc 0x4a8ae8 0x4b69e4 0x4b69e8
    0x4b6a20 0x4b6a38 0x4b6a3c 0x4b6ad0 0x4b6aec 0x4b6c60 0x4b6c64 0x4b6c88 0x4b6c98 0x4b6c9c 0x4b6ca8
    0x4b6cc4 0x4d843c 0x4d8440 0x4d8484 0x4d84a8 0x4d84ac 0x4d84b0 0x4d84d8 0x4d84f4 0x4d88d8 0x4d89bc
    0x4d8a3c 0x4d8af8 0x4d8c4c 0x4d8c88 0x4d8d1c 0x4d8d44 0x4d8d68 0x4d8e5c 0x4d8ebc 0x4d8f08 0x4d8f48
    0x4d8f68 0x4d910c 0x4d9138 0x4d9210 0x4d92e4 0x4d9490 0x4d96a0 0x4d9700 0x4d9740 0x4d975c 0x4d9784
    0x4d996c 0x4d9990 0x4ed9d8 0x4edd28 0x5e3384 0x6edb08 0x6eeed0 0x6eeed4 0x6eef0c 0x6eef24 0x6eef28
    0x6eef78 0x6eef94 0x6eefa0 0x6ef840 0x6ef844 0x6ef87c 0x6ef894 0x6ef898 0x6ef8bc 0x6ef8d8
    # StInfoSSAE::isHit: hand-ported in lift/pad_nav_port.cpp, which also records the buttons for keyboard/controller
    # navigation.
    0x3e7dcc
    0x3e8044
    # CMenuTitle::init: compiled inside lift/title_menu_layout_port.cpp, which rearranges the title buttons after it.
    0x43f6f4
    # CMenuOption::InitTitle: compiled inside lift/option_menu_layout_port.cpp (Extras and Licenses removed).
    0x42c64c
    # Set_DeadPram: compiled inside lift/cheat_dead_port.cpp (vp-settings.ini cheats.infinite_hp).
    0x5e3d5c
    # CVPSystemData::Load / Save: compiled inside lift/collection_unlock_port.cpp / system_data_save_port.cpp (collection unlock and
    # vp-settings.ini applied after loading; the unlock kept out of the save).
    0x424e28
    0x424648
    # CMenuLibrary::CMenuLibrary: compiled inside lift/collection_unlock_port.cpp (Complete Collection hidden).
    0x430a5c
    0x437380
    # WindowManager::ButtonDataMgr::updateButton: lift/button_data_mgr_pad_port.cpp (field choices: first choice
    # highlighted, A / B swapped for the pad).
    0x4ada94
    # CSprSSBP::StInfoSSAE::IsLongTap: lift/pad_nav_port.cpp (the button navigation holds is not a long tap).
    0x3e80bc
    # CMenuOptionEnv ctor and base dtor: compiled inside lift/settings_menu_port.cpp (scroll bar, keyboard support).
    0x43781c 0x437f54
    # CMenuLibSound ctor and D2: compiled inside lift/sound_mode_nav_port.cpp / sound_mode_nav_dtor_port.cpp.
    0x428d60 0x4296c4
    # CMenuLibVoice ctor: compiled inside lift/voice_collection_port.cpp (card name alignment).
    0x43bbd4 0x43c494
    # ss::Player::setFrame: compiled inside lift/ss_player_set_frame_port.cpp (Voice card text nudge).
    0x406a08
    # CSprSSBP::StInfoSSAE::Clean: compiled inside lift/ssae_clean_port.cpp (navigation forgets the button).
    0x3e46c0
    # CMenuLibSound::Action: compiled inside lift/sound_mode_action_port.cpp (track arrow pacing).
    0x429848
    # CMenuLibMovie ctor, Action and D2: compiled inside lift/movie_gallery_nav_{,action_,dtor_}port.cpp.
    0x42fd40 0x430190 0x4302e4
    # ScrollModule::update and dtor: compiled inside lift/scroll_nav_port.cpp (focus reveal, mouse wheel).
    0x4b5280 0x4b40c0
    # CMenuOptionEnv::update: compiled inside lift/settings_update_port.cpp (no click on the volume bars).
    0x4381d8
    # FldMovieSubTitle::drawBody: compiled inside lift/movie_subtitle_port.cpp (once per presented frame).
    0x5a30f4
    # fine_lib::AndroidManager::appTerminate: JNI call to the Java activity; host port in lift/app_terminate_port.cpp.
    0x3ef894
    # Lib_MultiInput::initMultiTouch: byte-wide DAT_ reads truncate the bind member pointers; hand-ported in
    # lift/lib_multi_input_init_port.cpp.
    0x40254c
)
# Bodies lifted by matching/loop that do not compile yet; their symbols resolve to traps in lift/trap_stubs.cpp, so
# reaching one at runtime aborts with its name. Remove a line once its body compiles or is hand-ported.
file(STRINGS ${CMAKE_SOURCE_DIR}/lift/excluded_pending.txt LIFT_GAME_EXCLUDED_PENDING REGEX "^0x[0-9a-f]+")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/lift/excluded_pending.txt)
list(APPEND LIFT_GAME_EXCLUDED ${LIFT_GAME_EXCLUDED_PENDING})
string(REPLACE ";" "|" LIFT_GAME_EXCLUDED_RE "${LIFT_GAME_EXCLUDED}")
file(GLOB LIFT_GAME_GENERATED CONFIGURE_DEPENDS ${PORT_SRC}/lift/generated/*.c)
list(FILTER LIFT_GAME_GENERATED EXCLUDE REGEX "/(${LIFT_GAME_EXCLUDED_RE})\\.c$")
# libpng and libjpeg bodies are replaced by the host libraries, so drop every generated body whose name
# (the "// name @ 0xADDR" header comment) is a libpng or libjpeg function. Their callers in the build are
# then resolved by the system libraries or by the traps in lift/trap_stubs.cpp.
set(LIFT_GAME_GENERATED_FILTERED "")
foreach(_lift_file IN LISTS LIFT_GAME_GENERATED)
    file(STRINGS ${_lift_file} _lift_header REGEX "^// .* @ 0x" LIMIT_COUNT 1)
    if(NOT _lift_header MATCHES "^// (png_|jpeg_|jinit_|jcopy_|jdiv_)")
        list(APPEND LIFT_GAME_GENERATED_FILTERED ${_lift_file})
    endif()
endforeach()
set(LIFT_GAME_GENERATED ${LIFT_GAME_GENERATED_FILTERED})
file(GLOB LIFT_GAME_HAND CONFIGURE_DEPENDS ${PORT_SRC}/lift/*.cpp)
# Hand ports of libpng and libjpeg internals are dead once the system libpng is linked. Their host tests still build.
list(FILTER LIFT_GAME_HAND EXCLUDE REGEX "/(zlib_inflate|zlib_tables|png_create_struct|png_icc|png_error_port|png_gamma_table|png_filters_neon_init|png_read_rows|png_math|png_filters|png_read_state|jpeg_dqt|jpeg_dri)\\.cpp$")
set_source_files_properties(${LIFT_GAME_GENERATED} PROPERTIES LANGUAGE CXX)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT LIFT_TRANSLATE)
    # Linux ARM64 builds the hand ports as they are, but a few name their symbols with Mach-O asm labels
    # (__asm__("_name")). ELF symbols have no leading underscore, so those files are built from copies without it
    # (the translated builds strip it in win/translate_sources.py).
    set(_lift_elf_dir ${CMAKE_BINARY_DIR}/lift_elf)
    set(_lift_hand_elf "")
    foreach(_src IN LISTS LIFT_GAME_HAND)
        file(READ ${_src} _text)
        if(_text MATCHES "__asm__\\(\"_")
            string(REPLACE "__asm__(\"_" "__asm__(\"" _text "${_text}")
            get_filename_component(_name ${_src} NAME)
            if(_name STREQUAL "trap_stubs.cpp")
                # Traps are fallbacks. Where long and uint64_t mangle alike (Linux), a trap can share its name with a
                # body that does exist, so on ELF the traps are weak and the real definition wins.
                string(REGEX REPLACE "(__asm__\\(\"[^\"]*\"\\));" "\\1 __attribute__((weak));" _text "${_text}")
            endif()
            set(_out ${_lift_elf_dir}/${_name})
            set(_old "")
            if(EXISTS ${_out})
                file(READ ${_out} _old)
            endif()
            if(NOT _old STREQUAL _text)
                file(WRITE ${_out} "${_text}")
            endif()
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${_src})
            list(APPEND _lift_hand_elf ${_out})
        else()
            list(APPEND _lift_hand_elf ${_src})
        endif()
    endforeach()
    set(LIFT_GAME_HAND ${_lift_hand_elf})
endif()

if(LIFT_TRANSLATE)
    # The generated bodies all start with the same large headers, so they share a precompiled one.
    add_library(valkyrie_lifted OBJECT ${LIFT_GAME_GENERATED})
    target_include_directories(valkyrie_lifted PRIVATE ${PORT_SRC}/.. ${PORT_SRC}/lift ${PORT_SRC}/host_compat)
    if(WIN32)
        target_include_directories(valkyrie_lifted PRIVATE ${PORT_SRC}/win/include)
    endif()
    target_precompile_headers(valkyrie_lifted PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${PORT_SRC}/win/lifted_pch.h>")
    target_compile_options(valkyrie_lifted PRIVATE ${LIFT_WIN_FLAGS})
    set(LIFT_GAME_GENERATED $<TARGET_OBJECTS:valkyrie_lifted>)
endif()
add_executable(valkyrie_game
    ${PORT_SRC}/src/game_main.cpp
    ${PORT_SRC}/src/frame_pacer.cpp
    ${CMAKE_SOURCE_DIR}/src/ff_icon.cpp  # host GL only: untranslated, so its GL function pointer stays a plain one
    ${PORT_SRC}/src/host_window.cpp
    ${PORT_SRC}/src/vp_settings.cpp
    ${LIFT_GAME_GENERATED}
    ${LIFT_GAME_HAND}
)
target_include_directories(valkyrie_game PRIVATE
    ${PORT_SRC}/.. ${PORT_SRC}/lift ${PORT_SRC}/host_compat)
# The game data is found at run time (src/game_data.cpp): game-data beside the program or in the user data folder,
# imported from the player's APK files on the first start. A developer build also finds the extracted APK and data
# image in the source tree; release builds (-DVALKYRIE_RELEASE=ON) leave those paths out.
option(VALKYRIE_RELEASE "Release build: no source-tree paths compiled in" OFF)
set(VALKYRIE_VERSION "dev" CACHE STRING "Version shown in the log (the release tag without its v)")
target_sources(valkyrie_game PRIVATE
    ${PORT_SRC}/src/game_data.cpp
    ${PORT_SRC}/src/user_paths.cpp
    ${PORT_SRC}/src/app_icon.cpp
    ${PORT_SRC}/src/cr_image.cpp
)
target_include_directories(valkyrie_game PRIVATE ${CMAKE_BINARY_DIR}/launcher)  # icon_png.inc (src/app_icon.cpp)
if(VALKYRIE_RELEASE)
    # src/user_paths.cpp: a release build keeps the player's files in their data folder (or the portable folder).
    set_source_files_properties(${PORT_SRC}/src/user_paths.cpp PROPERTIES COMPILE_DEFINITIONS VALKYRIE_RELEASE_BUILD=1)
endif()
# Only game_main.cpp prints the version: on the whole target, every new version would change every compile command
# (and miss the CI compiler cache).
set_property(SOURCE ${PORT_SRC}/src/game_main.cpp APPEND PROPERTY COMPILE_DEFINITIONS VALKYRIE_VERSION_STRING="${VALKYRIE_VERSION}")
if(NOT VALKYRIE_RELEASE)
    target_compile_definitions(valkyrie_game PRIVATE
        VALKYRIE_DEV_DATA_IMAGE="${CMAKE_SOURCE_DIR}/../build/data/libmygame_image.bin"
        VALKYRIE_DEV_ASSET_ROOT="${CMAKE_SOURCE_DIR}/../extracted/assets")
endif()
target_link_libraries(valkyrie_game PRIVATE ZLIB::ZLIB PNG::PNG)
if(APPLE)
    # src/frame_pacer.cpp: vsync timestamps (CVDisplayLink) and the display under the window.
    target_link_libraries(valkyrie_game PRIVATE "-framework CoreVideo" "-framework CoreGraphics")
    # audio/sound_mixer.cpp: output through the default output unit (SDL audio would also open recording devices).
    target_link_libraries(valkyrie_game PRIVATE "-framework AudioToolbox")
endif()
if(WIN32)
    file(GLOB VALKYRIE_WIN_SOURCES CONFIGURE_DEPENDS ${PORT_SRC}/win/*.cpp)
    list(FILTER VALKYRIE_WIN_SOURCES EXCLUDE REGEX "/test_globals\\.cpp$")
    enable_language(RC)
    target_sources(valkyrie_game PRIVATE ${VALKYRIE_WIN_SOURCES} ${CMAKE_SOURCE_DIR}/win/valkyrie_game.rc)
    target_include_directories(valkyrie_game PRIVATE ${PORT_SRC}/win/include ${ANGLE_INCLUDE_DIR})
    target_compile_options(valkyrie_game PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${PORT_SRC}/win/win_compat.h>" "$<$<COMPILE_LANGUAGE:CXX>:${LIFT_WIN_FLAGS}>")
    target_link_libraries(valkyrie_game PRIVATE dbghelp dwmapi winmm psapi pthread)
    # Each translated function keeps a 16 KB emulated stack in its host frame, and the calls nest deeply.
    target_link_options(valkyrie_game PRIVATE -Wl,--stack,268435456 -Wl,--error-limit=0)
    get_filename_component(LIFT_TOOLS_DIR ${CMAKE_CXX_COMPILER} DIRECTORY)
    add_custom_command(TARGET valkyrie_game POST_BUILD COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_SOURCE_DIR}/win/copy_dlls.py $<TARGET_FILE:valkyrie_game> ${LIFT_TOOLS_DIR}/llvm-objdump.exe
        ${ANGLE_LIB_DIR}/../bin ${LIFT_TOOLS_DIR} VERBATIM)
elseif(LIFT_TRANSLATE)
    # Linux x86-64: the calling-convention adapters and the host function table of the Windows build, without its
    # Windows API stand-ins (win_compat.cpp).
    target_sources(valkyrie_game PRIVATE ${PORT_SRC}/win/lift_abi.cpp ${PORT_SRC}/win/host_functions.cpp
        ${PORT_SRC}/win/zlib_win64.cpp)
    target_compile_options(valkyrie_game PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${PORT_SRC}/win/win_compat.h>" "$<$<COMPILE_LANGUAGE:CXX>:${LIFT_WIN_FLAGS}>")
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(valkyrie_game PRIVATE pthread dl)
    # ELF has no alias to a symbol of another object file (lift/ghidra_shim.h LIFT_ALIAS_LABEL): the code-address
    # labels of generated/label_aliases.c become symbol assignments in a linker script.
    file(STRINGS ${PORT_SRC}/lift/generated/label_aliases.c _lift_alias_lines REGEX "^LIFT_ALIAS_LABEL")
    set(_lift_alias_script "/* Generated by CMakeLists.txt from lift/generated/label_aliases.c. */\n")
    foreach(_line IN LISTS _lift_alias_lines)
        string(REGEX REPLACE "^LIFT_ALIAS_LABEL\\(\"([^\"]+)\", *\"([^\"]+)\"\\).*" "\\1 = \\2;" _assign "${_line}")
        string(APPEND _lift_alias_script "${_assign}\n")
    endforeach()
    file(WRITE ${CMAKE_BINARY_DIR}/label_aliases.ld "${_lift_alias_script}")
    target_link_options(valkyrie_game PRIVATE ${CMAKE_BINARY_DIR}/label_aliases.ld)
    if(VALKYRIE_RELEASE)
        # Release archives keep SDL2, libpng, FFmpeg and libc++ in lib/ beside the program (scripts/ci/package_release.py).
        set_target_properties(valkyrie_game PROPERTIES BUILD_RPATH "\$ORIGIN/lib")
    endif()
endif()
# SDL2 opens the window (--window) and supplies keyboard, mouse, touch and gamepad input (src/host_window.cpp).
if(APPLE)
    # Same plain -I / direct link as valkyrie_recomp (see the note there about the stale x86 SDL2 headers).
    foreach(_sdl2_inc IN LISTS SDL2_INCLUDE_DIRS)
        set_source_files_properties(${PORT_SRC}/src/host_window.cpp PROPERTIES COMPILE_OPTIONS "-I${_sdl2_inc}")
    endforeach()
    target_link_libraries(valkyrie_game PRIVATE ${SDL2_LDFLAGS})
    set_target_properties(valkyrie_game PROPERTIES BUILD_RPATH "${SDL2_LIBRARY_DIRS}")
else()
    target_link_libraries(valkyrie_game PRIVATE ${SDL2_TARGET})
endif()
# Movie playback (step 12): host USM demuxer + FFmpeg libavcodec decoders (mpeg1video, adpcm_adx), used by
# lift/xp_movie_port.cpp. FFmpeg is optional: without it movies are skipped (the game's "no movie" path).
# libavcodec/libavutil are LGPL-2.1+ when FFmpeg is configured without --enable-gpl (vcpkg's default); Homebrew's
# ffmpeg is a GPL build, so link an LGPL build for redistribution.
file(GLOB VALKYRIE_MOVIE_SOURCES CONFIGURE_DEPENDS ${PORT_SRC}/movie/*.cpp)
target_sources(valkyrie_game PRIVATE ${VALKYRIE_MOVIE_SOURCES})
find_package(PkgConfig QUIET)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(VALKYRIE_FFMPEG IMPORTED_TARGET libavcodec libavutil)
endif()
if(VALKYRIE_FFMPEG_FOUND)
    target_link_libraries(valkyrie_game PRIVATE PkgConfig::VALKYRIE_FFMPEG)
    set_source_files_properties(${PORT_SRC}/movie/movie_decoder.cpp PROPERTIES COMPILE_DEFINITIONS VALKYRIE_HAVE_FFMPEG=1)
    # Host test: decodes every movie in movieData.cpk (tests/movie_decoder_test.cpp).
    add_executable(movie_decoder_test ${PORT_SRC}/tests/movie_decoder_test.cpp ${PORT_SRC}/movie/usm_demuxer.cpp ${PORT_SRC}/movie/movie_decoder.cpp
        ${PORT_SRC}/movie/movie_audio.cpp ${PORT_SRC}/lift/cpk_archive.cpp)
    target_include_directories(movie_decoder_test PRIVATE ${PORT_SRC}/..)
    target_link_libraries(movie_decoder_test PRIVATE PkgConfig::VALKYRIE_FFMPEG ZLIB::ZLIB)
    target_sources(movie_decoder_test PRIVATE ${PORT_SRC}/movie/video_file.cpp)
    # Custom videos (movie/video_file.cpp) also need the demuxers, swscale and swresample.
    pkg_check_modules(VALKYRIE_FFMPEG_VIDEO IMPORTED_TARGET libavformat libavcodec libavutil libswscale libswresample)
    if(VALKYRIE_FFMPEG_VIDEO_FOUND)
        target_link_libraries(valkyrie_game PRIVATE PkgConfig::VALKYRIE_FFMPEG_VIDEO)
        target_link_libraries(movie_decoder_test PRIVATE PkgConfig::VALKYRIE_FFMPEG_VIDEO)
        set_source_files_properties(${PORT_SRC}/movie/video_file.cpp ${PORT_SRC}/movie/video_import.cpp PROPERTIES COMPILE_DEFINITIONS VALKYRIE_HAVE_FFMPEG_VIDEO=1)
    else()
        message(WARNING "FFmpeg (libavformat, libswscale, libswresample) not found: custom videos will not play")
    endif()
else()
    find_package(FFMPEG QUIET)  # vcpkg's ffmpeg wrapper (FFMPEG_INCLUDE_DIRS / FFMPEG_LIBRARIES)
    if(FFMPEG_FOUND)
        target_include_directories(valkyrie_game PRIVATE ${FFMPEG_INCLUDE_DIRS})
        target_link_libraries(valkyrie_game PRIVATE ${FFMPEG_LIBRARIES})
        set_source_files_properties(${PORT_SRC}/movie/movie_decoder.cpp PROPERTIES COMPILE_DEFINITIONS VALKYRIE_HAVE_FFMPEG=1)
        set_source_files_properties(${PORT_SRC}/movie/video_file.cpp ${PORT_SRC}/movie/video_import.cpp PROPERTIES COMPILE_DEFINITIONS VALKYRIE_HAVE_FFMPEG_VIDEO=1)
    else()
        message(WARNING "FFmpeg (libavcodec, libavutil) not found: valkyrie_game will skip movies")
    endif()
endif()
if(EGL_LIBRARY AND GLESV2_LIBRARY)
    target_link_libraries(valkyrie_game PRIVATE ${EGL_LIBRARY} ${GLESV2_LIBRARY})
    # Electron's ANGLE names itself ./libEGL.dylib, which only loads when the current folder holds it: keep a copy
    # beside the game and load that one, wherever the game is started from (the launcher, a terminal).
    if(APPLE)
        add_custom_command(TARGET valkyrie_game POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${EGL_LIBRARY} ${GLESV2_LIBRARY} $<TARGET_FILE_DIR:valkyrie_game>
            COMMAND install_name_tool -change ./libEGL.dylib @executable_path/libEGL.dylib
                    -change ./libGLESv2.dylib @executable_path/libGLESv2.dylib $<TARGET_FILE:valkyrie_game>
            COMMAND codesign --force --sign - $<TARGET_FILE:valkyrie_game>
            VERBATIM)
    endif()
else()
    message(WARNING "valkyrie_game needs ANGLE libEGL/libGLESv2; set -DANGLE_LIB_DIR to build it")
endif()

# --- Audio (roadmap step 11) ---
# Host back end of the Lib_CRISoundManager port (lift/lib_cri_sound_manager_port.cpp): HCA decoding with the vendored
# clHCA (third_party/clhca, ISC licence, from vgmstream) and SDL2 audio output. No CRI code is used.
add_library(valkyrie_clhca STATIC ${PORT_SRC}/third_party/clhca/clhca.c)
target_link_libraries(valkyrie_game PRIVATE valkyrie_clhca)
target_sources(valkyrie_game PRIVATE ${PORT_SRC}/audio/sound_mixer.cpp ${PORT_SRC}/audio/custom_ost.cpp ${PORT_SRC}/audio/custom_sfx.cpp)
# Custom soundtrack files (audio/custom_ost.cpp): FFmpeg's libavformat / libswresample decode mp3, wav, flac, ogg.
if(PKG_CONFIG_FOUND)
    pkg_check_modules(VALKYRIE_FFMPEG_AUDIO IMPORTED_TARGET libavformat libavcodec libavutil libswresample)
endif()
if(VALKYRIE_FFMPEG_AUDIO_FOUND)
    target_link_libraries(valkyrie_game PRIVATE PkgConfig::VALKYRIE_FFMPEG_AUDIO)
    set_source_files_properties(${PORT_SRC}/audio/custom_ost.cpp PROPERTIES COMPILE_DEFINITIONS VALKYRIE_HAVE_FFMPEG_AUDIO=1)
else()
    message(WARNING "FFmpeg (libavformat, libswresample) not found: custom soundtrack files will not play")
endif()
# Optional PS1 sound effects imported from the player's own discs (ps1/ps1_sounds.h).
target_sources(valkyrie_game PRIVATE ${PORT_SRC}/ps1/disc_image.cpp ${PORT_SRC}/ps1/ps1_sounds.cpp)
# The PS1 audio import (ps1/ps1_import.h, `--import-ps1`): sound effects, music and the Japanese voices rendered from
# the player's own discs through the game's sound driver (MIPS interpreter + SPU model).
target_sources(valkyrie_game PRIVATE ${PORT_SRC}/ps1/vp_disc.cpp ${PORT_SRC}/ps1/ps1_mips.cpp
    ${PORT_SRC}/ps1/ps1_spu.cpp ${PORT_SRC}/ps1/ps1_driver.cpp ${PORT_SRC}/ps1/ps1_audio_file.cpp
    ${PORT_SRC}/ps1/ps1_import.cpp ${PORT_SRC}/movie/video_import.cpp)
if(VALKYRIE_FFMPEG_AUDIO_FOUND)
    set_source_files_properties(${PORT_SRC}/ps1/ps1_audio_file.cpp PROPERTIES COMPILE_DEFINITIONS VALKYRIE_HAVE_FFMPEG_AUDIO=1)
endif()
if(APPLE)
    foreach(_sdl2_inc IN LISTS SDL2_INCLUDE_DIRS)
        set_property(SOURCE ${PORT_SRC}/audio/sound_mixer.cpp APPEND PROPERTY COMPILE_OPTIONS "-I${_sdl2_inc}")
    endforeach()
endif()
add_executable(hca_decode_test ${PORT_SRC}/tests/hca_decode_test.cpp ${PORT_SRC}/lift/cpk_archive.cpp)
target_include_directories(hca_decode_test PRIVATE ${PORT_SRC}/..)
target_link_libraries(hca_decode_test PRIVATE valkyrie_clhca)
add_test(NAME hca_decode_test COMMAND hca_decode_test ${CMAKE_SOURCE_DIR}/../extracted/assets/soundData.cpk)

# Host-only tests for hand-ported lifted code. These are not linked into valkyrie_recomp.
enable_testing()
# Frame pacer scheduling checks and a simulation of the windowed loop against 60 / 59.94 / 120 Hz displays.
add_executable(frame_pacer_test ${PORT_SRC}/tests/frame_pacer_test.cpp ${PORT_SRC}/src/frame_pacer.cpp)
if(APPLE)
    target_link_libraries(frame_pacer_test PRIVATE "-framework CoreVideo" "-framework CoreGraphics")
endif()
add_test(NAME frame_pacer_test COMMAND frame_pacer_test)

add_executable(time_stretch_test ${PORT_SRC}/tests/time_stretch_test.cpp)
target_include_directories(time_stretch_test PRIVATE ${PORT_SRC}/..)
add_test(NAME time_stretch_test COMMAND time_stretch_test)

add_executable(unz_reader_test
    ${PORT_SRC}/tests/unz_reader_test.cpp
    ${PORT_SRC}/lift/unz_reader.cpp
)
target_include_directories(unz_reader_test PRIVATE ${PORT_SRC}/.. ${PORT_SRC}/lift)
add_test(NAME unz_reader_test
    COMMAND unz_reader_test ${CMAKE_SOURCE_DIR}/../raw_apk/split_config.en.apk)

# Runs the lifted zlib inflate against a zlib.compress stream. Only the lifted objects are linked, not host zlib,
# so the test uses ZLIB_INCLUDE_DIR for the z_stream header alone.
set(ZLIB_LIFTED_DIR ${PORT_SRC}/lift)
set(ZLIB_LIFTED_GEN ${ZLIB_LIFTED_DIR}/generated)
set(ZLIB_LIFTED_SOURCES
    ${ZLIB_LIFTED_GEN}/0x9b9f24.c
    ${ZLIB_LIFTED_GEN}/0x9b9cd0.c
    ${ZLIB_LIFTED_GEN}/0x9b9cf4.c
    ${ZLIB_LIFTED_GEN}/0x9b9c54.c
    ${ZLIB_LIFTED_GEN}/0x9b50f0.c
    ${ZLIB_LIFTED_GEN}/0x9b597c.c
    ${ZLIB_LIFTED_GEN}/0x9bc9b0.c
    ${ZLIB_LIFTED_GEN}/0x9bf6e4.c
    ${ZLIB_LIFTED_GEN}/0x9bf6f4.c
    ${ZLIB_LIFTED_GEN}/0x9c2608.c
)
set_source_files_properties(${ZLIB_LIFTED_SOURCES} PROPERTIES LANGUAGE CXX)
add_executable(zlib_inflate_test
    ${PORT_SRC}/tests/zlib_inflate_test.cpp
    ${ZLIB_LIFTED_SOURCES}
    ${ZLIB_LIFTED_DIR}/zlib_inflate.cpp
    ${ZLIB_LIFTED_DIR}/zlib_tables.cpp
    ${ZLIB_LIFTED_DIR}/data_image.cpp
)
target_include_directories(zlib_inflate_test PRIVATE ${PORT_SRC}/.. ${ZLIB_LIFTED_DIR} ${ZLIB_INCLUDE_DIR})
add_test(NAME zlib_inflate_test COMMAND zlib_inflate_test ${CMAKE_SOURCE_DIR}/../build/data/libmygame_image.bin)

# Checks the libpng row unfilters bound to the LAB_ filter labels against hand-computed PNG vectors.
add_executable(png_filters_test
    ${PORT_SRC}/tests/png_filters_test.cpp
    ${PORT_SRC}/lift/png_filters.cpp
)
add_test(NAME png_filters_test COMMAND png_filters_test)

# Checks the hand-ported libpng muldiv, reciprocal, and gamma helpers against hand-computed values.
add_executable(png_math_test
    ${PORT_SRC}/tests/png_math_test.cpp
    ${PORT_SRC}/lift/png_math.cpp
)
add_test(NAME png_math_test COMMAND png_math_test)

# Checks the hand-ported libc++ throw helpers (out_of_range and length_error) through their registered vaddrs.
add_executable(std_throw_test
    ${PORT_SRC}/tests/std_throw_test.cpp
    ${PORT_SRC}/lift/std_throw.cpp
)
add_test(NAME std_throw_test COMMAND std_throw_test)
target_include_directories(std_throw_test PRIVATE ${PORT_SRC}/..)

# Checks the hand-ported libpng read-path helpers (set_read_fn, read_chunk_header, set_sPLT, free_jmpbuf)
# against hand-computed struct state, with the libpng helpers they call faked.
add_executable(png_read_state_test
    ${PORT_SRC}/tests/png_read_state_test.cpp
    ${PORT_SRC}/lift/png_read_state.cpp
)
target_include_directories(png_read_state_test PRIVATE ${PORT_SRC}/..)
add_test(NAME png_read_state_test COMMAND png_read_state_test)

# Checks the hand-ported png_icc_set_sRGB against a synthetic profile, using real zlib checksums.
add_executable(png_icc_test
    ${PORT_SRC}/tests/png_icc_test.cpp
    ${PORT_SRC}/lift/png_icc.cpp
)
target_include_directories(png_icc_test PRIVATE ${PORT_SRC}/..)
target_link_libraries(png_icc_test PRIVATE ZLIB::ZLIB)
add_test(NAME png_icc_test COMMAND png_icc_test)

# Checks the hand-ported png_build_gamma_table on a fake png_struct. The gamma helpers come from png_math.cpp.
add_executable(png_gamma_table_test
    ${PORT_SRC}/tests/png_gamma_table_test.cpp
    ${PORT_SRC}/lift/png_gamma_table.cpp
    ${PORT_SRC}/lift/png_math.cpp
)
target_include_directories(png_gamma_table_test PRIVATE ${PORT_SRC}/..)
add_test(NAME png_gamma_table_test COMMAND png_gamma_table_test)

# Checks the hand-ported png_create_png_struct against faked libpng helpers and a synthetic data image.
add_executable(png_create_struct_test
    ${PORT_SRC}/tests/png_create_struct_test.cpp
    ${PORT_SRC}/lift/png_create_struct.cpp
)
target_include_directories(png_create_struct_test PRIVATE ${PORT_SRC}/..)
add_test(NAME png_create_struct_test COMMAND png_create_struct_test)

# Checks the hand-ported png_read_start_row and png_read_finish_row against faked libpng helpers.
add_executable(png_read_rows_test
    ${PORT_SRC}/tests/png_read_rows_test.cpp
    ${PORT_SRC}/lift/png_read_rows.cpp
)
target_include_directories(png_read_rows_test PRIVATE ${PORT_SRC}/..)
add_test(NAME png_read_rows_test COMMAND png_read_rows_test)

add_executable(png_filters_neon_init_test
    ${PORT_SRC}/tests/png_filters_neon_init_test.cpp
    ${PORT_SRC}/lift/png_filters_neon_init.cpp
)
target_include_directories(png_filters_neon_init_test PRIVATE ${PORT_SRC}/..)
add_test(NAME png_filters_neon_init_test COMMAND png_filters_neon_init_test)

# Runs the seven generated NEON row filters through the function table and checks them against scalar PNG rules.
set(PNG_NEON_ROW_SOURCES
    ${PORT_SRC}/lift/generated/0x97b010.c
    ${PORT_SRC}/lift/generated/0x97b03c.c
    ${PORT_SRC}/lift/generated/0x97b138.c
    ${PORT_SRC}/lift/generated/0x97b2a4.c
    ${PORT_SRC}/lift/generated/0x97b0ac.c
    ${PORT_SRC}/lift/generated/0x97b1d8.c
    ${PORT_SRC}/lift/generated/0x97b410.c
)
set_source_files_properties(${PNG_NEON_ROW_SOURCES} PROPERTIES LANGUAGE CXX)
add_executable(png_neon_filters_test
    ${PORT_SRC}/tests/png_neon_filters_test.cpp
    ${PORT_SRC}/lift/neon_helpers.cpp
    ${PNG_NEON_ROW_SOURCES}
)
target_include_directories(png_neon_filters_test PRIVATE ${PORT_SRC}/..)
add_test(NAME png_neon_filters_test COMMAND png_neon_filters_test)

# Checks that a function registered under its original vaddr resolves and is callable.
add_executable(fn_table_test ${PORT_SRC}/tests/fn_table_test.cpp)
target_include_directories(fn_table_test PRIVATE ${PORT_SRC}/..)
add_test(NAME fn_table_test COMMAND fn_table_test)

# Windows only: the emulated AArch64 argument registers (win/lift_abi.h) that lifted indirect calls go through.
if(WIN32)
    add_executable(lift_abi_test ${PORT_SRC}/tests/lift_abi_test.cpp ${PORT_SRC}/win/lift_abi.cpp)
    target_include_directories(lift_abi_test PRIVATE ${PORT_SRC}/..)
    add_test(NAME lift_abi_test COMMAND lift_abi_test)
endif()

# Needs a display: creates a hidden SDL2 window and GL context, then presents frames.
add_executable(sdl_gl_probe ${PORT_SRC}/tests/sdl_gl_probe.cpp)
target_link_libraries(sdl_gl_probe PRIVATE ${SDL2_TARGET})
if(WIN32)
    # The probe's main() takes no arguments, so SDL2main's renaming to SDL_main(int, char**) cannot apply.
    target_compile_definitions(sdl_gl_probe PRIVATE SDL_MAIN_HANDLED)
    target_link_libraries(sdl_gl_probe PRIVATE opengl32)
endif()
if(APPLE)
    find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)
    target_link_libraries(sdl_gl_probe PRIVATE ${OPENGL_FRAMEWORK})
endif()
add_test(NAME sdl_gl_probe COMMAND sdl_gl_probe)

# Loads ANGLE's libEGL/libGLESv2 from ANGLE_LIB_DIR at runtime and draws a GLES 2.0 triangle offscreen.
# Set with -DANGLE_LIB_DIR=/path/to/dir containing libEGL.dylib and libGLESv2.dylib.
if(ANGLE_LIB_DIR AND NOT WIN32)
    add_executable(gles_probe ${PORT_SRC}/tests/gles_probe.cpp)
    target_link_libraries(gles_probe PRIVATE ${CMAKE_DL_LIBS})
    add_test(NAME gles_probe COMMAND gles_probe ${ANGLE_LIB_DIR})

    # Links the hand-ported GLProgram link/uniform code against ANGLE (forwarded GL imports).
    add_executable(gl_program_link_test
        ${PORT_SRC}/tests/gl_program_link_test.cpp
        ${PORT_SRC}/lift/gl_program.cpp
        ${PORT_SRC}/lift/gl_program_slots.cpp
        ${PORT_SRC}/lift/data_image.cpp
    )
    target_include_directories(gl_program_link_test PRIVATE ${PORT_SRC}/.. ${PORT_SRC}/lift)
    target_link_libraries(gl_program_link_test PRIVATE ${CMAKE_DL_LIBS})
    add_test(NAME gl_program_link_test COMMAND gl_program_link_test ${ANGLE_LIB_DIR} ${CMAKE_SOURCE_DIR}/../build/data/libmygame_image.bin)
endif()

# The host tests compile the same translated sources as the game, so on Windows they need its compatibility layer too:
# the forced win_compat.h include, the POSIX shim headers, the lifted-code flags, the shim and ABI sources, and the
# system libraries those use.
if(WIN32)
    foreach(_t hca_decode_test frame_pacer_test unz_reader_test zlib_inflate_test png_filters_test png_math_test
               std_throw_test png_read_state_test png_icc_test png_gamma_table_test png_create_struct_test
               png_read_rows_test png_filters_neon_init_test png_neon_filters_test fn_table_test sdl_gl_probe
               lift_abi_test movie_decoder_test)
        if(TARGET ${_t})
            target_sources(${_t} PRIVATE ${PORT_SRC}/win/win_compat.cpp ${PORT_SRC}/win/lift_abi.cpp
                ${PORT_SRC}/win/zlib_win64.cpp ${PORT_SRC}/win/test_globals.cpp)
            target_include_directories(${_t} PRIVATE ${PORT_SRC}/.. ${PORT_SRC}/win/include)
            target_compile_options(${_t} PRIVATE
                "$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${PORT_SRC}/win/win_compat.h>" "$<$<COMPILE_LANGUAGE:CXX>:${LIFT_WIN_FLAGS}>")
            target_link_libraries(${_t} PRIVATE ZLIB::ZLIB dbghelp dwmapi winmm psapi pthread)
        endif()
    endforeach()
endif()

# The launcher (launcher/): game files, the PS1 audio import, vp-settings.ini and the portable switch, then Play. It
# runs the game's own executable for the imports, so it needs none of the lifted code: Dear ImGui on SDL_Renderer,
# tinyfiledialogs for the file choosers, the Marcellus font compiled in. Built from the untranslated sources.
# Embedded files as byte arrays (<build>/launcher/*.inc): the launcher's fonts (launcher/fonts: Marcellus, and Cinzel
# for its lining digits), the logo, and the app icon the game's window shows too (src/app_icon.cpp).
foreach(_font launcher/fonts/Marcellus-Regular.ttf:marcellus_ttf launcher/fonts/Cinzel-Variable.ttf:cinzel_ttf
              resources/logo.png:logo_png resources/icon-512.png:icon_png resources/github-mark.png:github_png)
    string(REPLACE ":" ";" _font "${_font}")
    list(GET _font 0 _ttf)
    list(GET _font 1 _inc)
    set(_ttf ${CMAKE_SOURCE_DIR}/${_ttf})
    set(_inc ${CMAKE_BINARY_DIR}/launcher/${_inc}.inc)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${_ttf})  # a changed file reruns this
    if(NOT EXISTS ${_inc} OR ${_ttf} IS_NEWER_THAN ${_inc})
        file(READ ${_ttf} _font_hex HEX)
        string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," _font_hex "${_font_hex}")
        string(REGEX REPLACE "((0x..,){16})" "\\1\n" _font_hex "${_font_hex}")
        file(WRITE ${_inc} "${_font_hex}\n")
    endif()
endforeach()
option(VALKYRIE_LAUNCHER "Build the launcher (LennethRecomp)" ON)
if(VALKYRIE_LAUNCHER)
    set(_imgui ${CMAKE_SOURCE_DIR}/third_party/imgui)
    add_executable(lenneth_launcher
        ${CMAKE_SOURCE_DIR}/launcher/launcher_main.cpp
        ${CMAKE_SOURCE_DIR}/launcher/child_process.cpp
        ${CMAKE_SOURCE_DIR}/launcher/ini_file.cpp
        ${CMAKE_SOURCE_DIR}/launcher/updater.cpp
        ${CMAKE_SOURCE_DIR}/launcher/phone_import.cpp
        ${CMAKE_SOURCE_DIR}/src/user_paths.cpp
        ${_imgui}/imgui.cpp ${_imgui}/imgui_draw.cpp ${_imgui}/imgui_tables.cpp ${_imgui}/imgui_widgets.cpp
        ${_imgui}/backends/imgui_impl_sdl2.cpp ${_imgui}/backends/imgui_impl_sdlrenderer2.cpp
        ${CMAKE_SOURCE_DIR}/third_party/tinyfiledialogs/tinyfiledialogs.c
        ${CMAKE_SOURCE_DIR}/third_party/qrcodegen/qrcodegen.c)  # the QR code for pairing a phone over Wi-Fi
    set_target_properties(lenneth_launcher PROPERTIES OUTPUT_NAME LennethRecomp)
    target_include_directories(lenneth_launcher PRIVATE ${CMAKE_SOURCE_DIR}/.. ${CMAKE_SOURCE_DIR}/launcher
        ${CMAKE_BINARY_DIR}/launcher ${_imgui} ${CMAKE_SOURCE_DIR}/third_party/tinyfiledialogs
        ${CMAKE_SOURCE_DIR}/third_party/qrcodegen)
    # Updates: the latest release of VALKYRIE_GITHUB_REPO (owner/name; the release workflow passes its own repository),
    # archive lenneth-recomp-<VALKYRIE_PLATFORM>-<version>.zip. Left empty, the launcher does not check.
    set(VALKYRIE_GITHUB_REPO "" CACHE STRING "GitHub repository (owner/name) whose releases the launcher updates from")
    set(VALKYRIE_PLATFORM "" CACHE STRING "Release platform name (windows-x64, macos-arm64, linux-x64, ...)")
    target_compile_definitions(lenneth_launcher PRIVATE VALKYRIE_VERSION_STRING="${VALKYRIE_VERSION}" SDL_MAIN_HANDLED
        VALKYRIE_GITHUB_REPO="${VALKYRIE_GITHUB_REPO}" VALKYRIE_PLATFORM="${VALKYRIE_PLATFORM}")
    if(VALKYRIE_RELEASE)
        target_compile_definitions(lenneth_launcher PRIVATE VALKYRIE_RELEASE_BUILD=1)
    endif()
    if(APPLE)
        target_include_directories(lenneth_launcher PRIVATE ${SDL2_INCLUDE_DIRS})
        target_link_libraries(lenneth_launcher PRIVATE ${SDL2_LDFLAGS})
        set_target_properties(lenneth_launcher PROPERTIES BUILD_RPATH "${SDL2_LIBRARY_DIRS}")
        if(VALKYRIE_RELEASE)
            set_target_properties(lenneth_launcher PROPERTIES INSTALL_RPATH "@executable_path/../Frameworks")
        endif()
    else()
        target_link_libraries(lenneth_launcher PRIVATE ${SDL2_TARGET})
    endif()
    target_link_libraries(lenneth_launcher PRIVATE PNG::PNG ZLIB::ZLIB)  # the logo and icon; the update archive
    if(WIN32)
        target_sources(lenneth_launcher PRIVATE ${CMAKE_SOURCE_DIR}/win/valkyrie_game.rc)
        target_link_libraries(lenneth_launcher PRIVATE comdlg32 ole32 shell32)
        target_link_options(lenneth_launcher PRIVATE -mwindows)
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_link_libraries(lenneth_launcher PRIVATE pthread)
        if(VALKYRIE_RELEASE)
            set_target_properties(lenneth_launcher PROPERTIES BUILD_RPATH "\$ORIGIN/lib")
        endif()
    endif()
    # The phone import's adb output parsers and pairing QR code (tests/phone_import_test.cpp).
    add_executable(phone_import_test ${CMAKE_SOURCE_DIR}/tests/phone_import_test.cpp
        ${CMAKE_SOURCE_DIR}/launcher/phone_import.cpp ${CMAKE_SOURCE_DIR}/launcher/child_process.cpp
        ${CMAKE_SOURCE_DIR}/launcher/updater.cpp ${CMAKE_SOURCE_DIR}/third_party/qrcodegen/qrcodegen.c)
    target_include_directories(phone_import_test PRIVATE ${CMAKE_SOURCE_DIR}/.. ${CMAKE_SOURCE_DIR}/launcher
        ${CMAKE_SOURCE_DIR}/third_party/qrcodegen)
    target_link_libraries(phone_import_test PRIVATE ZLIB::ZLIB)
    if(WIN32)
        target_link_libraries(phone_import_test PRIVATE shell32)
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_link_libraries(phone_import_test PRIVATE pthread)
    endif()
    add_test(NAME phone_import_test COMMAND phone_import_test)
endif()
