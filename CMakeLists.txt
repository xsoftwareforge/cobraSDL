cmake_minimum_required(VERSION 3.16)
project(cobraSDL LANGUAGES CXX)

include(CMakeDependentOption)

# set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# --- Options ---
set(COBRA_SDL_VERSION "3" CACHE STRING "Select SDL major version (2 or 3)")
set_property(CACHE COBRA_SDL_VERSION PROPERTY STRINGS 2 3)

# Ensure the property is set unconditionally so ccmake knows the options
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "RelWithDebInfo" "MinSizeRel")

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type (Debug/Release/RelWithDebInfo/MinSizeRel)" FORCE)
endif()



# --- Optimmize for speed  ---
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported)

if(ipo_supported)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELWITHDEBINFO ON)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_MINSIZEREL ON)

    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_DEBUG OFF)
endif()

add_library(cobra_speed_profile INTERFACE)
target_compile_options(cobra_speed_profile INTERFACE
    $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:
        $<$<CXX_COMPILER_ID:MSVC>:/O2 /Oi /Ot>
        $<$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>:-O3 $<$<NOT:$<BOOL:${EMSCRIPTEN}>>:-march=native>>
    >
)
if(EMSCRIPTEN)
    # Global für Release-Builds auf dem Web
    add_link_options("$<$<CONFIG:Release>:-O3>")
    add_link_options("$<$<CONFIG:MinSizeRel>:-Oz>")
endif()

# --- Directories ---
set(ENGINE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/engine/cobraSDL")
set(DEMO_DIR "${CMAKE_CURRENT_SOURCE_DIR}/FishTankDemo")
set(TTT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/TickTacToe")
set(TESTBED_DIR "${CMAKE_CURRENT_SOURCE_DIR}/TestBed")

set(ENGINE_SOURCES
    ${ENGINE_DIR}/cobraMain.cpp
    ${ENGINE_DIR}/cobraScreen.cpp
    ${ENGINE_DIR}/cobraTexture.cpp
    ${ENGINE_DIR}/errorlog.cpp
    ${ENGINE_DIR}/cobraRenderObject.cpp
    ${ENGINE_DIR}/cobraBitmapFont.cpp
    ${ENGINE_DIR}/cobraAudioStream.cpp
    ${ENGINE_DIR}/cobraQuadtree.cpp
    ${ENGINE_DIR}/cobraRender2D.cpp
    ${ENGINE_DIR}/cobraShader.cpp
    ${ENGINE_DIR}/cobraMesh.cpp
    ${ENGINE_DIR}/cobraCamera.cpp
    ${ENGINE_DIR}/grid/basicgrid.cpp
)

# --- Dependency Configuration ---
set(COBRA_LIBS "")
set(COBRA_DEFS "")

if(EMSCRIPTEN)
    # Emscripten specific settings (2025)
    if(COBRA_SDL_VERSION STREQUAL "3")
        # Uses the built-in Emscripten SDL3 port (SDK 4.0.4+)
        add_compile_options("-sUSE_SDL=3")
        add_link_options("-sUSE_SDL=3")
        set(COBRA_SDL_DEFINE COBRA_SDL3)
        message(STATUS "Building for Web with SDL3 port...")
    else()
        add_compile_options("-sUSE_SDL=2")
        add_link_options("-sUSE_SDL=2")
        set(COBRA_SDL_DEFINE COBRA_SDL2)
    endif()

    # WebGL 2.0 / GLES3 settings
    add_link_options("-sFULL_ES3=1" "-sUSE_WEBGL2=1")
    add_link_options("-sALLOW_MEMORY_GROWTH=1")

else()
    # Native Desktop settings
    if (COBRA_SDL_VERSION STREQUAL "3")
        find_package(SDL3 REQUIRED CONFIG)
        list(APPEND COBRA_LIBS SDL3::SDL3)
        set(COBRA_SDL_DEFINE COBRA_SDL3)
    else()
        find_package(SDL2 REQUIRED CONFIG)
        list(APPEND COBRA_LIBS SDL2::SDL2)
        set(COBRA_SDL_DEFINE COBRA_SDL2)
    endif()

    find_package(OpenGL REQUIRED)
    list(APPEND COBRA_LIBS OpenGL::GL)

    find_package(GLEW REQUIRED)
    list(APPEND COBRA_LIBS GLEW::GLEW)
endif()


# --- Engine Target ---
add_library(cobraSDL_engine STATIC ${ENGINE_SOURCES})

target_include_directories(cobraSDL_engine
    PUBLIC
        ${ENGINE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/engine
)

# Alle Links in einem Aufruf zusammenfassen
target_link_libraries(cobraSDL_engine PUBLIC ${COBRA_LIBS} cobra_speed_profile)

target_compile_definitions(cobraSDL_engine PUBLIC ${COBRA_SDL_DEFINE})
target_compile_definitions(cobraSDL_engine PUBLIC $<$<CONFIG:Debug>:COBRA_DEBUG>)


# --- FishTank Demo ---
option(BUILD_FISHTANK_DEMO "Build the FishTank demo game" ON)

if (BUILD_FISHTANK_DEMO)
    set(DEMO_SOURCES ${DEMO_DIR}/src/main.cpp)
    add_executable(FishTankDemo ${DEMO_SOURCES})

    target_include_directories(FishTankDemo PRIVATE ${DEMO_DIR})
    target_link_libraries(FishTankDemo PRIVATE cobraSDL_engine)

    if(EMSCRIPTEN)
        set_target_properties(FishTankDemo PROPERTIES
            SUFFIX ".html"
            OUTPUT_NAME "index"
            RUNTIME_OUTPUT_DIRECTORY "${DEMO_DIR}"
        )

        target_link_options(FishTankDemo PRIVATE
            "-sUSE_SDL=${COBRA_SDL_VERSION}"
            "-sMAX_WEBGL_VERSION=2"
            "-sMIN_WEBGL_VERSION=2"
            "--preload-file=${DEMO_DIR}/fishArt@fishArt"
            "-sALLOW_MEMORY_GROWTH=1"
            "-sNO_EXIT_RUNTIME=1"
            "-sMINIFY_HTML=1"
        )
    else()
        # Standard Native Desktop Properties
        set_target_properties(FishTankDemo PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${DEMO_DIR}"
            OUTPUT_NAME "FishTankDemo_$<CONFIG>_SDL${COBRA_SDL_VERSION}.x86_64"
        )
    endif()
endif()

# --- TicTacToe Demo ---
option(BUILD_TICTACTOE_DEMO "Build the TicTacToe demo game" ON)

if (BUILD_TICTACTOE_DEMO)
    set(TTT_SOURCES ${TTT_DIR}/src/main.cpp)
    add_executable(TicTacToeDemo ${TTT_SOURCES})

    target_include_directories(TicTacToeDemo PRIVATE ${TTT_DIR})
    target_link_libraries(TicTacToeDemo PRIVATE cobraSDL_engine)

    if(EMSCRIPTEN)
        set_target_properties(TicTacToeDemo PROPERTIES
            SUFFIX ".html"
            OUTPUT_NAME "index"
            RUNTIME_OUTPUT_DIRECTORY "${TTT_DIR}"
        )

        target_link_options(TicTacToeDemo PRIVATE
            "-sUSE_SDL=${COBRA_SDL_VERSION}"
            "-sMAX_WEBGL_VERSION=2"
            "-sMIN_WEBGL_VERSION=2"
            "--preload-file=${TTT_DIR}/art@art"
            "-sALLOW_MEMORY_GROWTH=1"
            "-sNO_EXIT_RUNTIME=1"
            "-sMINIFY_HTML=1"
        )
    else()
        # Standard Native Desktop Properties
        set_target_properties(TicTacToeDemo PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${TTT_DIR}"
            OUTPUT_NAME "TicTacToeDemo_$<CONFIG>_SDL${COBRA_SDL_VERSION}.x86_64"
        )
    endif()
endif()

# --- TestBed ---
# This will ONLY show the BUILD_TESTBED option in the GUI if SDL version is 3.
# If version is 2, it defaults to OFF and remains hidden.
cmake_dependent_option(BUILD_TESTBED
    "Build the TestBed application (Requires SDL3)" ON
    "COBRA_SDL_VERSION STREQUAL 3" OFF)
if (COBRA_SDL_VERSION STREQUAL "3")
    set(TESTBED_DEFAULT ON)
else()
    set(TESTBED_DEFAULT OFF)
endif()

if (BUILD_TESTBED)
    set(TESTBED_SOURCES ${TESTBED_DIR}/src/main.cpp)
    add_executable(TestBed ${TESTBED_SOURCES})

    target_include_directories(TestBed PRIVATE ${TESTBED_DIR})
    target_link_libraries(TestBed PRIVATE cobraSDL_engine)

    if(EMSCRIPTEN)
        set_target_properties(TestBed PROPERTIES
            SUFFIX ".html"
            OUTPUT_NAME "index"
            RUNTIME_OUTPUT_DIRECTORY "${TESTBED_DIR}"
        )

        target_link_options(TestBed PRIVATE
            "-sUSE_SDL=${COBRA_SDL_VERSION}"
            "-sMAX_WEBGL_VERSION=2"
            "-sMIN_WEBGL_VERSION=2"
            # Preload path updated to TestBed directory
            "--preload-file=${TESTBED_DIR}/art@art"
            "-sALLOW_MEMORY_GROWTH=1"
            "-sNO_EXIT_RUNTIME=1"
            "-sMINIFY_HTML=1"
        )
    else()
        # Standard Native Desktop Properties
        set_target_properties(TestBed PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${TESTBED_DIR}"
            # Binary name updated to TestBed
            OUTPUT_NAME "TestBed_$<CONFIG>_SDL${COBRA_SDL_VERSION}.x86_64"
        )
    endif()
endif()
