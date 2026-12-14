# Target for the Win32 implementations in src/platform/win/. It is INTERFACE
# because it holds no C++ file yet, and CMake rejects a STATIC library without
# sources. The first tranche that adds a C++ file here converts it to STATIC.
add_library(eidetic_platform_win INTERFACE)
target_link_libraries(eidetic_platform_win INTERFACE eidetic_platform)
