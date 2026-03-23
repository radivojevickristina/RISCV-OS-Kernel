#ifndef MEMORY_ALLOCATOR_HPP
#define MEMORY_ALLOCATOR_HPP

#include "../lib/hw.h"

struct Block{
    Block* next;
    Block* prev;
    size_t size;
};

class MemoryAllocator{
private:
    MemoryAllocator(); //privatni da ne moze da se pravi vise
    MemoryAllocator(const MemoryAllocator&)=delete;
    MemoryAllocator& operator=(const MemoryAllocator&)=delete;

    static void tryToJoin(Block* curr);
    static void reconnecting(Block* curr);
    static void init_memory();

public:
    static MemoryAllocator& getInstance(){
        static MemoryAllocator instance;
        return instance;
    }

    static void* mem_alloc(size_t size);
    static int mem_free(void* p);

    static size_t mem_get_free_space();
    static size_t mem_get_largest_free_block();

    static Block* free;
    static Block* used;
};

#endif // MEMORY_ALLOCATOR_HPP