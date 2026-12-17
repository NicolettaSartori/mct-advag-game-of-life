cmake_minimum_required(VERSION 3.28)
project(ConwaysGameOfLife LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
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

add_executable(ConwaysGameOfLife main.cpp src/StateIO.cpp
        src/GolSimulator.cpp
        src/GolSimulator.h
        src/GridState.h
        src/CliArgs.cpp
        src/CliArgs.hpp
        src/GolVisualizer.cpp
        src/GolVisualizer.hpp)
target_include_directories(ConwaysGameOfLife PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(ConwaysGameOfLife PRIVATE SFML::Graphics)
