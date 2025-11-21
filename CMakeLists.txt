cmake_minimum_required(VERSION 3.19)
project(vrsCallListener LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Websockets)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(vrsCallListener
    MANUAL_FINALIZATION
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    callPopup.cpp
    callPopup.h
    callPopup.ui

    resorces.qrc
    vrswebsocketclient.h vrswebsocketclient.cpp

)

target_link_libraries(vrsCallListener
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt6::WebSockets
)
target_link_libraries(vrsCallListener PRIVATE Qt6::Core)

include(GNUInstallDirs)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set_target_properties(vrsCallListener PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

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
