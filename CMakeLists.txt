cmake_minimum_required(VERSION 3.24)

if(APPLE AND NOT CMAKE_OSX_SYSROOT)
    execute_process(
        COMMAND xcrun --sdk macosx --show-sdk-path
        OUTPUT_VARIABLE DR_MACOS_SDK
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    if(DR_MACOS_SDK)
        set(CMAKE_OSX_SYSROOT "${DR_MACOS_SDK}" CACHE PATH "macOS SDK path" FORCE)
    endif()
endif()

project(DarkReignModernized LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE AND NOT CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "Target macOS architecture" FORCE)
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "The native engine requires 64-bit pointers")
endif()
# DR_PORT_LP64 selects reconstructed 64-bit pointer layouts on both LP64 and
# LLP64. The width of C long is independent. See dr_types.h for field types.
add_library(dr_native_layout INTERFACE)
target_compile_definitions(dr_native_layout INTERFACE DR_PORT_NATIVE=1 DR_PORT_LP64=1)

option(DR_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(DR_BUILD_TESTS "Build unit tests" ON)

set(DR_COMPAT_HEADER "${CMAKE_SOURCE_DIR}/src/platform/port_compat.h")

find_package(PkgConfig REQUIRED)

find_package(SDL3 QUIET)
if(NOT TARGET SDL3::SDL3)
    pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)
    set(DR_SDL3_TARGET PkgConfig::SDL3)
else()
    set(DR_SDL3_TARGET SDL3::SDL3)
endif()

pkg_check_modules(VORBISFILE REQUIRED IMPORTED_TARGET vorbisfile)
pkg_check_modules(VORBIS REQUIRED IMPORTED_TARGET vorbis)
pkg_check_modules(OGG REQUIRED IMPORTED_TARGET ogg)

find_package(SDL3_net QUIET)
if(NOT TARGET SDL3_net::SDL3_net)
    pkg_check_modules(SDL3_NET REQUIRED IMPORTED_TARGET sdl3-net)
    set(DR_SDL3_NET_TARGET PkgConfig::SDL3_NET)
else()
    set(DR_SDL3_NET_TARGET SDL3_net::SDL3_net)
endif()
pkg_check_modules(MINIUPNPC REQUIRED IMPORTED_TARGET miniupnpc)

add_library(dr_port_warnings INTERFACE)
target_compile_options(dr_port_warnings INTERFACE
    -Wall
    -Wextra
    -Werror=pointer-to-int-cast
    -Werror=int-to-pointer-cast
    -Wno-unused-parameter
)

if(DR_SANITIZERS)
    target_compile_options(dr_port_warnings INTERFACE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )
    target_link_options(dr_port_warnings INTERFACE
        -fsanitize=address,undefined
    )
endif()

# Core compatibility & VFS library
add_library(dr_port_core STATIC
    src/platform/display.cpp
    src/platform/host_paths.cpp
    src/platform/game_paths.cpp
    "${CMAKE_SOURCE_DIR}/src/platform/port_compat.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/vfs.cpp"
)
target_include_directories(dr_port_core PUBLIC
    "${CMAKE_SOURCE_DIR}/src/platform"
    "${CMAKE_SOURCE_DIR}/include"
)
target_link_libraries(dr_port_core PUBLIC dr_native_layout)
target_link_libraries(dr_port_core PRIVATE dr_port_warnings)
if(WIN32)
    target_link_libraries(dr_port_core PRIVATE shell32 ole32 uuid advapi32)
endif()

# Portable C++ replacements for x86 assembly routines
add_library(dr_asm_compat STATIC
    "${CMAKE_SOURCE_DIR}/src/platform/asm_compat/monochrome_compat.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/asm_compat/raster_compat.cpp"
)
target_link_libraries(dr_asm_compat PRIVATE dr_port_warnings)

# Vendored standalone libsmacker C library (LGPLv2.1, zero FFmpeg dependency)
set(DR_SMACKER_LINKAGE STATIC)
if(WIN32)
    set(DR_SMACKER_LINKAGE SHARED)
endif()
add_library(dr_smacker ${DR_SMACKER_LINKAGE}
    "${CMAKE_SOURCE_DIR}/third_party/libsmacker/smacker.c"
)
target_include_directories(dr_smacker PUBLIC "${CMAKE_SOURCE_DIR}/third_party/libsmacker")
target_compile_options(dr_smacker PRIVATE "-fmacro-prefix-map=${CMAKE_SOURCE_DIR}=." -Wno-sign-compare -Wno-unused-variable -Wno-unused-parameter)
if(DR_SANITIZERS)
    target_compile_options(dr_smacker PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
endif()

# Reconstructed Dark Reign game engine translation units
include("${CMAKE_SOURCE_DIR}/cmake/game_sources.cmake")

add_library(dr_game_objs OBJECT ${DR_GAME_SOURCES})
target_include_directories(dr_game_objs PRIVATE
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/src/platform"
)
target_link_libraries(dr_game_objs PRIVATE dr_native_layout)
target_compile_options(dr_game_objs PRIVATE
    -include "${DR_COMPAT_HEADER}"
    -fno-strict-aliasing
    -fwrapv
    -ftrivial-auto-var-init=zero
    -Werror=pointer-to-int-cast
    -Werror=int-to-pointer-cast
    -Wno-deprecated-declarations
    -Wno-writable-strings
    -Wno-unused-function
    -Wno-unused-variable
    -Wno-unused-parameter
)
if(DR_SANITIZERS)
    target_compile_options(dr_game_objs PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    # Older Apple Clang includes vptr in the undefined group. The reconstructed
    # game has partial legacy class declarations without linkable C++ RTTI.
    # Keep ASan and the other UBSan checks, including full checks on the port.
    if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 18)
        target_compile_options(dr_game_objs PRIVATE -fno-sanitize=vptr)
    endif()
endif()

# Platform & SDL3 backend object library
add_library(dr_platform_objs OBJECT
    "${CMAKE_SOURCE_DIR}/src/platform/darkreign_main.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/ai_campaign.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/gameplay_tests.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/sdl_video.cpp"
    src/platform/presentation.cpp
    "${CMAKE_SOURCE_DIR}/src/platform/sdl_input.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/sdl_audio.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/sdl_smacker.cpp"
    src/platform/display_menu.cpp
    src/platform/battle_camera.cpp
    "${CMAKE_SOURCE_DIR}/src/platform/mp_menu.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/win32_compat.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/platform_stubs.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/lp64_data_tables.cpp"
    "${CMAKE_SOURCE_DIR}/src/platform/platform_cpp_stubs.S"
)
target_include_directories(dr_platform_objs PRIVATE
    "${CMAKE_SOURCE_DIR}/src/platform"
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/third_party/libsmacker"
)
target_link_libraries(dr_platform_objs PRIVATE dr_native_layout)
target_compile_definitions(dr_platform_objs PRIVATE DR_PORT_NO_FOPEN_REDIRECT=1)
target_compile_options(dr_platform_objs PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-include;${DR_COMPAT_HEADER};-Wno-unused-parameter>
)
target_link_libraries(dr_platform_objs PRIVATE
    ${DR_SDL3_NET_TARGET}
    ${DR_SDL3_TARGET}
    PkgConfig::MINIUPNPC
    PkgConfig::VORBISFILE
    PkgConfig::VORBIS
    PkgConfig::OGG
)
if(DR_SANITIZERS)
    target_compile_options(dr_platform_objs PRIVATE
        $<$<COMPILE_LANGUAGE:CXX>:-fsanitize=address,undefined;-fno-omit-frame-pointer>
    )
endif()

# Socket headers need the host SDK, isolated from legacy game types.
add_library(dr_transport OBJECT src/platform/sdl_net_dp.cpp)
target_link_libraries(dr_transport PUBLIC dr_port_warnings ${DR_SDL3_NET_TARGET} ${DR_SDL3_TARGET} PkgConfig::MINIUPNPC)

# Main native SDL3 executable
add_executable(darkreign
    $<TARGET_OBJECTS:dr_platform_objs>
    $<TARGET_OBJECTS:dr_game_objs>
    $<TARGET_OBJECTS:dr_transport>
)
target_link_libraries(darkreign PRIVATE
    dr_asm_compat
    dr_port_core
    dr_smacker
    ${DR_SDL3_NET_TARGET}
    ${DR_SDL3_TARGET}
    PkgConfig::MINIUPNPC
    PkgConfig::VORBISFILE
    PkgConfig::VORBIS
    PkgConfig::OGG
)
if(WIN32)
    target_link_libraries(darkreign PRIVATE ws2_32)
    enable_language(RC)
    target_sources(darkreign PRIVATE packaging/windows/game.rc)
    target_include_directories(darkreign PRIVATE packaging/windows)
    set_target_properties(darkreign PROPERTIES WIN32_EXECUTABLE TRUE)
    install(TARGETS darkreign dr_smacker RUNTIME DESTINATION .)
    install(FILES packaging/windows/README-Install.txt DESTINATION .)
    install(FILES packaging/windows/vorbis-COPYING.txt DESTINATION notices)
    install(FILES third_party/libsmacker/COPYING third_party/libsmacker/smacker.c
        third_party/libsmacker/smacker.h third_party/libsmacker/smk_malloc.h
        DESTINATION notices/libsmacker)
endif()
if(DR_SANITIZERS)
    target_link_options(darkreign PRIVATE -fsanitize=address,undefined)
endif()

# Unit tests
if(DR_BUILD_TESTS)
    enable_testing()
    # Test fixtures use assert for setup as well as verification in Release.
    add_compile_options(-UNDEBUG)

    add_executable(test_range_overlay
        tests/test_range_overlay.cpp
        src/game/range_overlay.cpp
        src/game/recovery_27531f8a_1b760.cpp
        src/game/range_overlay_visibility.cpp
        src/game/range_overlay_draw.cpp
        src/game/range_overlay_legend.cpp
        src/game/native_shadows.cpp
        src/game/line.cpp
        src/game/weapon_check_shot.cpp
        src/game/unit_fog_terrain_modifier.cpp
        src/game/recovery_27531f8a_1a1e0.cpp
        src/game/native_strings.cpp
    )
    target_include_directories(test_range_overlay PRIVATE src/platform)
    target_compile_options(test_range_overlay PRIVATE -include "${DR_COMPAT_HEADER}")
    target_link_libraries(test_range_overlay PRIVATE dr_port_core dr_port_warnings dr_asm_compat)
    if(DR_SANITIZERS)
        target_compile_options(test_range_overlay PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(test_range_overlay PRIVATE -fsanitize=address,undefined)
    endif()
    add_test(NAME test_range_overlay COMMAND test_range_overlay)

    add_executable(test_terrain_cache
        tests/test_terrain_cache.cpp
        src/game/map_view_update.cpp
        src/game/mapview_render_tile.cpp
        src/game/mapview_helper.cpp
        src/game/recovered_3dee0.cpp
        src/game/tactics_3e7c0.cpp
        src/game/fog_init_visibility_tables.cpp
        src/game/fog_update_viewport_masks.cpp
        src/game/graph_draw_fog_buffer.cpp
        src/game/recovery_d700f.cpp
        src/game/graph_blit_bitmap.cpp
        src/game/graph_fill.cpp
        src/game/random.cpp
        src/game/native_strings.cpp
    )
    target_compile_options(test_terrain_cache PRIVATE -include "${DR_COMPAT_HEADER}")
    target_link_libraries(test_terrain_cache PRIVATE dr_port_core dr_port_warnings dr_asm_compat)
    add_test(NAME test_terrain_cache COMMAND test_terrain_cache)

    add_executable(test_transport tests/test_transport.cpp)
    target_include_directories(test_transport PRIVATE src/platform)
    target_link_libraries(test_transport PRIVATE dr_transport dr_port_warnings)
    if(WIN32)
        target_link_libraries(test_transport PRIVATE ws2_32)
    endif()
    add_test(NAME test_transport COMMAND test_transport)
    set_tests_properties(test_transport PROPERTIES TIMEOUT 20 FAIL_REGULAR_EXPRESSION "Leaked thread")

    add_executable(test_compat
        tests/test_compat.cpp
        src/game/native_movement.cpp
        src/game/native_shadows.cpp
    )
    target_compile_options(test_compat PRIVATE -include "${DR_COMPAT_HEADER}")
    target_link_libraries(test_compat PRIVATE dr_port_core dr_port_warnings)
    add_test(NAME test_compat COMMAND test_compat)

    add_executable(test_battle_camera
        tests/test_battle_camera.cpp
        src/platform/battle_camera.cpp
        src/game/map_view.cpp
    )
    target_compile_options(test_battle_camera PRIVATE -include "${DR_COMPAT_HEADER}")
    target_link_libraries(test_battle_camera PRIVATE dr_port_core dr_port_warnings ${DR_SDL3_TARGET})
    add_test(NAME test_battle_camera COMMAND test_battle_camera)

    add_executable(test_battle_interaction
        tests/test_battle_interaction.cpp
        src/game/strategic_icons.cpp
        src/game/map_view.cpp
        src/game/map_view_screen_to_world_x.cpp
        src/game/mapview_screen_to_world_y.cpp
        src/game/mapview_find_unit_at_pixel.cpp
        src/game/map_is_interior_tile.cpp
        src/game/igievnt_dispatch_input_event.cpp
        src/game/igievnt_scroll_map.cpp
        src/game/recovery_af180.cpp
    )
    target_include_directories(test_battle_interaction PRIVATE src/platform)
    target_compile_options(test_battle_interaction PRIVATE -include "${DR_COMPAT_HEADER}")
    target_link_libraries(test_battle_interaction PRIVATE dr_port_core dr_port_warnings)
    add_test(NAME test_battle_interaction COMMAND test_battle_interaction)

    add_executable(test_vfs "${CMAKE_SOURCE_DIR}/tests/test_vfs.cpp")
    target_link_libraries(test_vfs PRIVATE dr_port_core dr_port_warnings)
    add_test(NAME test_vfs COMMAND test_vfs)

    add_executable(test_asm_compat "${CMAKE_SOURCE_DIR}/tests/test_asm_compat.cpp")
    target_link_libraries(test_asm_compat PRIVATE dr_asm_compat dr_port_warnings)
    add_test(NAME test_asm_compat COMMAND test_asm_compat)

    add_executable(dr-sdl3-smoke "${CMAKE_SOURCE_DIR}/tests/sdl3_smoke.cpp")
    target_compile_options(dr-sdl3-smoke PRIVATE -include "${DR_COMPAT_HEADER}")
    target_link_libraries(dr-sdl3-smoke PRIVATE
        dr_port_core
        dr_port_warnings
        ${DR_SDL3_TARGET}
        PkgConfig::VORBISFILE
        PkgConfig::VORBIS
        PkgConfig::OGG
    )
    add_test(NAME sdl3_smoke COMMAND dr-sdl3-smoke --smoke-frames 5)

    add_executable(test_sdl_audio
        "${CMAKE_SOURCE_DIR}/tests/test_sdl_audio.cpp"
        "${CMAKE_SOURCE_DIR}/src/platform/sdl_audio.cpp"
    )
    target_compile_options(test_sdl_audio PRIVATE -include "${DR_COMPAT_HEADER}")
    target_link_libraries(test_sdl_audio PRIVATE
        dr_port_core
        ${DR_SDL3_TARGET}
        PkgConfig::VORBISFILE
        PkgConfig::VORBIS
        PkgConfig::OGG
    )
    if(DR_SANITIZERS)
        target_compile_options(test_sdl_audio PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(test_sdl_audio PRIVATE -fsanitize=address,undefined)
    endif()
    add_test(NAME test_sdl_audio COMMAND test_sdl_audio)

    add_executable(test_sdl_ux
        "${CMAKE_SOURCE_DIR}/tests/test_sdl_ux.cpp"
        "${CMAKE_SOURCE_DIR}/src/game/event_dequeue.cpp"
        "${CMAKE_SOURCE_DIR}/src/platform/sdl_video.cpp"
        src/platform/presentation.cpp
        "${CMAKE_SOURCE_DIR}/src/platform/sdl_input.cpp"
    )
    # Set before the forced include, as for dr_platform_objs. Native profile
    # streams must not be rewritten to use the legacy game asset VFS.
    target_compile_definitions(test_sdl_ux PRIVATE DR_PORT_NO_FOPEN_REDIRECT=1)
    target_compile_options(test_sdl_ux PRIVATE -include "${DR_COMPAT_HEADER}")
    target_link_libraries(test_sdl_ux PRIVATE
        dr_port_core
        ${DR_SDL3_TARGET}
    )
    if(DR_SANITIZERS)
        target_compile_options(test_sdl_ux PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(test_sdl_ux PRIVATE -fsanitize=address,undefined)
    endif()
    add_test(NAME test_sdl_ux COMMAND test_sdl_ux)

    set(DR_TEST_DATA_DIR "" CACHE PATH "Optional local GOG directory for media tests")
    if(DR_TEST_DATA_DIR)
        add_executable(test_sdl_smacker tests/test_sdl_smacker.cpp src/platform/sdl_smacker.cpp)
        target_link_libraries(test_sdl_smacker PRIVATE dr_port_core dr_smacker dr_port_warnings ${DR_SDL3_TARGET})
        add_test(NAME smacker_media COMMAND test_sdl_smacker "${DR_TEST_DATA_DIR}")
        add_test(NAME redbook_media COMMAND test_sdl_audio "${DR_TEST_DATA_DIR}")
    endif()
endif()
