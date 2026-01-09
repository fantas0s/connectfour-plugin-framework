cmake_minimum_required(VERSION 3.16)

project(connectfourplugin_predictive LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_add_plugin(connectfourplugin_predictive
  CLASS_NAME PredictivePlugin
  ../interface/connectfourplugin.h
  predictiveplugin.cpp
  predictiveplugin.h
)

target_sources(connectfourplugin_predictive
  PRIVATE
  predictive_plugin.json
)

target_link_libraries(connectfourplugin_predictive PRIVATE Qt6::Core)

set(plugin_out "${CMAKE_BINARY_DIR}/../connectfour_plugins")
set_target_properties(connectfourplugin_predictive PROPERTIES
  LIBRARY_OUTPUT_DIRECTORY "${plugin_out}"
  RUNTIME_OUTPUT_DIRECTORY "${plugin_out}"
)
