# Configure-time link policy for Eidetic (STYLE-cpp.md "Platform confinement"
# and "CMake"; PRD lock items L32 and L33).
#
# eidetic_assert_core_link_set and eidetic_assert_qt_shared are the single
# authoritative implementations of the eidetic_core link set and of the
# dynamic-Qt rule. The root CMakeLists.txt calls both as its last lines. The
# CTest fixture tests in tests/checks/CMakeLists.txt configure the projects in
# tests/checks/fixtures/cmake-link/ and fail if either function accepts a
# forbidden link or rejects the allowed set.

# eidetic_assert_core_link_set(<target>)
#
# Fails configuration unless every entry of the target's LINK_LIBRARIES and
# INTERFACE_LINK_LIBRARIES is Qt6::Core, Qt6::Gui, Qt6::Sql, or
# eidetic_platform. $<LINK_ONLY:X> is unwrapped to X; any other generator
# expression is rejected, because it can hide a forbidden library. Fails if
# LINK_OPTIONS or INTERFACE_LINK_OPTIONS is non-empty. Also fails unless
# eidetic_platform's INTERFACE_LINK_LIBRARIES lie within Qt6::Core and
# Qt6::Gui and its INTERFACE_LINK_OPTIONS is empty, because eidetic_core
# inherits both.
function(eidetic_assert_core_link_set target)
    _eidetic_assert_link_entries(${target} "Qt6::Core;Qt6::Gui;Qt6::Sql;eidetic_platform")

    get_target_property(link_options ${target} LINK_OPTIONS)
    get_target_property(interface_link_options ${target} INTERFACE_LINK_OPTIONS)
    if(link_options OR interface_link_options)
        message(FATAL_ERROR "${target} sets link options")
    endif()

    if(TARGET eidetic_platform)
        _eidetic_assert_link_entries(eidetic_platform "Qt6::Core;Qt6::Gui")
        get_target_property(platform_link_options eidetic_platform INTERFACE_LINK_OPTIONS)
        if(platform_link_options)
            message(FATAL_ERROR "eidetic_platform sets link options")
        endif()
    endif()
endfunction()

# eidetic_assert_qt_shared(<target>...)
#
# Fails configuration for any Qt imported target whose TYPE is not
# SHARED_LIBRARY.
function(eidetic_assert_qt_shared)
    foreach(qt_target IN LISTS ARGN)
        if(NOT TARGET ${qt_target})
            message(FATAL_ERROR "Qt target ${qt_target} does not exist")
        endif()
        get_target_property(qt_type ${qt_target} TYPE)
        if(NOT qt_type STREQUAL "SHARED_LIBRARY")
            message(FATAL_ERROR "Qt target ${qt_target} is ${qt_type}; Qt must be linked dynamically")
        endif()
    endforeach()
endfunction()

function(_eidetic_assert_link_entries target allowed)
    set(entries "")
    foreach(property IN ITEMS LINK_LIBRARIES INTERFACE_LINK_LIBRARIES)
        get_target_property(values ${target} ${property})
        if(values)
            list(APPEND entries ${values})
        endif()
    endforeach()
    foreach(entry IN LISTS entries)
        if(entry MATCHES "^\\$<LINK_ONLY:([^$<>]+)>$")
            set(entry "${CMAKE_MATCH_1}")
        elseif(entry MATCHES "\\$<")
            message(FATAL_ERROR "${target} links a forbidden library: ${entry}")
        endif()
        if(NOT entry IN_LIST allowed)
            message(FATAL_ERROR "${target} links a forbidden library: ${entry}")
        endif()
    endforeach()
endfunction()
