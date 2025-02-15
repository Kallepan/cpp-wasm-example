cmake_minimum_required(VERSION 3.20)

project(cpp-wasm-example)

# Use the Emscripten compiler
set(CMAKE_CXX_STANDARD 23)

# add_definitions(-DDEBUG)

add_executable(${PROJECT_NAME} src/main.cc)

include_directories(
    "/tmp/emsdk/upstream/emscripten/system/include"
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    OUTPUT_NAME "main"
)