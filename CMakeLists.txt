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
find_package(glm CONFIG QUIET)   # optional: skipped if glm is vendored inside Libs/

# ---- Your sources ----
# Collect every .cpp directly inside Libs/ (Render.cpp, Camera.cpp, ...).
# CONFIGURE_DEPENDS makes CMake re-check the folder on every build,
# so newly added files are picked up automatically.
file(GLOB LIB_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/Libs/*.cpp)

# Print what was found so you can verify it in the configure output
message(STATUS "Libs sources: ${LIB_SOURCES}")

add_executable(app
    main.cpp
    ${LIB_SOURCES}
)

# Project root makes  #include "Libs/Render.h"  work.
# Libs/ makes  #include <glm/glm.hpp>  work if glm lives in Libs/glm.
target_include_directories(app PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/Libs
)

target_link_libraries(app PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
)

if(glm_FOUND)
    target_link_libraries(app PRIVATE glm::glm)
else()
    message(STATUS "glm package not found, assuming it is inside Libs/")
endif()