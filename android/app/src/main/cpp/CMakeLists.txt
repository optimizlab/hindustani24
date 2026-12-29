cmake_minimum_required(VERSION 3.20)
project(hindustani24_android_cpp LANGUAGES CXX)

# Build the modular C++20 native engines + unified libh24_ffi.so
set(H24_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../../../../native" h24_native_build)
