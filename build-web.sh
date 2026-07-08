../emsdk activate latest
source ../emsdk/emsdk_env.sh
mkdir build-wasm
# emcc --clear-cache
cd build-wasm
emcmake cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j
emrun .