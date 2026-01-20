cmake_minimum_required(VERSION 3.21)

project(qt_calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

set(APP_SOURCES
    src/main.cpp
    src/mainwindow.h
    src/mainwindow.cpp
    src/mainwindow.ui
)

qt_add_executable(qt_calculator
    ${APP_SOURCES}
)

target_link_libraries(qt_calculator PRIVATE Qt6::Widgets)
