# -----------------------------------------------------------------------------------------
#   author          : Kutay Coskuner
#   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
#   last update     : 2026-12-25
#   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
#                     Check outputs before relying on them.
# -----------------------------------------------------------------------------------------
# CMakeLists.txt -- top-level build of posture-reminder, a tray app that flashes a text.
#
# Requires: CMake 3.21+, a C++20 compiler, Qt 6.5+ (Widgets, Test) built for that compiler.
# CMake finds Qt through CMAKE_PREFIX_PATH; on Windows CMakeUserPresets.json sets it (see
# CMakeUserPresets.json.example and docs/building.md).

cmake_minimum_required(VERSION 3.21)

project(posture-reminder
    VERSION 0.11.1
    DESCRIPTION "Posture reminder"
    HOMEPAGE_URL "https://github.com/kutaycoskuner/posture-reminder"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)  # defines BUILD_TESTING (ON by default)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

# Linked by every target, so the warning level is set in one place.
add_library(posture_warnings INTERFACE)
if(MSVC)
    target_compile_options(posture_warnings INTERFACE /W4 /permissive-)
else()
    target_compile_options(posture_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

add_subdirectory(src)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
