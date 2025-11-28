cmake_minimum_required(VERSION 3.19)
project(hyprgesture
    DESCRIPTION "Hyprland gesture plugin with right-click drag detection"
    VERSION 1.0.0
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Plugin needs to be compiled with -fPIC for shared library
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Find required packages
find_package(PkgConfig REQUIRED)
find_package(OpenGL REQUIRED)
pkg_check_modules(deps REQUIRED IMPORTED_TARGET
    hyprland
    hyprutils
    hyprlang
    pixman-1
    libdrm
)

# Add plugin as shared library
add_library(hyprgesture SHARED
    src/plugin.cpp
    src/GestureOverlay.cpp
    src/GestureManager.cpp
    src/GestureRenderer.cpp
    src/pattern/PatternConstructor.cpp
    src/pattern/SimilarityMatcher.cpp
)

# Add include directories
target_include_directories(hyprgesture PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

# Link libraries
target_link_libraries(hyprgesture PRIVATE
    PkgConfig::deps
    OpenGL::GL
)

# Set plugin output name
set_target_properties(hyprgesture PROPERTIES
    PREFIX ""
    SUFFIX ".so"
)
