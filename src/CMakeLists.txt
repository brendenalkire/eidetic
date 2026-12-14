add_subdirectory(core)
add_subdirectory(platform)
add_subdirectory(platform/fake)

if(WIN32 AND NOT EIDETIC_CORE_ONLY)
    add_subdirectory(platform/win)

    # Placeholder until Tranche 7 adds the composition root in src/app/.
    qt_add_executable(eidetic WIN32 main.cpp)
    target_link_libraries(eidetic PRIVATE Qt6::Widgets eidetic_core)
    eidetic_apply_project_options(eidetic)

    add_test(NAME eidetic_placeholder_exits_zero COMMAND eidetic --capture --hidden)
    set_tests_properties(eidetic_placeholder_exits_zero PROPERTIES TIMEOUT 10)
    eidetic_set_test_environment(eidetic_placeholder_exits_zero)
endif()
