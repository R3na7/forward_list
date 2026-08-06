cmake_minimum_required(VERSION 3.20)

project(
    forward_list
    VERSION 0.1.0
    LANGUAGES CXX
)

add_library(forward_list INTERFACE)

target_include_directories(
    forward_list 
    INTERFACE
    ${CMAKE_SOURCE_DIR}/include
)

target_compile_features(
    forward_list
    INTERFACE
    cxx_std_17
)

option(FORWARD_LIST_BUILD_TESTS "Build forward_list tests" OFF)

if(FORWARD_LIST_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

option(FORWARD_LIST_BUILD_BENCHMARKS "Build forward_list benchmarks" OFF)

if (FORWARD_LIST_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
