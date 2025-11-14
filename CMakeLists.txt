cmake_minimum_required(VERSION 3.19)
project(vrsCallListener LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Websockets)

qt_standard_project_setup()

qt_add_executable(vrsCallListener
    MANUAL_FINALIZATION
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    timepopup.cpp
    timepopup.h
    timepopup.ui
    resorces.qrc
)

target_link_libraries(vrsCallListener
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt6::WebSockets
)

include(GNUInstallDirs)

install(TARGETS vrsCallListener
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET vrsCallListener
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})


qt_finalize_executable(vrsCallListener)
