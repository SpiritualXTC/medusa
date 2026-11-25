# CMakeLists.txt : entry point for medusa. Global settings and packages live here;
# each library, backend and sample has its own CMakeLists.txt.
#
# 3.21 matches the CMakePresets.json version (3).
cmake_minimum_required (VERSION 3.21)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

INCLUDE_DIRECTORIES("src")
INCLUDE_DIRECTORIES("include")

project ("medusa")

set(CMAKE_CXX_STANDARD 20)

# Every executable goes straight into the build dir (bin/): paths resolve from the exe's
# directory (../config/, ../data/), so it must sit one level below the repo root.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")


# Backend Inclusions
set(MEDUSA_OPENGL_SUPPORT 0)
set(MEDUSA_VULKAN_SUPPORT 0)
set(MEDUSA_METAL_SUPPORT 0)

if (WIN32 OR LINUX)
    set(MEDUSA_OPENGL_SUPPORT 1)
    # TODO: Vulkan Support
endif()
if (APPLE)
    # TODO: Metal Support
endif()


# Find key packages
# Found here so their imported targets are visible to every subdirectory.
find_package(spdlog CONFIG REQUIRED)
find_package(Boost REQUIRED COMPONENTS filesystem)
find_package(yaml-cpp CONFIG REQUIRED)

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(SDL2_mixer CONFIG REQUIRED)
find_package(SDL2_net CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)

find_package(Freetype REQUIRED)
find_package(msdfgen CONFIG REQUIRED)
find_package(harfbuzz CONFIG REQUIRED)

find_package(glm CONFIG REQUIRED)

find_package(assimp REQUIRED assimp)


if (MEDUSA_OPENGL_SUPPORT)
    find_package(GLEW REQUIRED)
    find_package(OpenGL REQUIRED)
endif()


# GLM projections use a 0..1 depth range (Vulkan/Metal/D3D) instead of GL's -1..1.
# The GL backend matches it with glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE).
# Applied to every target so all translation units agree on the GLM convention.
add_compile_definitions(GLM_FORCE_DEPTH_ZERO_TO_ONE)


# Medusa Compile Definitions
add_compile_definitions(MEDUSA_OPENGL_SUPPORT=${MEDUSA_OPENGL_SUPPORT})
add_compile_definitions(MEDUSA_VULKAN_SUPPORT=${MEDUSA_VULKAN_SUPPORT})
add_compile_definitions(MEDUSA_METAL_SUPPORT=${MEDUSA_METAL_SUPPORT})


# Libraries
# =========
add_subdirectory(src/engine)

if (MEDUSA_OPENGL_SUPPORT)
    add_subdirectory(src/opengl)
endif()


# Samples
# =======
add_subdirectory(samples/gl_demo)

# TODO: Add tests and install targets if needed.
