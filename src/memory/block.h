#pragma once
#include <iostream>

struct Segment {
    size_t size;
    size_t start;
    bool used;
    int id;
    size_t requested;

    Segment(size_t s, size_t a, bool u, int i, size_t r = 0)
        : size(s), start(a), used(u), id(i), requested(r) {}

    void show() const {
        std::cout << "ID " << id << "\n";
        std::cout << "FROM " << start << " TO " << start + size - 1 << "\n";
        std::cout << (used ? "USED\n" : "FREE\n");
    }
};
