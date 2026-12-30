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

add_library(calculator STATIC src/calculator.cpp src/calculator.h)
target_include_directories(calculator PUBLIC src)
target_link_libraries(qt_calculator PRIVATE Qt6::Widgets calculator)

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 REQUIRED COMPONENTS Test)
    qt_add_executable(window_test tests/window_test.cpp
        src/mainwindow.cpp src/mainwindow.h src/mainwindow.ui)
    target_link_libraries(window_test PRIVATE Qt6::Widgets Qt6::Test calculator)
    add_test(NAME window_test COMMAND window_test -platform offscreen)
    add_executable(calculator_test tests/calculator_test.cpp)
    target_link_libraries(calculator_test PRIVATE calculator)
    add_test(NAME calculator_test COMMAND calculator_test)
endif()
