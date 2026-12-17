cmake_minimum_required(VERSION 3.28)
project(ConwaysGameOfLife LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# SFML 3.1.0 (for Visual Mode)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

# Google Benchmark v1.9.5
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
FetchContent_Declare(googlebenchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.9.5
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(googlebenchmark)

# Headless core library (simulation + binary state I/O, no SFML dependency)
add_library(gol_core STATIC
    src/StateIO.cpp
    src/StateIO.hpp
    src/GolSimulator.cpp
    src/GolSimulator.h
    src/GridState.h
)
target_include_directories(gol_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Main CLI + Visual executable
add_executable(ConwaysGameOfLife
    main.cpp
    src/CliArgs.cpp
    src/CliArgs.hpp
    src/GolVisualizer.cpp
    src/GolVisualizer.hpp
)
target_link_libraries(ConwaysGameOfLife PRIVATE gol_core SFML::Graphics)

# Google Benchmark executable
add_executable(ConwaysGameOfLifeBench
    benchmarks/GolBenchmark.cpp
)
target_compile_definitions(ConwaysGameOfLifeBench PRIVATE
    GOL_TESTDATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/TestData"
)
target_link_libraries(ConwaysGameOfLifeBench PRIVATE gol_core benchmark::benchmark_main)
