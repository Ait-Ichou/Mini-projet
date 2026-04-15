cmake_minimum_required(VERSION 3.16)

project(BunkerRun LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BUNKER_RUN_SOURCES
    src/main.cpp
    src/Game.cpp
    src/Menu.cpp
    src/Obstacle.cpp
    src/Player.cpp
    src/ResourceManager.cpp
    resources/BunkerRun.rc
)

add_executable(BunkerRun WIN32 ${BUNKER_RUN_SOURCES})

target_include_directories(BunkerRun PRIVATE include resources)

if(MSVC)
    target_compile_options(BunkerRun PRIVATE /W4 /permissive-)
else()
    target_compile_options(BunkerRun PRIVATE -Wall -Wextra -Wpedantic)
endif()
