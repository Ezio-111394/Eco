cmake_minimum_required(VERSION 3.20)
project(Eco LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# ====================== Platform detection ======================
if (WIN32 OR CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(PLATFORM_WINDOWS ON)
    message(STATUS "=== Building for Windows (native or cross) ===")
elseif (EMSCRIPTEN)
    set(PLATFORM_WEB ON)
    set(EMSCRIPTEN_PTHREADS_COMPILER_FLAGS "-pthread")
    set(EMSCRIPTEN_PTHREADS_LINKER_FLAGS "${EMSCRIPTEN_PTHREADS_COMPILER_FLAGS}")
    string(APPEND CMAKE_C_FLAGS " ${EMSCRIPTEN_PTHREADS_COMPILER_FLAGS}")
    string(APPEND CMAKE_CXX_FLAGS " ${EMSCRIPTEN_PTHREADS_COMPILER_FLAGS}")
    string(APPEND CMAKE_EXE_LINKER_FLAGS " ${EMSCRIPTEN_PTHREADS_LINKER_FLAGS}")
    message(STATUS "=== Building for WebAssembly (Emscripten) ===")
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
add_executable(${PROJECT_NAME}
        src/main.cpp
        src/tools.h
        src/game.h
        src/game.cpp
        src/hexMap.h
        src/hexMap.cpp
        src/hexTile.h
        src/hexTile.cpp
        src/AssetsManager.h
        src/AssetsManager.cpp
        src/Sprite/animal.h
        src/Sprite/animal.cpp
        src/Sprite/plants.h
        src/Sprite/plants.cpp
        src/Sprite/rabbit.h
        src/Sprite/rabbit.cpp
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
        raylib
)


# Force output into the build folder
set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}"
)

# =============================================
# Platform-specific settings
# =============================================
if (PLATFORM_WEB)
    target_compile_definitions(${PROJECT_NAME} PRIVATE PLATFORM_WEB)
    set_target_properties(${PROJECT_NAME} PROPERTIES
            OUTPUT_NAME "index"
            SUFFIX ".html"
    )

    target_link_options(${PROJECT_NAME} PRIVATE
            -sUSE_GLFW=3
            -sASSERTIONS=1
            -sWASM=1
            -sASYNCIFY
            -sALLOW_MEMORY_GROWTH=1
            -sINITIAL_MEMORY=256MB
            -sTOTAL_STACK=64MB
            -sPTHREAD_POOL_SIZE=5
            -sNO_EXIT_RUNTIME=1
            --shell-file ${CMAKE_SOURCE_DIR}/shell.html
            -sEXPORT_NAME="Module"
            --preload-file ${CMAKE_SOURCE_DIR}/resources@/resources
    )

else () # Native desktop
    if (APPLE)
        target_link_libraries(${PROJECT_NAME} PRIVATE "-framework IOKit -framework Cocoa -framework OpenGL")
    elseif (UNIX AND NOT WIN32) # Linux
        target_link_libraries(${PROJECT_NAME} PRIVATE m pthread dl)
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