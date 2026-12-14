cmake_minimum_required(VERSION 3.25)
project(rejects_static_qt LANGUAGES CXX)
include(${EIDETIC_LINK_POLICY_MODULE})

# A fake static Qt Core: no installed Qt is used.
add_library(Qt6::Core STATIC IMPORTED)
set_target_properties(Qt6::Core PROPERTIES IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/stub.cpp")

add_library(eidetic_platform INTERFACE)
target_link_libraries(eidetic_platform INTERFACE Qt6::Core)

add_library(eidetic_core STATIC stub.cpp)
target_link_libraries(eidetic_core PUBLIC Qt6::Core eidetic_platform)

eidetic_assert_qt_shared(Qt6::Core)
