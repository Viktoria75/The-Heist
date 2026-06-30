cmake_minimum_required(VERSION 3.24)

project(raylibGame C CXX)

set(CMAKE_CXX_STANDARD 17)

#Download and build Raylib
include(FetchContent)
FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
)
FetchContent_MakeAvailable(raylib)

#Link Raylib to executables
add_executable(raylibGame main.cpp Game.cpp Item.cpp
        Enemy.cpp
        Level.cpp
        Player.cpp)
target_link_libraries(raylibGame PRIVATE raylib)