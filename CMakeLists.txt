cmake_minimum_required(VERSION 3.15...4.4)
project(MegaBot VERSION 0.1 DESCRIPTION "M3gaMan Clone" LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(USE_WAYLAND ON CACHE BOOL "" FORCE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib REQUIRED)

add_executable(game
    src/game.cpp
    src/Entities/GameActor.cpp
)

target_include_directories(game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(game PRIVATE raylib)
target_compile_features(game PRIVATE cxx_std_23)
