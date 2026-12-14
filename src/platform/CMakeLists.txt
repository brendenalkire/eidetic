# Static library of the platform interfaces declared in src/platform/
# (tasking decision S04). It is STATIC because HotkeyService and
# ClipboardWatcher declare Qt signals, and AUTOMOC compiles their meta-object
# code into this library. Its link set is Qt6::Core and Qt6::Gui only
# (eidetic_assert_core_link_set in cmake/EideticLinkPolicy.cmake). It does not
# link eidetic_core: the interface sources reference no HotkeyBinding symbol.
add_library(eidetic_platform STATIC
    ClipboardWatcher.cpp
    ClipboardWatcher.h
    HotkeyService.cpp
    HotkeyService.h
    ScreenGrabber.cpp
    ScreenGrabber.h
    ShellServices.cpp
    ShellServices.h
    WindowEnumerator.cpp
    WindowEnumerator.h
)
target_include_directories(eidetic_platform PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(eidetic_platform PUBLIC Qt6::Core Qt6::Gui)
eidetic_apply_project_options(eidetic_platform)
