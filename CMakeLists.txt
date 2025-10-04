cmake_minimum_required(VERSION 3.10)

project(task5)


find_package(OpenCV REQUIRED)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/bin)

link_libraries(${OpenCV_LIBS})

add_executable(q1 src/q1.cpp)
add_executable(q2 src/q2.cpp)
add_executable(q3 src/q3.cpp)
add_executable(q4 src/q4.cpp)
add_executable(q5 src/q5.cpp)
add_executable(q6 src/q6.cpp)
add_executable(q7 src/q7.cpp)
add_executable(q8 src/q8.cpp)
add_executable(q9 src/q9.cpp)
add_executable(getNoisyImage src/getNoisyImage.cpp)
add_executable(q10 src/q10.cpp)
