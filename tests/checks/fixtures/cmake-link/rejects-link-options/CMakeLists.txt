cmake_minimum_required(VERSION 3.25)
project(rejects_link_options LANGUAGES CXX)
include(${EIDETIC_LINK_POLICY_MODULE})

# Fake Qt targets: no installed Qt is used.
foreach(module IN ITEMS Core Gui Sql Widgets)
    add_library(Qt6::${module} INTERFACE IMPORTED)
endforeach()

add_library(eidetic_platform INTERFACE)
target_link_libraries(eidetic_platform INTERFACE Qt6::Core Qt6::Gui)

add_library(eidetic_core STATIC stub.cpp)
target_link_libraries(eidetic_core PUBLIC Qt6::Core Qt6::Gui Qt6::Sql eidetic_platform)
target_link_options(eidetic_core PRIVATE /DEBUG)
eidetic_assert_core_link_set(eidetic_core)
