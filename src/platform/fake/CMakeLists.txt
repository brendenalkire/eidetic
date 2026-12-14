# Test fakes of the platform interfaces in src/platform/ (tasking decision
# K09). Tests link this library; no product target links it.
add_library(eidetic_platform_fake STATIC
    FakeClipboardWatcher.cpp
    FakeClipboardWatcher.h
    FakeHotkeyService.cpp
    FakeHotkeyService.h
    FakeScreenGrabber.cpp
    FakeScreenGrabber.h
    FakeShellServices.cpp
    FakeShellServices.h
    FakeWindowEnumerator.cpp
    FakeWindowEnumerator.h
)
target_link_libraries(eidetic_platform_fake PUBLIC eidetic_platform eidetic_core)
eidetic_apply_project_options(eidetic_platform_fake)
