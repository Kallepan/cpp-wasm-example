#!/bin/bash

echo "Compiling WebAssembly..."

mkdir -p _out
emcc -O3 \
    -s WASM=1 \
    -s EXPORTED_RUNTIME_METHODS='["cwrap","getValue"]' \
    -s EXPORTED_FUNCTIONS='["_malloc","_free"]' \
    -o _out/webassembly.js \
    src/main.cc

mkdir -p www/public/cpp
cp _out/* www/public/cpp

echo "Done!"
