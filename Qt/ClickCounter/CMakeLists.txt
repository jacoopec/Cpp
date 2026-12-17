cmake_minimum_required(VERSION 3.25)
project(MyQtApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(MyQtApp
    main.cpp
    mainwindow.h
    mainwindow.cpp
    ovrBtn.h
    ovrBtn.cpp
)

target_link_libraries(MyQtApp PRIVATE Qt6::Widgets)
