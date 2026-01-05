cmake_minimum_required(VERSION 3.27)
project(ImgViewerC)
find_package(SDL2 REQUIRED)

set(CMAKE_CXX_STANDARD 20)

add_executable(ImgViewerC main.cpp)

target_include_directories(ImgViewerC PRIVATE ${SDL2_INCLUDE_DIRS})
target_link_libraries(ImgViewerC PRIVATE ${SDL2_LIBRARIES})