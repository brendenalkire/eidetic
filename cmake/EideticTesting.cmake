# eidetic_set_test_environment(<test name>)
#
# The single place that sets a CTest test's runtime environment. Tests run on
# the offscreen Qt platform. On Windows, the Qt DLL directory is prepended to
# PATH for the test process only, so that no shell PATH edit is needed.
function(eidetic_set_test_environment test_name)
    set_tests_properties(${test_name} PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    if(WIN32)
        set_tests_properties(${test_name} PROPERTIES
            ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>"
        )
    endif()
endfunction()

# eidetic_add_qt_test(NAME <name> SOURCES <files...> LIBRARIES <targets...>)
#
# The single authoritative way to build and register a Qt Test executable:
# builds it, links Qt6::Test and the given targets, applies the project
# options, registers it with CTest, and sets its environment.
function(eidetic_add_qt_test)
    cmake_parse_arguments(PARSE_ARGV 0 arg "" "NAME" "SOURCES;LIBRARIES")
    if(NOT arg_NAME OR NOT arg_SOURCES)
        message(FATAL_ERROR "eidetic_add_qt_test requires NAME and SOURCES")
    endif()
    add_executable(${arg_NAME} ${arg_SOURCES})
    target_link_libraries(${arg_NAME} PRIVATE Qt6::Test ${arg_LIBRARIES})
    eidetic_apply_project_options(${arg_NAME})
    add_test(NAME ${arg_NAME} COMMAND ${arg_NAME})
    eidetic_set_test_environment(${arg_NAME})
endfunction()
