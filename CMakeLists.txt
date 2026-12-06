cmake_minimum_required(VERSION 3.25)
project(lesson_scratchpad LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_ASAN "Build with AddressSanitizer" OFF)
if(ENABLE_ASAN)
  add_compile_options(-fsanitize=address,undefined -g)
  add_link_options(-fsanitize=address,undefined)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(scratch src/main.cpp)
add_executable(echo_server src/echo_server.cpp)
