cmake_minimum_required(VERSION 3.19)
project(UI LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)

# Модуль Qt UI. Точка входа (main) находится в ../src/main.cpp
set(CORE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/..")

add_library(UI STATIC
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

set_target_properties(UI PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
)

target_include_directories(UI PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CORE_DIR}/header"
    "${CORE_DIR}/include/json-master/single_include"
)

target_link_libraries(UI PUBLIC
    Qt::Core
    Qt::Widgets
    Qt::Network
)
