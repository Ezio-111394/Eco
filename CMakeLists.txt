cmake_minimum_required(VERSION 3.25)

project(Eco)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
if(NOT TARGET raylib)
    add_subdirectory(external/raylib)
endif()

add_executable(Eco
        src/main.cpp
        src/tools.h
)

target_compile_features(Eco PRIVATE cxx_std_23)

target_link_libraries(Eco
    PRIVATE
        raylib
)