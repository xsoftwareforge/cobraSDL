#!/bin/sh
cd SDL
git pull
cd build
# do not overwrite ! cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release --parallel
# sudo cmake --install . --config Release

cp libSDL3.so.0 ../../FishTankDemo/Debug/
cp libSDL3.so.0 ../../FishTankDemo/Release/

