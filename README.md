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
    cmake --build build

Notes:
- The engine is built as `cobraSDL_engine`; the FishTank demo builds by default.
- To use the bundled SDL3 source in `cobraSDL/SDL`, configure with `-DCOBRA_SDL_VERSION=3 -DCOBRA_USE_BUNDLED_SDL3=ON`.
