add_library(eidetic_core STATIC
    BuildVersion.cpp
    BuildVersion.h
)
target_include_directories(eidetic_core PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(eidetic_core PUBLIC Qt6::Core Qt6::Gui Qt6::Sql Qt6::Widgets)
eidetic_apply_project_options(eidetic_core)

set_property(SOURCE BuildVersion.cpp APPEND PROPERTY
    COMPILE_DEFINITIONS "EIDETIC_PROJECT_VERSION=\"${PROJECT_VERSION}\""
)
