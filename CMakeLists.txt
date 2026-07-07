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
        src/Scripts/main.cpp
        src/Scripts/tools.h
        src/Scripts/hexTile.h
        src/Scripts/hexTile.cpp
        src/Scripts/hexMap.h
        src/Scripts/hexMap.cpp
)

target_compile_features(Eco PRIVATE cxx_std_23)

if(MSVC AND NOT EMSCRIPTEN)
    target_compile_options(Eco PRIVATE /utf-8)
endif()

target_link_libraries(Eco PRIVATE raylib)

if(EMSCRIPTEN)
    set(WEB_SHELL_FILE ${CMAKE_SOURCE_DIR}/src/Eco.html)

    set(CMAKE_EXECUTABLE_SUFFIX ".html")

    target_link_options(Eco PRIVATE
            "--shell-file=${WEB_SHELL_FILE}"
    )

    set_property(TARGET Eco APPEND PROPERTY LINK_DEPENDS ${WEB_SHELL_FILE})
endif()