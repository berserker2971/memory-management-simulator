#include "../include/memory.h"
#include "../include/cache.h"
#include <fstream>
#include <sstream>

int main(int argc, char* argv[]) {

    std::string file;
    if (argc > 1) {
        file = argv[1];
    } else {
        file = "tests/test1.txt";
    }

    std::ifstream in(file);

    if (!in) {
        std::cout << "INPUT ERROR\n";
        return 0;
    }

    MemoryPool* memory = new MemoryPool(1000);
    Cache* cache = new Cache();

    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string cmd;
        ss >> cmd;

        if (cmd == "init") {
            std::string type;
            ss >> type;
            if (type == "mem") {
                size_t s;
                ss >> s;
                delete memory;
                memory = new MemoryPool(s);
            } else if (type == "cache") {
                size_t a, b;
                ss >> a >> b;
                delete cache;
                cache = new Cache(a, b);
            }
        }

        else if (cmd == "set") {
            std::string target, mode;
            ss >> target >> mode;

            if (target == "allocator") {
                if (mode == "first")
                    memory->setAllocator(MemoryPool::FIRST_FIT);
                else if (mode == "best")
                    memory->setAllocator(MemoryPool::BEST_FIT);
                else if (mode == "worst")
                    memory->setAllocator(MemoryPool::WORST_FIT);
            }
        }

        else if (cmd == "malloc") {
            std::string token;
            ss >> token;

            int addr = -1;

            if (token == "first" || token == "best" || token == "worst") {
                size_t s;
                ss >> s;
                if (token == "first") addr = memory->allocFirst(s);
                else if (token == "best") addr = memory->allocBest(s);
                else addr = memory->allocWorst(s);
            } else {
                size_t s = std::stoul(token);
                addr = memory->mallocAuto(s);
            }

            cache->probe(addr);
        }

        else if (cmd == "free") {
            int id;
            ss >> id;
            cache->probe(memory->release(id));
        }

        else if (cmd == "dump") {
            memory->dump();
        }

        else if (cmd == "check") {
            memory->verify();
        }

        else if (cmd == "memstats") {
            memory->stats();
        }

        else if (cmd == "cachestats") {
            cache->report();
        }

        else if (cmd == "access") {
            int a;
            ss >> a;
            cache->probe(a);
        }

        else if (cmd == "clear") {
            cache->reset();
        }
    }

    delete memory;
    delete cache;
}
