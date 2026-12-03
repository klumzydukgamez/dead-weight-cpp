@echo off

if not exist build mkdir build

cd build
cls

emcmake cmake .. --fresh -G Ninja
cmake --build .
cmake --install .

pause

cd ..
cls
