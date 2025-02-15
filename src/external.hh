#pragma once

#include <emscripten/emscripten.h>

#include <iostream>
#include <vector>

#include "universe.hh"

#ifdef __cplusplus
#define EXTERN extern "C"
#else
#define EXTERN
#endif

EXTERN EMSCRIPTEN_KEEPALIVE void simple_button_press() {
    std::cout << "The WASM module is integrated with the C++ code" << std::endl;
}

EXTERN EMSCRIPTEN_KEEPALIVE const char* simulate_universe() {
    const auto& tick_result = universe.tick();
    std::vector<char> flat_result;
    flat_result.reserve(ROWS * COLS);

    for (const auto& row : tick_result) {
        flat_result.insert(flat_result.end(), row.begin(), row.end());
    }

    return flat_result.data();
}