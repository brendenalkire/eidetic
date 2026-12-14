cmake_minimum_required(VERSION 3.25)

project(Eidetic VERSION 0.1.0 LANGUAGES CXX)

# ON configures only eidetic_core, eidetic_platform, eidetic_platform_fake,
# the core tests, the platform tests, and the CMake link-policy self-tests
# (the macos-core preset, CI gate G6).
option(EIDETIC_CORE_ONLY "Configure only the core library and its tests" OFF)

set(EIDETIC_QT_COMPONENTS Core Gui Sql Test)
if(NOT EIDETIC_CORE_ONLY)
    list(APPEND EIDETIC_QT_COMPONENTS Widgets)
endif()
find_package(Qt6 6.12 REQUIRED COMPONENTS ${EIDETIC_QT_COMPONENTS})
list(TRANSFORM EIDETIC_QT_COMPONENTS PREPEND "Qt6::" OUTPUT_VARIABLE EIDETIC_QT_TARGETS)

qt_standard_project_setup(REQUIRES 6.12)
enable_testing()

include(cmake/EideticCompileOptions.cmake)
include(cmake/EideticTesting.cmake)
include(cmake/EideticLinkPolicy.cmake)

add_subdirectory(src)
add_subdirectory(tests)

eidetic_assert_core_link_set(eidetic_core)
eidetic_assert_qt_shared(${EIDETIC_QT_TARGETS})
