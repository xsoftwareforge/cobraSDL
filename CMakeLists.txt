cmake_minimum_required(VERSION 3.16)
project(cobraSDL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(COBRA_SDL_VERSION "2" CACHE STRING "Select SDL major version (2 or 3)")
set_property(CACHE COBRA_SDL_VERSION PROPERTY STRINGS 2 3)
option(COBRA_USE_BUNDLED_SDL3 "Use the bundled cobraSDL/SDL source tree when building with SDL3" ON)



# Ensure the property is set unconditionally so ccmake knows the options
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "RelWithDebInfo" "MinSizeRel")

# Use a specific variable to detect if it was already set by the user or previous cache
if (NOT CMAKE_BUILD_TYPE)
    # Set the default value to Debug.
    # The 'FORCE' keyword ensures the value is immediately applied and visible in ccmake
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type (Debug/Release/RelWithDebInfo/MinSizeRel)" FORCE)
endif()

# if (NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
#     set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type (Debug/Release/...)" FORCE)
# endif()
#
# if (MAKE_BUILD_TYPE)
# 	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release)
# endif()

set(ENGINE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/engine/cobraSDL")
set(DEMO_DIR "${CMAKE_CURRENT_SOURCE_DIR}/FishTankDemo")
set(TTT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/TickTacToe")

set(ENGINE_SOURCES
    ${ENGINE_DIR}/cobraMain.cpp
    ${ENGINE_DIR}/cobraScreen.cpp
    ${ENGINE_DIR}/cobraTexture.cpp
    ${ENGINE_DIR}/errorlog.cpp
    ${ENGINE_DIR}/cobraRenderObject.cpp
    ${ENGINE_DIR}/cobraBitmapFont.cpp
    ${ENGINE_DIR}/cobraAudioStream.cpp
    ${ENGINE_DIR}/cobraQuadtree.cpp
)

set(SDL_TARGET "")
set(SDL_INCLUDE_DIRS "")
set(SDL_LIBRARIES "")

if (COBRA_SDL_VERSION STREQUAL "3")
    set(SDL_BUNDLED_DIR "${CMAKE_CURRENT_SOURCE_DIR}/SDL")
    if (COBRA_USE_BUNDLED_SDL3 AND EXISTS "${SDL_BUNDLED_DIR}/CMakeLists.txt")
        # Keep bundled SDL build lean.
        set(SDL_TEST OFF CACHE BOOL "" FORCE)
        set(SDL_TESTS OFF CACHE BOOL "" FORCE)
        add_subdirectory(${SDL_BUNDLED_DIR} EXCLUDE_FROM_ALL)
        set(SDL_TARGET SDL3::SDL3)
    else()
        find_package(SDL3 QUIET CONFIG)
        if (SDL3_FOUND)
            set(SDL_TARGET SDL3::SDL3)
        else()
            find_package(PkgConfig REQUIRED)
            pkg_check_modules(SDL3 REQUIRED sdl3)
            set(SDL_INCLUDE_DIRS ${SDL3_INCLUDE_DIRS})
            set(SDL_LIBRARIES ${SDL3_LIBRARIES})
        endif()
    endif()
    set(COBRA_SDL_DEFINE COBRA_SDL3)
else()
    list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/external/SDL2/cmake")
    find_package(SDL2 QUIET CONFIG)
    if (SDL2_FOUND)
        set(SDL_TARGET SDL2::SDL2)
    else()
        find_package(PkgConfig)
        if (PkgConfig_FOUND)
            pkg_check_modules(SDL2 sdl2)
        endif()

        if (SDL2_FOUND)
            set(SDL_INCLUDE_DIRS ${SDL2_INCLUDE_DIRS})
            set(SDL_LIBRARIES ${SDL2_LIBRARIES})
        else()
             # Fallback to bundled SDL2 if package not found
            message(STATUS "SDL2 package not found, falling back to bundled headers/libs")
            set(SDL_INCLUDE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/external/SDL2/include")
            
            if (CMAKE_SIZEOF_VOID_P EQUAL 8)
                set(SDL_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/SDL2/lib/x64")
            else()
                set(SDL_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/SDL2/lib/x86")
            endif()
            
            set(SDL_LIBRARIES 
                "${SDL_LIB_DIR}/SDL2.lib"
                "${SDL_LIB_DIR}/SDL2main.lib"
            )
        endif()
    endif()
    set(COBRA_SDL_DEFINE COBRA_SDL2)
endif()

find_package(OpenGL REQUIRED)
set(OPENGL_TARGETS "")
if (TARGET OpenGL::GL)
    list(APPEND OPENGL_TARGETS OpenGL::GL)
endif()



set(GLEW_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/external/glew")
find_package(GLEW REQUIRED)
set(GLEW_TARGETS "")
if (TARGET OpenGL::GL)
    list(APPEND GLEW_TARGETS GLEW::GLEW)
endif()



add_library(cobraSDL_engine STATIC ${ENGINE_SOURCES})
target_include_directories(cobraSDL_engine
    PUBLIC
        ${ENGINE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/engine
        ${SDL_INCLUDE_DIRS}
)
if (SDL_TARGET)
    target_link_libraries(cobraSDL_engine PUBLIC ${SDL_TARGET})
else()
    target_link_libraries(cobraSDL_engine PUBLIC ${SDL_LIBRARIES})
endif()
if (OPENGL_TARGETS)
    target_link_libraries(cobraSDL_engine PUBLIC ${OPENGL_TARGETS})
endif()
if (GLEW_TARGETS)
    target_link_libraries(cobraSDL_engine PUBLIC ${GLEW_TARGETS})
endif()

target_compile_definitions(cobraSDL_engine PUBLIC ${COBRA_SDL_DEFINE})

target_compile_definitions(cobraSDL_engine PUBLIC $<$<CONFIG:Debug>:COBRA_DEBUG>)

# option(BUILD_FISHTANK_DEMO "Build the FishTank demo game" ON)
# if (BUILD_FISHTANK_DEMO)
#     set(DEMO_SOURCES
#         ${DEMO_DIR}/src/main.cpp
#     )
#     add_executable(FishTankDemo ${DEMO_SOURCES})
#     target_include_directories(FishTankDemo PRIVATE ${DEMO_DIR})
#     target_link_libraries(FishTankDemo PRIVATE cobraSDL_engine)
#     set_target_properties(FishTankDemo PROPERTIES
#         RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${DEMO_DIR}/bin"
#         RUNTIME_OUTPUT_DIRECTORY_RELEASE "${DEMO_DIR}/bin"
#         RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${DEMO_DIR}/bin"
#         RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${DEMO_DIR}/bin"
#         OUTPUT_NAME_DEBUG   "FishTankDemo_${CMAKE_BUILD_TYPE}_SDL${COBRA_SDL_VERSION}.x86_64"
#         OUTPUT_NAME_RELEASE "FishTankDemo_${CMAKE_BUILD_TYPE}_SDL${COBRA_SDL_VERSION}.x86_64"
#         OUTPUT_NAME_RELWITHDEBINFO "FishTankDemo_${CMAKE_BUILD_TYPE}_SDL${COBRA_SDL_VERSION}.x86_64"
#         OUTPUT_NAME_MINSIZEREL "FishTankDemo_${CMAKE_BUILD_TYPE}_SDL${COBRA_SDL_VERSION}.x86_64"
#         ARCHIVE_OUTPUT_DIRECTORY "${DEMO_DIR}"
#         LIBRARY_OUTPUT_DIRECTORY "${DEMO_DIR}"
#     )
# endif()
option(BUILD_FISHTANK_DEMO "Build the FishTank demo game" ON)
if (BUILD_FISHTANK_DEMO)
    set(DEMO_SOURCES
        ${DEMO_DIR}/src/main.cpp
    )
    add_executable(FishTankDemo ${DEMO_SOURCES})
    target_include_directories(FishTankDemo PRIVATE ${DEMO_DIR})
    target_link_libraries(FishTankDemo PRIVATE cobraSDL_engine)

    set_target_properties(FishTankDemo PROPERTIES
        # Generic Output Directory for all configs
        # Use "bin" subdirectory
        RUNTIME_OUTPUT_DIRECTORY   "${DEMO_DIR}/bin"
        ARCHIVE_OUTPUT_DIRECTORY "${DEMO_DIR}"
        LIBRARY_OUTPUT_DIRECTORY "${DEMO_DIR}"

        # Use static name and generator expression for config
        # This resolves to "FishTankDemo_Debug_SDL2.x86_64" etc.
        OUTPUT_NAME "FishTankDemo_$<CONFIG>_SDL${COBRA_SDL_VERSION}.x86_64"
    )
endif()

# ... TTT_DIR definitions ...

option(BUILD_TICTACTOE_DEMO "Build the TicTacToe demo game" ON)
if (BUILD_TICTACTOE_DEMO)
    set(TTT_SOURCES
        ${TTT_DIR}/src/main.cpp
    )
    add_executable(TicTacToeDemo ${TTT_SOURCES})
    target_include_directories(TicTacToeDemo PRIVATE ${TTT_DIR})
    target_link_libraries(TicTacToeDemo PRIVATE cobraSDL_engine)
    set_target_properties(TicTacToeDemo PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY   "${TTT_DIR}/bin"
        ARCHIVE_OUTPUT_DIRECTORY "${TTT_DIR}"
        LIBRARY_OUTPUT_DIRECTORY "${TTT_DIR}"

        # Corrected OUTPUT_NAME using static string:
        OUTPUT_NAME "TicTacToeDemo_$<CONFIG>_SDL${COBRA_SDL_VERSION}.x86_64"
    )
endif()

# option(BUILD_TICTACTOE_DEMO "Build the TicTacToe demo game" ON)
# if (BUILD_TICTACTOE_DEMO)
#     set(TTT_SOURCES
#         ${TTT_DIR}/src/main.cpp
#     )
#     add_executable(TicTacToeDemo ${TTT_SOURCES})
#     target_include_directories(TicTacToeDemo PRIVATE ${TTT_DIR})
#     target_link_libraries(TicTacToeDemo PRIVATE cobraSDL_engine)
#     set_target_properties(TicTacToeDemo PROPERTIES
#         RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${TTT_DIR}/Debug"
#         RUNTIME_OUTPUT_DIRECTORY_RELEASE "${TTT_DIR}/Release"
#         RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${TTT_DIR}/Release"
#         RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${TTT_DIR}/Release"
#         OUTPUT_NAME_DEBUG   "TicTacToe_Debug_SDL${COBRA_SDL_VERSION}.x86_64"
#         OUTPUT_NAME_RELEASE "TicTacToe_Release_SDL${COBRA_SDL_VERSION}.x86_64"
#         OUTPUT_NAME_RELWITHDEBINFO "TicTacToe_Release_SDL${COBRA_SDL_VERSION}.x86_64"
#         OUTPUT_NAME_MINSIZEREL "TicTacToe_Release_SDL${COBRA_SDL_VERSION}.x86_64"
#         ARCHIVE_OUTPUT_DIRECTORY "${TTT_DIR}"
#         LIBRARY_OUTPUT_DIRECTORY "${TTT_DIR}"
#     )
# endif()
