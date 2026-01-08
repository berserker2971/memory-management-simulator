#include "../../include/memory.h"
#include <algorithm>

MemoryPool::MemoryPool(size_t size)
    : total(size), failures(0), requests(0), nextId(1) {
    segments.emplace_back(size, 0, false, -1);
    currentMode = FIRST_FIT;

}

void MemoryPool::setAllocator(AllocatorMode mode) {
    currentMode = mode;
}

int MemoryPool::mallocAuto(size_t size) {
    if (currentMode == FIRST_FIT) return allocFirst(size);
    if (currentMode == BEST_FIT) return allocBest(size);
    return allocWorst(size);
}

int MemoryPool::allocateAt(int index, size_t size) {
    auto base = segments[index].start;
    auto remaining = segments[index].size - size;

    segments[index].size = size;
    segments[index].used = true;
    segments[index].id = nextId++;
    segments[index].requested = size;

    if (remaining > 0) {
        segments.insert(
            segments.begin() + index + 1,
            Segment(remaining, base + size, false, -1, 0)
        );
    }
    return base;
}

int MemoryPool::allocFirst(size_t size) {
    requests++;
    for (size_t i = 0; i < segments.size(); i++) {
        if (!segments[i].used && segments[i].size >= size)
            return allocateAt(i, size);
    }
    failures++;
    return -1;
}

int MemoryPool::allocBest(size_t size) {
    requests++;
    int best = -1;
    size_t bestSize = SIZE_MAX;
    for (size_t i = 0; i < segments.size(); i++) {
        if (!segments[i].used && segments[i].size >= size && segments[i].size < bestSize) {
            best = i;
            bestSize = segments[i].size;
        }
    }
    if (best == -1) {
        failures++;
        return -1;
    }
    return allocateAt(best, size);
}

int MemoryPool::allocWorst(size_t size) {
    requests++;
    int worst = -1;
    size_t worstSize = 0;
    for (size_t i = 0; i < segments.size(); i++) {
        if (!segments[i].used && segments[i].size >= size && segments[i].size > worstSize) {
            worst = i;
            worstSize = segments[i].size;
        }
    }
    if (worst == -1) {
        failures++;
        return -1;
    }
    return allocateAt(worst, size);
}

int MemoryPool::release(int id) {
    requests++;
    for (size_t i = 0; i < segments.size(); i++) {
        if (segments[i].id == id && segments[i].used) {
            segments[i].used = false;
            segments[i].id = -1;
            segments[i].requested = 0;


            if (i + 1 < segments.size() && !segments[i + 1].used) {
                segments[i].size += segments[i + 1].size;
                segments.erase(segments.begin() + i + 1);
            }
            if (i > 0 && !segments[i - 1].used) {
                segments[i - 1].size += segments[i].size;
                segments.erase(segments.begin() + i);
            }
            return segments[i].start;
        }
    }
    failures++;
    return -1;
}

void MemoryPool::dump() const {
    for (auto &s : segments) s.show();
}

void MemoryPool::verify() const {
    size_t pos = 0;
    for (auto &s : segments) {
        if (s.start != pos) {
            std::cout << "MEMORY INVALID\n";
            return;
        }
        pos += s.size;
    }
    std::cout << "MEMORY OK\n";
}

void MemoryPool::stats() const {
    size_t freeTotal = 0;
    size_t maxFree = 0;
    size_t used = 0;
    size_t internalFrag = 0;
    size_t allocCount = 0;

    for (auto &s : segments) {
        if (s.used) {
            used += s.size;
            internalFrag += (s.size - s.requested);
            allocCount++;
        } else {
            freeTotal += s.size;
            maxFree = std::max(maxFree, s.size);
        }
    }

    if (freeTotal > 0)
        std::cout << "FRAGMENTATION " 
                  << (1.0 - double(maxFree) / freeTotal) * 100.0 << "\n";

    if (allocCount > 0) {
        std::cout << "INTERNAL_FRAGMENTATION_TOTAL " << internalFrag << "\n";
        std::cout << "INTERNAL_FRAGMENTATION_AVG "
                  << double(internalFrag) / allocCount << "\n";
    } else {
        std::cout << "INTERNAL_FRAGMENTATION_TOTAL 0\n";
        std::cout << "INTERNAL_FRAGMENTATION_AVG 0\n";
    }

    std::cout << "SUCCESS "
              << (requests ? double(requests - failures) / requests * 100.0 : 0)
              << "\n";

    std::cout << "UTILIZATION "
              << double(used) / total * 100.0 << "\n";
}

