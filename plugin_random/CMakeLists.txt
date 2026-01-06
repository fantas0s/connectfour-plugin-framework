cmake_minimum_required(VERSION 3.16)

project(connectfourplugin_random LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_add_plugin(connectfourplugin_random
  CLASS_NAME RandomStrategyPlugin
  ../interface/connectfourplugin.h
  randomstrategyplugin.cpp
  randomstrategyplugin.h
)

target_sources(connectfourplugin_random
  PRIVATE
  random_plugin.json
)

target_link_libraries(connectfourplugin_random PRIVATE Qt6::Core)

set(plugin_out "${CMAKE_BINARY_DIR}/../connectfour_plugins")
set_target_properties(connectfourplugin_random PROPERTIES
  LIBRARY_OUTPUT_DIRECTORY "${plugin_out}"
  RUNTIME_OUTPUT_DIRECTORY "${plugin_out}"
)
