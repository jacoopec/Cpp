cmake_minimum_required(VERSION 3.16)

project(MultithreadApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MultithreadApp
    main.cpp
    mainwindow.h
    mainwindow.cpp
    worker.h
    worker.cpp
)

target_link_libraries(MultithreadApp
    PRIVATE Qt6::Widgets
)