eidetic_add_qt_test(
    NAME tst_BuildVersion
    SOURCES tst_BuildVersion.cpp
    LIBRARIES eidetic_core
)
target_compile_definitions(tst_BuildVersion PRIVATE
    "EIDETIC_TEST_EXPECTED_VERSION=\"${PROJECT_VERSION}\""
)
