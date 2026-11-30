cmake_minimum_required(VERSION 3.10.0)
project(cmw_replicate VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # Recommended: uses -std=c++20 instead of compiler

add_executable(cmw_replicate main.cpp)
add_executable(data_generator data_generator.cpp)
add_executable(async_runtime async_runtime.cpp)
