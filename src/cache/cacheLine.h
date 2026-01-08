#pragma once
#include <cstddef>

struct CacheLine {
    bool active;
    int label;
    size_t counter;

    CacheLine() : active(false), label(-1), counter(0) {}
};
