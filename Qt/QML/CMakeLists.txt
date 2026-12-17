cmake_minimum_required(VERSION 3.16)

project(QMLExample LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup()

qt_add_executable(appQMLExample
    main.cpp
)

qt_add_qml_module(appQMLExample
    URI QMLExample
    VERSION 1.0
    QML_FILES
        Main.qml
)

target_link_libraries(appQMLExample
    PRIVATE Qt6::Quick
)