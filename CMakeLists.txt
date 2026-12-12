cmake_minimum_required(VERSION 3.14)
project(Project2 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(external/glfw-3.5.1)
find_package(OpenGL REQUIRED)

# GLM 1.0.1 is fetched from the official repository:
# https://github.com/g-truc/glm.git
#
# EXTERNAL — NOT VERIFIED IN LABS.
# FetchContent is build configuration for the math types used by the shared
# headers. It is not a graphics implementation, and it was not taken from the
# university lab materials.
include(FetchContent)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE
)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_LIBRARY OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glm)

# Assimp 5.4.3 (model loading for Model.cpp), built from source so it works
# with MinGW. The Lab 4 template ships assimp-vc143-mt.lib, which only links
# with Visual Studio. Tests, tools and exporters are off to keep the build fast;
# only the importers for common model formats are built.
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
# Windows, including MinGW, keeps Assimp's bundled zlib. macOS uses the
# SDK zlib because AppleClang 21 cannot compile Assimp 5.4.3's copy.
if(APPLE)
    set(ASSIMP_BUILD_ZLIB OFF CACHE BOOL "" FORCE)
else()
    set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "" FORCE)
endif()
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_OBJ_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_GLTF_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_COLLADA_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_3DS_IMPORTER ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG v5.4.3
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(assimp)

add_executable(Project2
    src/main.cpp
    src/Camera.cpp
    src/Player.cpp
    src/Input.cpp
    src/HUD.cpp
    src/Shader.cpp
    src/Model.cpp
    src/Texture.cpp
    src/Lights.cpp
    src/Ground.cpp
    src/Scene1.cpp
    src/Scene2.cpp
    src/Audio.cpp # sound playback implementation
    external/glad/src/glad.c
)

target_include_directories(Project2 PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/external/glad/include
    ${CMAKE_SOURCE_DIR}/external/miniaudio # location of miniaudio.h

)
# lets main.cpp find assets/ no matter which folder the exe runs from
target_compile_definitions(Project2 PRIVATE PROJECT_ROOT="${CMAKE_SOURCE_DIR}")

target_link_libraries(Project2 PRIVATE glfw OpenGL::GL glm::glm assimp)
