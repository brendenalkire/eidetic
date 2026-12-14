add_library(eidetic_core STATIC
    Annotation.cpp
    Annotation.h
    BuildVersion.cpp
    BuildVersion.h
    CaptureId.cpp
    CaptureId.h
    CaptureMode.h
    CaptureRecord.h
    DataLocation.cpp
    DataLocation.h
    DataRoot.cpp
    DataRoot.h
    HotkeyBinding.cpp
    HotkeyBinding.h
    Origin.h
    Settings.cpp
    Settings.h
    Shape.h
    SidecarCodec.cpp
    SidecarCodec.h
    UtcTimestamp.cpp
    UtcTimestamp.h
)
target_include_directories(eidetic_core PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(eidetic_core PUBLIC Qt6::Core Qt6::Gui Qt6::Sql)
eidetic_apply_project_options(eidetic_core)

set_property(SOURCE BuildVersion.cpp APPEND PROPERTY
    COMPILE_DEFINITIONS "EIDETIC_PROJECT_VERSION=\"${PROJECT_VERSION}\""
)
