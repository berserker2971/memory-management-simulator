#include "../../include/cache.h"

Cache::Cache()
    : cacheSize(128),
      lineSize(16),
      lineCount(8),
      accessCount(0),
      hitCount(0),
      totalCycles(0),
      hitCost(1),
      missCost(10) {
    table.resize(lineCount);
}

Cache::Cache(size_t total, size_t line)
    : cacheSize(total),
      lineSize(line),
      lineCount(total / line),
      accessCount(0),
      hitCount(0),
      totalCycles(0),
      hitCost(1),
      missCost(10) {
    table.resize(lineCount);
}


void Cache::probe(int address) {
    if (address < 0) return;
    accessCount++;
    size_t index = (address / lineSize) % lineCount;
    int tag = address / (lineSize * lineCount);

    if (table[index].active && table[index].label == tag) {
        hitCount++;
        totalCycles += hitCost;
    } else {
        table[index].active = true;
        table[index].label = tag;
        table[index].counter++;
        totalCycles += missCost;
    }

}
void Cache::setPenalty(int hit, int miss) {
    hitCost = hit;
    missCost = miss;
}


void Cache::report() const {
    if (accessCount == 0) {
        std::cout << "CACHE EMPTY\n";
        return;
    }
    size_t miss = accessCount - hitCount;
    std::cout << "ACCESSES " << accessCount << "\n";
    std::cout << "HITS " << hitCount << "\n";
    std::cout << "MISSES " << miss << "\n";
    std::cout << "HIT_RATE " << (double(hitCount) / accessCount) * 100.0 << "\n";
    std::cout << "MISS_RATE " << (double(miss) / accessCount) * 100.0 << "\n";
    std::cout << "TOTAL_ACCESS_CYCLES " << totalCycles << "\n";
    std::cout << "AVERAGE_ACCESS_COST "<< (accessCount ? double(totalCycles) / accessCount : 0)<< "\n";

}

void Cache::reset() {
    table.assign(lineCount, CacheLine());
    accessCount = 0;
    hitCount = 0;
    totalCycles = 0;
}
