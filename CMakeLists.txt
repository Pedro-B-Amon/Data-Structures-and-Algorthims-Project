cmake_minimum_required(VERSION 3.10.0)

project(DSA_Proj C CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(
    DSA_Proj_lib
    src/graph.cpp
    src/csv_loader.cpp
)
add_executable(
    DSA_Proj
    src/main.cpp
)

target_include_directories(
    DSA_Proj_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/rapidcsv/src
)

target_link_libraries(
    DSA_Proj
    PRIVATE
    DSA_Proj_lib
)
