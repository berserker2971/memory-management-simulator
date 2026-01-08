#pragma once
#include <vector>
#include "../src/memory/block.h"

class MemoryPool {
    size_t total;
    std::vector<Segment> segments;
    int failures;
    int requests;
    int nextId;
    public:
    enum AllocatorMode {
        FIRST_FIT,
        BEST_FIT,
        WORST_FIT
    };
    AllocatorMode currentMode;
    int allocateAt(int index, size_t size);
    void setAllocator(AllocatorMode mode);
    int mallocAuto(size_t size);
    MemoryPool(size_t size);
    int allocFirst(size_t size);
    int allocBest(size_t size);
    int allocWorst(size_t size);
    int release(int id);
    void dump() const;
    void verify() const;
    void stats() const;
};
