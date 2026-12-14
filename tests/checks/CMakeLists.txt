# Configure-time self-tests for cmake/EideticLinkPolicy.cmake (PRD lock items
# L32 and L33). Each test configures one separate fixture project under
# fixtures/cmake-link/; no fixture file is part of a target of this project.
# A rejection test passes only when the configure output contains its exact
# rejection message. The accepting test passes only when configure exits 0.

set(EIDETIC_LINK_FIXTURES "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/cmake-link")

# Each fixture configures in a short directory under the top build directory.
# The fixture's compiler check embeds a manifest with the Windows Resource
# Compiler (rc.exe), which fails with error RC2136 when that path is too long.
set(EIDETIC_LINK_FIXTURE_BINARY_DIR "${PROJECT_BINARY_DIR}/lp")

function(eidetic_add_link_policy_test name fixture)
    add_test(NAME ${name}
        COMMAND ${CMAKE_COMMAND} --fresh
            -S "${EIDETIC_LINK_FIXTURES}/${fixture}"
            -B "${EIDETIC_LINK_FIXTURE_BINARY_DIR}/${fixture}"
            -G "${CMAKE_GENERATOR}"
            "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
            "-DEIDETIC_LINK_POLICY_MODULE=${PROJECT_SOURCE_DIR}/cmake/EideticLinkPolicy.cmake"
    )
    if(ARGC GREATER 2)
        set_tests_properties(${name} PROPERTIES PASS_REGULAR_EXPRESSION "${ARGV2}")
    endif()
endfunction()

eidetic_add_link_policy_test(core_link_policy_accepts_allowed_set accepts-allowed-set)
eidetic_add_link_policy_test(core_link_policy_rejects_widgets rejects-widgets
    "eidetic_core links a forbidden library: Qt6::Widgets")
eidetic_add_link_policy_test(core_link_policy_rejects_win32_library rejects-win32-library
    "eidetic_core links a forbidden library: user32")
eidetic_add_link_policy_test(core_link_policy_rejects_generator_expression rejects-generator-expression
    # [$] matches a literal dollar sign; a "$<" sequence here would be read as
    # a generator expression, because test properties support them.
    "eidetic_core links a forbidden library: [$]<[$]<BOOL:1>:Qt6::Widgets>")
eidetic_add_link_policy_test(core_link_policy_rejects_link_options rejects-link-options
    "eidetic_core sets link options")
eidetic_add_link_policy_test(core_link_policy_rejects_platform_widgets rejects-platform-widgets
    "eidetic_platform links a forbidden library: Qt6::Widgets")
# eidetic_platform is STATIC, so it can hold a PRIVATE link that its
# interface does not show; this fixture proves that LINK_LIBRARIES is read.
eidetic_add_link_policy_test(core_link_policy_rejects_platform_private_widgets
    rejects-platform-private-widgets
    "eidetic_platform links a forbidden library: Qt6::Widgets")
eidetic_add_link_policy_test(qt_link_policy_rejects_static_qt rejects-static-qt
    "Qt target Qt6::Core is STATIC_LIBRARY; Qt must be linked dynamically")
