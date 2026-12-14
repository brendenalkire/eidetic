eidetic_add_qt_test(
    NAME tst_BuildVersion
    SOURCES tst_BuildVersion.cpp
    LIBRARIES eidetic_core
)
target_compile_definitions(tst_BuildVersion PRIVATE
    "EIDETIC_TEST_EXPECTED_VERSION=\"${PROJECT_VERSION}\""
)

eidetic_add_qt_test(
    NAME tst_CaptureId
    SOURCES tst_CaptureId.cpp
    LIBRARIES eidetic_core
)

eidetic_add_qt_test(
    NAME tst_UtcTimestamp
    SOURCES tst_UtcTimestamp.cpp
    LIBRARIES eidetic_core
)

eidetic_add_qt_test(
    NAME tst_HotkeyBinding
    SOURCES tst_HotkeyBinding.cpp
    LIBRARIES eidetic_core
)

eidetic_add_qt_test(
    NAME tst_DataLocation
    SOURCES tst_DataLocation.cpp
    LIBRARIES eidetic_core
)

eidetic_add_qt_test(
    NAME tst_Settings
    SOURCES tst_Settings.cpp
    LIBRARIES eidetic_core
)

eidetic_add_qt_test(
    NAME tst_Annotation
    SOURCES tst_Annotation.cpp
    LIBRARIES eidetic_core
)

eidetic_add_qt_test(
    NAME tst_SidecarCodec
    SOURCES tst_SidecarCodec.cpp
    LIBRARIES eidetic_core
)
target_compile_definitions(tst_SidecarCodec PRIVATE
    "EIDETIC_TEST_SIDECAR_FIXTURES_DIR=\"${PROJECT_SOURCE_DIR}/tests/fixtures/sidecars\""
)
