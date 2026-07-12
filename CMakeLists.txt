cmake_minimum_required(VERSION 3.20)
project(Eco LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

if (MSVC)
    set(ENV{VSLANG} "1033")
    set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE "${CMAKE_COMMAND} -E env VSLANG=1033")
    set_property(GLOBAL PROPERTY RULE_LAUNCH_LINK "${CMAKE_COMMAND} -E env VSLANG=1033")
endif ()

# ====================== Platform detection ======================
# Check Emscripten before WIN32.  When configuring from a Windows host the
# Emscripten toolchain can leave WIN32 true, which previously selected the
# native branch and produced Eco.js/Eco.wasm instead of index.html.
if (EMSCRIPTEN OR CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
    set(PLATFORM_WEB ON)
    message(STATUS "=== Building for WebAssembly (Emscripten) ===")
elseif (WIN32 OR CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(PLATFORM_WINDOWS ON)
    message(STATUS "=== Building for Windows (native or cross) ===")
else ()
    set(PLATFORM_WEB OFF)
    message(STATUS "=== Building for Linux/macOS ===")

    if (MSVC)
        add_compile_options(/arch:AVX2)
    else ()
        add_compile_options(-mavx2 -msse4.2 -mpopcnt -mlzcnt)
    endif ()
endif ()

# ====================== MinGW-w64 FULLY STATIC linking ======================
if (CMAKE_CROSSCOMPILING AND CMAKE_SYSTEM_NAME STREQUAL "Windows")
    message(STATUS "=== Applying aggressive static linking for MinGW-w64 ===")

    # Core static flags
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++ -Wl,-Bstatic -lwinpthread -lpthread -Wl,-Bdynamic")
    # set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -Wl,-Bstatic -lpthread -Wl,-Bdynamic")

    # # Force static winpthreads (this is the key one that often stays dynamic)
    # set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic")


    # Optional: even stronger (pulls in everything possible statically)
    # set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--whole-archive -lpthread -Wl,--no-whole-archive")

    add_compile_options(-Wno-error=stringop-overflow)
endif ()

# =============================================
# Fetch dependencies
# =============================================

# Raylib
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG "6.0"
        GIT_SHALLOW TRUE
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
if (PLATFORM_WEB)
    set(PLATFORM "Web" CACHE STRING "" FORCE)
endif ()

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(raylib)

# =============================================
# Your executable
# =============================================
file(GLOB_RECURSE PROJECT_COMMON_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_SOURCE_DIR}/src/*.h"
        "${CMAKE_SOURCE_DIR}/src/*.hpp"
)

list(FILTER PROJECT_COMMON_SOURCES EXCLUDE REGEX "[/\\]src[/\\]Test[/\\]")
list(REMOVE_ITEM PROJECT_COMMON_SOURCES
        "${CMAKE_SOURCE_DIR}/src/main.cpp"
)

file(GLOB_RECURSE PROJECT_TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/src/Test/*.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/*.h"
        "${CMAKE_SOURCE_DIR}/src/Test/*.hpp"
)

# The current map implementation is shared by the game and the test entry,
# even though these files still live under src/Test.
list(APPEND PROJECT_COMMON_SOURCES
        "${CMAKE_SOURCE_DIR}/src/Test/map.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/map.h"
        "${CMAKE_SOURCE_DIR}/src/Test/tile.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/tile.hpp"
        "${CMAKE_SOURCE_DIR}/src/Test/TileType.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/TileType.h"
)
list(REMOVE_ITEM PROJECT_TEST_SOURCES
        "${CMAKE_SOURCE_DIR}/src/Test/Test.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/map.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/map.h"
        "${CMAKE_SOURCE_DIR}/src/Test/tile.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/tile.hpp"
        "${CMAKE_SOURCE_DIR}/src/Test/TileType.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/TileType.h"
)

add_library(${PROJECT_NAME}_common STATIC ${PROJECT_COMMON_SOURCES})
target_link_libraries(${PROJECT_NAME}_common PUBLIC raylib)
target_include_directories(${PROJECT_NAME}_common PUBLIC "${CMAKE_SOURCE_DIR}/src")

add_executable(${PROJECT_NAME} "${CMAKE_SOURCE_DIR}/src/main.cpp")

add_executable(${PROJECT_NAME}_test
        "${CMAKE_SOURCE_DIR}/src/Test/Test.cpp"
        ${PROJECT_TEST_SOURCES}
)

target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/utf-8>
)

target_compile_options(${PROJECT_NAME}_test PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/utf-8>
)

source_group(TREE "${CMAKE_SOURCE_DIR}/src" PREFIX "src" FILES
        ${PROJECT_COMMON_SOURCES}
        ${PROJECT_TEST_SOURCES}
        "${CMAKE_SOURCE_DIR}/src/main.cpp"
        "${CMAKE_SOURCE_DIR}/src/Test/Test.cpp"
)


# # 1. Collect all .cpp files in src/ and its subdirectories
# file(GLOB_LIST_CPP "src/*.cpp" "src/lib/*.cpp" "src/extra/*.cpp")

# # 2. Collect the specific .c file (miniaudio)
# file(GLOB_LIST_C "src/extra/miniaudio.c")

# # 3. Create the executable using the variables
# add_executable(${PROJECT_NAME} 
#     ${GLOB_LIST_CPP} 
#     ${GLOB_LIST_C}
# )


target_link_libraries(${PROJECT_NAME} PRIVATE
        ${PROJECT_NAME}_common
)

target_link_libraries(${PROJECT_NAME}_test PRIVATE
        ${PROJECT_NAME}_common
)


# Force output into the build folder
set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}"
)

set_target_properties(${PROJECT_NAME}_test PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}"
)

# =============================================
# Platform-specific settings
# =============================================
if (PLATFORM_WEB)
    target_compile_definitions(${PROJECT_NAME} PRIVATE PLATFORM_WEB)
    target_compile_definitions(${PROJECT_NAME}_test PRIVATE PLATFORM_WEB)
    set_target_properties(${PROJECT_NAME} PROPERTIES
            OUTPUT_NAME "index"
            SUFFIX ".html"
    )
    set_target_properties(${PROJECT_NAME}_test PROPERTIES
            OUTPUT_NAME "test"
            SUFFIX ".html"
    )

    target_link_options(${PROJECT_NAME} PRIVATE
            -sUSE_GLFW=3
            -sASSERTIONS=1
            -sWASM=1
            -sASYNCIFY
            # WebGL texImage2D rejects views backed by a resizable ArrayBuffer
            # in some browsers. Keep the heap fixed; 256 MB is reserved below.
            -sALLOW_MEMORY_GROWTH=0
            -sINITIAL_MEMORY=256MB
            -sTOTAL_STACK=64MB
            -sNO_EXIT_RUNTIME=1
            --shell-file ${CMAKE_SOURCE_DIR}/shell.html
            -sEXPORT_NAME="Module"
            --preload-file ${CMAKE_SOURCE_DIR}/resources@/resources
    )
    target_link_options(${PROJECT_NAME}_test PRIVATE
            -sUSE_GLFW=3
            -sASSERTIONS=1
            -sWASM=1
            -sASYNCIFY
            -sALLOW_MEMORY_GROWTH=0
            -sINITIAL_MEMORY=256MB
            -sTOTAL_STACK=64MB
            -sNO_EXIT_RUNTIME=1
            --shell-file ${CMAKE_SOURCE_DIR}/shell.html
            -sEXPORT_NAME="Module"
            --preload-file ${CMAKE_SOURCE_DIR}/resources@/resources
    )

else () # Native desktop
    if (APPLE)
        target_link_libraries(${PROJECT_NAME} PRIVATE "-framework IOKit -framework Cocoa -framework OpenGL")
        target_link_libraries(${PROJECT_NAME}_test PRIVATE "-framework IOKit -framework Cocoa -framework OpenGL")
    elseif (UNIX AND NOT WIN32) # Linux
        target_link_libraries(${PROJECT_NAME} PRIVATE m pthread dl)
        target_link_libraries(${PROJECT_NAME}_test PRIVATE m pthread dl)
    elseif (WIN32 OR CMAKE_SYSTEM_NAME STREQUAL "Windows")
        if (CMAKE_CROSSCOMPILING AND CMAKE_SYSTEM_NAME STREQUAL "Windows")
            set(CMAKE_EXE_LINKER_FLAGS
                    "-static -static-libgcc -static-libstdc++"
            )
        endif ()

        target_link_libraries(${PROJECT_NAME} PRIVATE
                opengl32
                gdi32
                winmm
        )
        target_link_libraries(${PROJECT_NAME}_test PRIVATE
                opengl32
                gdi32
                winmm
        )
    endif ()
endif ()

# Resource copying
add_custom_target(copy_resources ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/resources"
        COMMENT "Copying resources to build directory..."
)

# Force your main app to wait for this task
add_dependencies(${PROJECT_NAME} copy_resources)
add_dependencies(${PROJECT_NAME}_test copy_resources)

# ====================== Post-Fetch fixes for MinGW ======================
if (CMAKE_CROSSCOMPILING AND CMAKE_SYSTEM_NAME STREQUAL "Windows")
    # Raylib warnings
    if (TARGET raylib)
        target_compile_options(raylib PRIVATE -Wno-stringop-overflow -Wno-stringop-overread)
    endif ()

    # Recast fixes (in case you uncomment it later)
    foreach (tgt Recast Detour DetourTileCache)
        if (TARGET ${tgt})
            set_target_properties(${tgt} PROPERTIES
                    CXX_STANDARD 11
                    CXX_STANDARD_REQUIRED ON
            )
            target_compile_definitions(${tgt} PRIVATE __STDC_LIMIT_MACROS)
            target_compile_options(${tgt} PRIVATE -Wno-stringop-overflow)
        endif ()
    endforeach ()
endif ()
