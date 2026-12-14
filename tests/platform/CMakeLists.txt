# Tests of the platform fakes in src/platform/fake/. They run in every
# configuration, including EIDETIC_CORE_ONLY (CI gate G6).
foreach(test_name IN ITEMS
        tst_FakeClipboardWatcher
        tst_FakeHotkeyService
        tst_FakeScreenGrabber
        tst_FakeShellServices
        tst_FakeWindowEnumerator)
    eidetic_add_qt_test(
        NAME ${test_name}
        SOURCES ${test_name}.cpp
        LIBRARIES eidetic_platform_fake
    )
endforeach()
