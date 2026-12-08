cmake_minimum_required(VERSION 3.16)
project(Mantiqueira LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Usa a raylib instalada no sistema; se nao houver, baixa automaticamente.
find_package(raylib 5.0 QUIET)
if(NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(Mantiqueira
    src/main.cpp
    src/Game.cpp
    src/Level.cpp
    src/Platform.cpp
    src/Player.cpp
)
target_link_libraries(Mantiqueira PRIVATE raylib)

if(WIN32)
    target_link_libraries(Mantiqueira PRIVATE winmm gdi32 opengl32)
endif()
