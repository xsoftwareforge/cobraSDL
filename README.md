# cobraSDL
@author T.Huehn (XXTH) <br />
@created 2012 <br />

**SDL3 must be installed or use the shellscripts:  makeSDL3.sh / updateSDL3.sh**

### Compile under Linux
    cd cobraSDL/FishTankDemo
    cp Makefile.SDL3 Makefile
    make

### Compile under FreeBSD
    cd cobraSDL/FishTankDemo
    cp Makefile.SDL3 Makefile
    gmake

### Build with CMake (SDL2 or SDL3)
    # from the repo root (folder that contains this README and CMakeLists.txt)
    cd cobraSDL
    # configure out-of-source
    cmake -S . -B build -DCOBRA_SDL_VERSION=2   # choose 2 or 3
    cmake --build build --config Debug          # or Release

Notes:
- The engine is built as `cobraSDL_engine`. Demos are optional: `BUILD_FISHTANK_DEMO` (ON by default) and `BUILD_TICTACTOE_DEMO` (ON by default).
- Executables are placed next to their assets:
  - FishTank: `FishTankDemo/Debug/FishTankDemo_Debug_SDL<2|3>.x86_64` or `FishTankDemo/Release/FishTankDemo_Release_SDL<2|3>.x86_64`
  - TicTacToe: `TickTacToe/Debug/TicTacToe_Debug_SDL<2|3>.x86_64` or `TickTacToe/Release/TicTacToe_Release_SDL<2|3>.x86_64`
- To use the bundled SDL3 source in `cobraSDL/SDL`, configure with `-DCOBRA_SDL_VERSION=3 -DCOBRA_USE_BUNDLED_SDL3=ON`.

### Adding a new demo/game to CMake
1. Create your game sources under a new folder (e.g. `MyGame/src/main.cpp`).
2. In `CMakeLists.txt`, add an option and target similar to:
   ```cmake
   option(BUILD_MYGAME "Build MyGame demo" ON)
   if (BUILD_MYGAME)
       add_executable(MyGame ${CMAKE_CURRENT_SOURCE_DIR}/MyGame/src/main.cpp)
       target_include_directories(MyGame PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/MyGame)
       target_link_libraries(MyGame PRIVATE cobraSDL_engine)
       set_target_properties(MyGame PROPERTIES
           RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_CURRENT_SOURCE_DIR}/MyGame/Debug"
           RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/MyGame/Release"
           OUTPUT_NAME_DEBUG   "MyGame_Debug_SDL${COBRA_SDL_VERSION}.x86_64"
           OUTPUT_NAME_RELEASE "MyGame_Release_SDL${COBRA_SDL_VERSION}.x86_64"
       )
   endif()
   ```
3. Configure/build as usual; your new binary will be placed next to its assets in `MyGame/Debug` or `MyGame/Release`.
