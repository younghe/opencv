cmake_minimum_required(VERSION 3.14)
project(woodcutter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(woodcutter
  src/main.cpp
  src/woodcutter.cpp
)

target_include_directories(woodcutter PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)