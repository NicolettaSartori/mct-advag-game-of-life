cmake_minimum_required(VERSION 4.4)
project(ConwaysGameOfLife)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

set(CMAKE_CXX_STANDARD 26)

add_executable(ConwaysGameOfLife main.cpp)
target_link_libraries(ConwaysGameOfLife PRIVATE SFML::Graphics)
