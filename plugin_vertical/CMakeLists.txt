cmake_minimum_required(VERSION 3.16)

project(connectfourplugin_vertical LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_add_plugin(connectfourplugin_vertical
  CLASS_NAME VerticalCheckPlugin
  ../interface/connectfourplugin.h
  verticalcheckplugin.cpp
  verticalcheckplugin.h
)

target_sources(connectfourplugin_vertical
  PRIVATE
  vertical_plugin.json
)

target_link_libraries(connectfourplugin_vertical PRIVATE Qt6::Core)

set(plugin_out "${CMAKE_BINARY_DIR}/../connectfour_plugins")
set_target_properties(connectfourplugin_vertical PROPERTIES
  LIBRARY_OUTPUT_DIRECTORY "${plugin_out}"
  RUNTIME_OUTPUT_DIRECTORY "${plugin_out}"
)
