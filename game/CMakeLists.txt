cmake_minimum_required(VERSION 3.16)

project(connectfour_game VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appconnectfour_game
    main.cpp
)

qt_add_qml_module(appconnectfour_game
    URI connectfour_game
    VERSION 1.0
    QML_FILES
        Main.qml
        Game.qml
        TableDelegate.qml
    SOURCES
        ../interface/connectfourplugin.h
        pluginscanner.h
        pluginscanner.cpp
        gamerunner.h
        gamerunner.cpp
        gametablemodel.h
        gametablemodel.cpp
        pluginhandler.h
        pluginhandler.cpp
        runthread.h
        runthread.cpp
        timeoutcallerthread.h
        timeoutcallerthread.cpp
        plugininfo.h
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appconnectfour_game PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appconnectfour_game
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appconnectfour_game
    PRIVATE Qt6::Quick
)
target_link_libraries(appconnectfour_game PRIVATE Qt6::Core)
target_link_libraries(appconnectfour_game PRIVATE Qt6::Core)
target_link_libraries(appconnectfour_game PRIVATE Qt6::Core)

include(GNUInstallDirs)
install(TARGETS appconnectfour_game
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
