cmake_minimum_required(VERSION 3.16)

project(SignalSlotExample LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

# set(OpenCV_DIR "C:/OpenCV/build")

find_package(Qt6 REQUIRED COMPONENTS Widgets )



add_executable(SignalSlotExample main.cpp )

target_include_directories(SignalSlotExample PRIVATE
    "C:/OpenCV/include"
)

target_link_libraries(SignalSlotExample PRIVATE
    Qt6::Widgets
    "${CMAKE_CURRENT_SOURCE_DIR}/libopencv_core4150.dll.a"
    "${CMAKE_CURRENT_SOURCE_DIR}/libopencv_imgproc4150.dll.a"
    "${CMAKE_CURRENT_SOURCE_DIR}/libopencv_imgcodecs4150.dll.a"
)

