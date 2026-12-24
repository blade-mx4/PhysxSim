cmake_minimum_required(VERSION 3.16)
project(Engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default to Release if no build type was given
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# ---- Libraries (installed through MSYS2) ----
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm QUIET)      # optional: falls back to Libs/glm if not installed

# ---- Jolt Physics ----
# 1) Try an installed copy:  pacman -S mingw-w64-x86_64-joltphysics
# 2) Otherwise download and build it from source
find_package(Jolt QUIET CONFIG)
if(NOT Jolt_FOUND)
    message(STATUS "Jolt not installed, fetching from GitHub...")
    include(FetchContent)

    set(TARGET_UNIT_TESTS       OFF CACHE BOOL "" FORCE)
    set(TARGET_HELLO_WORLD      OFF CACHE BOOL "" FORCE)
    set(TARGET_PERFORMANCE_TEST OFF CACHE BOOL "" FORCE)
    set(TARGET_SAMPLES          OFF CACHE BOOL "" FORCE)
    set(TARGET_VIEWER           OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        JoltPhysics
        GIT_REPOSITORY https://github.com/jrouwe/JoltPhysics.git
        GIT_TAG        v5.2.0
        SOURCE_SUBDIR  Build
    )
    FetchContent_MakeAvailable(JoltPhysics)
    if(NOT TARGET Jolt::Jolt)
        add_library(Jolt::Jolt ALIAS Jolt)
    endif()
endif()

# ---- Your sources ----
file(GLOB_RECURSE RENDER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/RENDER/*.cpp"
    "${CMAKE_SOURCE_DIR}/Libs/*.cpp"
)
file(GLOB_RECURSE PHYSICS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/Physics/*.cpp"
)

# Exclude third-party header-only/source trees if present under Libs/ or RENDER/
list(FILTER RENDER_SOURCES EXCLUDE REGEX ".*/(glm|stb|glad|KHR)/.*")

message(STATUS "RENDER sources: ${RENDER_SOURCES}")
message(STATUS "Physics sources: ${PHYSICS_SOURCES}")

add_executable(app
    "${CMAKE_SOURCE_DIR}/main.cpp"
    ${RENDER_SOURCES}
    ${PHYSICS_SOURCES}
)

target_include_directories(app PRIVATE
    "${CMAKE_SOURCE_DIR}"
    "${CMAKE_SOURCE_DIR}/RENDER"
    "${CMAKE_SOURCE_DIR}/Physics"
    "${CMAKE_SOURCE_DIR}/Libs"
)

target_link_libraries(app PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
    Jolt::Jolt
)

if(glm_FOUND)
    target_link_libraries(app PRIVATE glm::glm)
else()
    message(STATUS "glm package not found, using local include path if present")
endif()