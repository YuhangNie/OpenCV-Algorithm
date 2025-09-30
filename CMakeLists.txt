cmake_minimum_required(VERSION 3.10)

project(task5)


find_package(OpenCV REQUIRED)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/bin)

link_libraries(${OpenCV_LIBS})

add_executable(CompressIm src/CompressIm.cpp)
add_executable(q1 src/q1.cpp)
add_executable(q2 src/q2.cpp)
add_executable(q3 src/q3.cpp)
add_executable(q4 src/q4.cpp)