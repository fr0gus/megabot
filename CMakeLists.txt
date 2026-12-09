cmake_minimum_required(VERSION 3.15...4.4)
project(MegaBot VERSION 0.1 DESCRIPTION "M3gaMan Clone" LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(USE_WAYLAND ON CACHE BOOL "" FORCE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


find_package(raylib CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(game Main.cpp ${SOURCES})

target_include_directories(game PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(game PRIVATE raylib nlohmann_json::nlohmann_json)
target_compile_features(game PRIVATE cxx_std_23)
