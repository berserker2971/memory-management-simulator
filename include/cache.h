#pragma once
#include <vector>
#include <iostream>
#include "../src/cache/cacheLine.h"

class Cache {
    size_t cacheSize;
    size_t lineSize;
    size_t lineCount;
    size_t accessCount;
    size_t hitCount;
    int totalCycles;
    int hitCost;
    int missCost;
    std::vector<CacheLine> table;

public:

    Cache();
    Cache(size_t total, size_t line);
    void probe(int address);
    void setPenalty(int hit, int miss);
    void report() const;
    void reset();
};
