cmake_minimum_required(VERSION 3.10)
project(color_extract)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(color_extract main.cpp)

target_link_libraries(color_extract ${OpenCV_LIBS})