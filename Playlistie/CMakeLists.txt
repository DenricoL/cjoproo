cmake_minimum_required(VERSION 3.19)
project(Playlistie LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(Playlistie
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    musica.h musica.cpp
    playlist.h playlist.cpp
    mainwindow.ui
)

qt_add_translations(
    TARGETS Playlistie
    TS_FILES Playlistie_pt_BR.ts
)

target_link_libraries(Playlistie
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Playlistie
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Playlistie
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
