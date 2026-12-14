cmake_minimum_required(VERSION 3.25)
project(MyQtBoostApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Boost REQUIRED)

add_executable(MyQtBoostApp main.cpp)

target_link_libraries(MyQtBoostApp PRIVATE
    Qt6::Widgets
    Boost::headers
)