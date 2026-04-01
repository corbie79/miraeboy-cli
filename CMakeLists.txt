cmake_minimum_required(VERSION 3.24)
project(MiraeboyEngine VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(MIRAEBOY_BUILD_EXAMPLES "Build example applications" ON)
option(MIRAEBOY_ENABLE_SCRIPTING "Enable Lua scripting via sol2" OFF)

# ──────────────────────────────────────────────
# Third-party dependencies via CPM
# ──────────────────────────────────────────────
include(cmake/CPM.cmake)

# wgpu-native (WebGPU)
# Pre-built binaries are downloaded per platform
set(WGPU_VERSION "22.1.0.5")
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64|AMD64")
        set(WGPU_ARCH "x86_64-linux")
    else()
        set(WGPU_ARCH "aarch64-linux")
    endif()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(WGPU_ARCH "x86_64-windows-msvc")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64")
        set(WGPU_ARCH "aarch64-macos")
    else()
        set(WGPU_ARCH "x86_64-macos")
    endif()
endif()

CPMAddPackage(
    NAME wgpu
    URL "https://github.com/gfx-rs/wgpu-native/releases/download/v${WGPU_VERSION}/wgpu-${WGPU_ARCH}-release.zip"
    DOWNLOAD_ONLY YES
)

if(wgpu_ADDED)
    add_library(wgpu STATIC IMPORTED GLOBAL)
    target_include_directories(wgpu INTERFACE ${wgpu_SOURCE_DIR})

    if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
        set_target_properties(wgpu PROPERTIES
            IMPORTED_LOCATION "${wgpu_SOURCE_DIR}/libwgpu_native.lib"
        )
        target_link_libraries(wgpu INTERFACE d3dcompiler ws2_32 userenv bcrypt ntdll opengl32)
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        set_target_properties(wgpu PROPERTIES
            IMPORTED_LOCATION "${wgpu_SOURCE_DIR}/libwgpu_native.a"
        )
        target_link_libraries(wgpu INTERFACE
            "-framework Metal" "-framework MetalKit" "-framework QuartzCore"
            "-framework CoreGraphics" "-framework IOKit" "-framework IOSurface"
        )
    else()
        set_target_properties(wgpu PROPERTIES
            IMPORTED_LOCATION "${wgpu_SOURCE_DIR}/libwgpu_native.a"
        )
        target_link_libraries(wgpu INTERFACE vulkan dl pthread m)
    endif()
endif()

# GLM
CPMAddPackage(
    NAME glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
)

# EnTT
CPMAddPackage(
    NAME EnTT
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG v3.14.0
)

# stb_image (header-only)
CPMAddPackage(
    NAME stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
    DOWNLOAD_ONLY YES
)
if(stb_ADDED)
    add_library(stb INTERFACE)
    target_include_directories(stb INTERFACE ${stb_SOURCE_DIR})
endif()

# KTX-Software
CPMAddPackage(
    NAME ktx
    GIT_REPOSITORY https://github.com/KhronosGroup/KTX-Software.git
    GIT_TAG v4.3.2
    OPTIONS
        "KTX_FEATURE_TESTS OFF"
        "KTX_FEATURE_TOOLS OFF"
)

# nlohmann/json
CPMAddPackage(
    NAME nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)

# FlatBuffers
CPMAddPackage(
    NAME flatbuffers
    GIT_REPOSITORY https://github.com/google/flatbuffers.git
    GIT_TAG v24.3.25
    OPTIONS
        "FLATBUFFERS_BUILD_TESTS OFF"
)

# miniaudio (header-only)
CPMAddPackage(
    NAME miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.21
    DOWNLOAD_ONLY YES
)
if(miniaudio_ADDED)
    add_library(miniaudio INTERFACE)
    target_include_directories(miniaudio INTERFACE ${miniaudio_SOURCE_DIR})
endif()

# Jolt Physics
CPMAddPackage(
    NAME JoltPhysics
    GIT_REPOSITORY https://github.com/jrouwe/JoltPhysics.git
    GIT_TAG v5.2.0
    SOURCE_SUBDIR "Build"
)

# Dear ImGui
CPMAddPackage(
    NAME imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.8
    DOWNLOAD_ONLY YES
)
if(imgui_ADDED)
    add_library(imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    )
    target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})
endif()

# spdlog
CPMAddPackage(
    NAME spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.15.0
)

# enkiTS
CPMAddPackage(
    NAME enkits
    GIT_REPOSITORY https://github.com/dougbinks/enkiTS.git
    GIT_TAG v1.11
)

# sol2 + Lua (optional)
if(MIRAEBOY_ENABLE_SCRIPTING)
    CPMAddPackage(
        NAME lua
        GIT_REPOSITORY https://github.com/lua/lua.git
        GIT_TAG v5.4.7
        DOWNLOAD_ONLY YES
    )
    if(lua_ADDED)
        file(GLOB LUA_SOURCES ${lua_SOURCE_DIR}/*.c)
        list(REMOVE_ITEM LUA_SOURCES ${lua_SOURCE_DIR}/lua.c ${lua_SOURCE_DIR}/luac.c)
        add_library(lua STATIC ${LUA_SOURCES})
        target_include_directories(lua PUBLIC ${lua_SOURCE_DIR})
    endif()

    CPMAddPackage(
        NAME sol2
        GIT_REPOSITORY https://github.com/ThePhD/sol2.git
        GIT_TAG v3.3.0
    )
endif()

# ──────────────────────────────────────────────
# Engine library
# ──────────────────────────────────────────────
file(GLOB_RECURSE ENGINE_SOURCES src/*.cpp)
file(GLOB_RECURSE ENGINE_HEADERS include/*.h)

add_library(miraeboy_engine STATIC ${ENGINE_SOURCES} ${ENGINE_HEADERS})

target_include_directories(miraeboy_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(miraeboy_engine
    PUBLIC
        wgpu
        glm::glm
        EnTT::EnTT
        stb
        ktx
        nlohmann_json::nlohmann_json
        flatbuffers
        miniaudio
        Jolt
        imgui
        spdlog::spdlog
        enkiTS
)

if(MIRAEBOY_ENABLE_SCRIPTING)
    target_link_libraries(miraeboy_engine PUBLIC sol2 lua)
    target_compile_definitions(miraeboy_engine PUBLIC MIRAEBOY_SCRIPTING_ENABLED)
endif()

# ──────────────────────────────────────────────
# Examples
# ──────────────────────────────────────────────
if(MIRAEBOY_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
