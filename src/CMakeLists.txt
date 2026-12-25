# -----------------------------------------------------------------------------------------
#   author          : Kutay Coskuner
#   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
#   last update     : 2026-12-25
#   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
#                     Check outputs before relying on them.
# -----------------------------------------------------------------------------------------
# src/CMakeLists.txt -- the window-free core library and the posture-reminder application.

# Separate from the app so the tests can link it without any window code.
add_library(posture_core STATIC
    core/autostart.cpp
    core/autostart.h
    core/placement.cpp
    core/placement.h
    core/settings.cpp
    core/settings.h)
target_include_directories(posture_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(posture_core
    PUBLIC Qt6::Gui
    PRIVATE posture_warnings)

qt_add_executable(posture-reminder
    main.cpp
    ui/overlay.cpp
    ui/overlay.h
    ui/settings_window.cpp
    ui/settings_window.h
    ui/tray_app.cpp
    ui/tray_app.h)
qt_add_resources(posture-reminder "assets"
    PREFIX "/"
    BASE ${PROJECT_SOURCE_DIR}/resources
    FILES ${PROJECT_SOURCE_DIR}/resources/icons/app.png)
target_compile_definitions(posture-reminder PRIVATE POSTURE_VERSION="${PROJECT_VERSION}")
target_link_libraries(posture-reminder PRIVATE posture_core Qt6::Widgets posture_warnings)
set_target_properties(posture-reminder PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON)

if(WIN32)
    # The .exe icon and version block; the template gets the version from project().
    enable_language(RC)
    configure_file(posture-reminder.rc.in ${CMAKE_CURRENT_BINARY_DIR}/posture-reminder.rc @ONLY)
    target_sources(posture-reminder PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/posture-reminder.rc)
endif()

if(APPLE)
    # The bundle icon, made from app.png at build time with the Mac's own sips and iconutil,
    # so no .icns is kept in the repository. app.png is 256 px, hence no 256@2x / 512.
    set(APP_PNG ${PROJECT_SOURCE_DIR}/resources/icons/app.png)
    set(ICONSET ${CMAKE_CURRENT_BINARY_DIR}/posture-reminder.iconset)
    set(ICNS ${CMAKE_CURRENT_BINARY_DIR}/posture-reminder.icns)
    set(ICON_COMMANDS)
    foreach(size 16 32 128 256)
        list(APPEND ICON_COMMANDS COMMAND sips -z ${size} ${size} ${APP_PNG}
             --out ${ICONSET}/icon_${size}x${size}.png)
    endforeach()
    foreach(size 16 32 128)
        math(EXPR double "${size} * 2")
        list(APPEND ICON_COMMANDS COMMAND sips -z ${double} ${double} ${APP_PNG}
             --out ${ICONSET}/icon_${size}x${size}@2x.png)
    endforeach()
    add_custom_command(OUTPUT ${ICNS}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${ICONSET}
        ${ICON_COMMANDS}
        COMMAND iconutil -c icns ${ICONSET} -o ${ICNS}
        DEPENDS ${APP_PNG}
        VERBATIM)
    target_sources(posture-reminder PRIVATE ${ICNS})
    set_source_files_properties(${ICNS} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    # Info.plist from packaging/macos/Info.plist.in; it reads these properties.
    set_target_properties(posture-reminder PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST ${PROJECT_SOURCE_DIR}/packaging/macos/Info.plist.in
        MACOSX_BUNDLE_ICON_FILE posture-reminder.icns
        MACOSX_BUNDLE_BUNDLE_NAME "Posture Reminder"
        MACOSX_BUNDLE_GUI_IDENTIFIER io.github.kutaycoskuner.posture-reminder
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_COPYRIGHT "Kutay Coskuner")
endif()

# Started through CMake so the app gets the preset's PATH, which holds the Qt DLLs.
add_custom_target(run COMMAND posture-reminder USES_TERMINAL)
