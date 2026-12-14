# Header-only target for the platform interfaces declared in src/platform/.
# It holds no header in Tranche 1.
add_library(eidetic_platform INTERFACE)
target_include_directories(eidetic_platform INTERFACE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(eidetic_platform INTERFACE Qt6::Core Qt6::Gui)
