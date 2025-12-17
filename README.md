# cobraSDL

## Simple SDL/OpenGL "Game" Engine using SDL2 or SDL3
### Two Demo Games are included: 
- FishTankDemo. Press space to start and when the number of fishes target is reached press space again to finish.
- TicTacToeDemo. 



### Build with CMake (SDL2 or SDL3)
    cmake -S . -B build -DCOBRA_SDL_VERSION=2   # choose 2 or 3
    cmake --build build --config Debug          # or Release

Notes:
- The engine is built as `cobraSDL_engine`. Demos are optional: `BUILD_FISHTANK_DEMO` (ON by default) and `BUILD_TICTACTOE_DEMO` (ON by default).
- Executables are placed next to their assets:
  - FishTank: `FishTankDemo/bin/FishTankDemo_Debug_SDL<2|3>.x86_64` or `FishTankDemo/bin/FishTankDemo_Release_SDL<2|3>.x86_64`
  - TicTacToe: `TickTacToe/bin/TicTacToe_Debug_SDL<2|3>.x86_64` or `TickTacToe/bin/TicTacToe_Release_SDL<2|3>.x86_64`
- To use the bundled SDL3 source in `cobraSDL/SDL`, configure with `-DCOBRA_SDL_VERSION=3 -DCOBRA_USE_BUNDLED_SDL3=ON`.

### Build with Emscripten on Arch Linux using bash
    
    source /etc/profile.d/emscripten.sh
    cmake -DCMAKE_TOOLCHAIN_FILE=/usr/lib/emscripten/cmake/Modules/Platform/Emscripten.cmake -S . -B build_web
    cmake --build build_web


### Adding a new demo/game to CMake
1. Create your game sources under a new folder (e.g. `MyGame/src/main.cpp`).
2. In `CMakeLists.txt`, add an option and target similar to:
   ```cmake
    option(BUILD_MYGAME "Build MyGame demo" ON)
    if (BUILD_MYGAME)
        # Define the base directory for MyGame to keep the code clean
        set(MYGAME_DIR "${CMAKE_CURRENT_SOURCE_DIR}/MyGame")
        
        add_executable(MyGame ${MYGAME_DIR}/src/main.cpp)
        target_include_directories(MyGame PRIVATE ${MYGAME_DIR})
        target_link_libraries(MyGame PRIVATE cobraSDL_engine)
        
        set_target_properties(MyGame PROPERTIES
            # Use a single generic property to handle all configurations automatically
            # Puts output into MyGame/bin/
            RUNTIME_OUTPUT_DIRECTORY   "${MYGAME_DIR}/bin"
            
            # Use static name and generator expression for config
            # Result: "MyGame_Debug_SDL2.x86_64" or "MyGame_Release_SDL3.x86_64" etc.
            OUTPUT_NAME "MyGame_$<CONFIG>_SDL${COBRA_SDL_VERSION}.x86_64"
        )
    endif()   
   
   ```
3. Configure/build as usual; your new binary will be placed next to its assets in `MyGame/Debug` or `MyGame/Release`.

