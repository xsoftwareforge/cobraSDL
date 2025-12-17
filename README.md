# cobraSDL
- Engine compiled and linked by the projects 
- Selective SDL2 or SDL3 implemented
- Desktop mode with glew loader
- WebGL with Emscripten 

### Two Demo Games are included: 
- FishTankDemo. Press space to start and when the number of fishes target is reached press space again to finish.
- TicTacToeDemo. 


### Build with CMake (SDL2 or SDL3)
    cmake -S . -B build -DCOBRA_SDL_VERSION=2   # choose 2 or 3
    cmake --build build --config Debug          # or Release

Notes:
- The engine is built as `cobraSDL_engine`. Demos are optional: `BUILD_FISHTANK_DEMO` (ON by default) and `BUILD_TICTACTOE_DEMO` (ON by default).
- Executables are placed next to their assets:
  - FishTank: `FishTankDemo/FishTankDemo_Debug_SDL<2|3>.x86_64` or `FishTankDemo/FishTankDemo_Release_SDL<2|3>.x86_64`
  - TicTacToe: `TickTacToe/TicTacToe_Debug_SDL<2|3>.x86_64` or `TickTacToe/TicTacToe_Release_SDL<2|3>.x86_64`
- To use the bundled SDL3 source in `cobraSDL/SDL`, configure with `-DCOBRA_SDL_VERSION=3 -DCOBRA_USE_BUNDLED_SDL3=ON`.

### Build with Emscripten on (Arch) Linux 
    
    cmake -DCMAKE_TOOLCHAIN_FILE=/usr/lib/emscripten/cmake/Modules/Platform/Emscripten.cmake -S . -B build_web
    cmake --build build_web

    # setup enviroment (bash)
    source /etc/profile.d/emscripten.sh
    # from cobraSDL directory:
    cd FishTankDemo
    emrun index.html . 
    

    

### Adding a new demo/game to CMake
1. Create your game sources under a new folder (e.g. `MyGame/src/main.cpp`).
2. Assuming you put you assets int to MyGame/assets/
3. In `CMakeLists.txt`, add after # --- Directories ---
    ```cmake
    # --- Directories ---
    set(MyGame_DIR "${MyGame_DIR}/TickTacToe")
    ```
4. In `CMakeLists.txt`, add after at the bottom of the File 
    ```cmake
    option(BUILD_MYGAME_DEMO "Build the MyGame demo game" ON)

    if (BUILD_MYGAME_DEMO)
        set(MyGame_SOURCES ${MyGame_DIR}/src/main.cpp)
        add_executable(MyGame ${MyGame_SOURCES})

        target_include_directories(MyGame PRIVATE ${MyGame_DIR})
        target_link_libraries(MyGame PRIVATE cobraSDL_engine)

        if(EMSCRIPTEN)
            set_target_properties(MyGame PROPERTIES
                SUFFIX ".html"
                OUTPUT_NAME "index"
                RUNTIME_OUTPUT_DIRECTORY "${MyGame_DIR}"
            )

            target_link_options(MyGame PRIVATE
                "-sUSE_SDL=${COBRA_SDL_VERSION}"
                "-sMAX_WEBGL_VERSION=2"
                "-sMIN_WEBGL_VERSION=2"
                "--preload-file=${MyGame_DIR}/assets@assets"
                "-sALLOW_MEMORY_GROWTH=1"
                "-sNO_EXIT_RUNTIME=1"
            )
        else()
            # Standard Native Desktop Properties
            set_target_properties(MyGame PROPERTIES
                RUNTIME_OUTPUT_DIRECTORY "${MyGame_DIR}"
                OUTPUT_NAME "MyGame_$<CONFIG>_SDL${COBRA_SDL_VERSION}.x86_64"
            )
        endif()

    ```
5. Configure/build as usual; your new binary will be placed next to its assets in `MyGame/` or `MyGame/`.

