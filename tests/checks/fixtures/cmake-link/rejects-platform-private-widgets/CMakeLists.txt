cmake_minimum_required(VERSION 3.25)
project(rejects_platform_private_widgets LANGUAGES CXX)
include(${EIDETIC_LINK_POLICY_MODULE})

# Fake Qt targets: no installed Qt is used.
foreach(module IN ITEMS Core Gui Sql Widgets)
    add_library(Qt6::${module} INTERFACE IMPORTED)
endforeach()

add_library(eidetic_platform STATIC stub.cpp)
target_link_libraries(eidetic_platform PUBLIC Qt6::Core Qt6::Gui PRIVATE Qt6::Widgets)

add_library(eidetic_core STATIC stub.cpp)
target_link_libraries(eidetic_core PUBLIC Qt6::Core Qt6::Gui Qt6::Sql eidetic_platform)

eidetic_assert_core_link_set(eidetic_core)
