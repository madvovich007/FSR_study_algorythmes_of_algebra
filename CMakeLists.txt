cmake_minimum_required(VERSION 3.28)
project(MyGame)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(SFML_demo SFML.cpp)
target_link_libraries(SFML_demo PRIVATE SFML::Graphics SFML::Audio)