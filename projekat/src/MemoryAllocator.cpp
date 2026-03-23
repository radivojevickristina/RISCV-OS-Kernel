#include "../h/MemoryAllocator.hpp"


Block* MemoryAllocator::free = nullptr;
Block* MemoryAllocator::used = nullptr;

MemoryAllocator::MemoryAllocator() {
    init_memory();
}

void MemoryAllocator::reconnecting(Block* curr) {
    if (used == nullptr) { // Ako ne postoji lista korišćenih
        used = curr;
        curr->next = nullptr;
        curr->prev = nullptr;

    } else if ((char*)curr < (char*)used) { // Ako je adresa trenutnog pre adrese korišćenog
        used->prev = curr;
        curr->prev = nullptr;
        curr->next = used;
        used = curr;

    } else {
        Block* currUsed = used;
        while (currUsed->next && (char*)(currUsed->next) < (char*)curr) {
            currUsed = currUsed->next;
        }
        curr->next = currUsed->next;
        curr->prev = currUsed;
        if (curr->next) curr->next->prev = curr;
        currUsed->next = curr;
    }
}

void* MemoryAllocator::mem_alloc(size_t size) {
    size_t required;
    if(size%MEM_BLOCK_SIZE != 0) {
        required = ((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE) * MEM_BLOCK_SIZE;
    }
    else {
        required = size;
    }
    //size_t required = ((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE )* MEM_BLOCK_SIZE;

    for (Block* curr = free; curr != nullptr; curr = curr->next) {
        if (curr->size < required) continue;

        if (curr->size == required) {
            if (curr->prev) curr->prev->next = curr->next;
            else free = curr->next;

            if (curr->next) curr->next->prev = curr->prev;

            reconnecting(curr);
            return (char*)curr + sizeof(Block);
        }

        if (curr->size > required + sizeof(Block)) {
            Block* newBlock = (Block*)((char*)curr + required + sizeof(Block));
            newBlock->size = curr->size - required - sizeof(Block);
            newBlock->next = curr->next;
            newBlock->prev = curr->prev;

            if (curr->prev) curr->prev->next = newBlock;
            else free = newBlock;

            if (curr->next) curr->next->prev = newBlock;

            curr->size = required;
            reconnecting(curr);

            return (char*)curr + sizeof(Block);
        }
    }

    return nullptr;
}

int MemoryAllocator::mem_free(void* block) {
    if (used == nullptr) return -1;
    if (block == nullptr || block < HEAP_START_ADDR || block > HEAP_END_ADDR) return -2;

    Block* curr = (Block*)((char*)block - sizeof(Block));

    if (curr < used) return -3;

    if (used == curr) {
        used = curr->next;
        if (used) used->prev = nullptr;
        curr->next = nullptr;
        curr->prev = nullptr;
    } else {
        if (curr->next) curr->next->prev = curr->prev;
        curr->prev->next = curr->next;
        curr->prev = nullptr;
        curr->next = nullptr;
    }

    if (free == nullptr) {
        free = curr;
        curr->next = nullptr;
        curr->prev = nullptr;

    } else if ((char*)curr < (char*)free) {
        free->prev = curr;
        curr->prev = nullptr;
        curr->next = free;
        free = curr;

    } else {
        Block* currFree;
        for (currFree = free; currFree->next && (char*)(currFree->next) < (char*)curr; currFree = currFree->next);

        curr->next = currFree->next;
        if (curr->next) curr->next->prev = curr;
        curr->prev = currFree;
        currFree->next = curr;

        //if(currFree->next) currFree->next->prev = curr;

        tryToJoin(curr);
        tryToJoin(currFree);
    }

    return 0;
}

void MemoryAllocator::tryToJoin(Block* curr) {
    if (curr->next && (char*)curr + sizeof(Block) + curr->size == (char*)curr->next) {
        curr->size += curr->next->size + sizeof(Block);
        curr->next = curr->next->next;
        if (curr->next) curr->next->prev = curr;
    }
    // Takođe proveri da li treba spojiti sa prethodnim blokom
    if (curr->prev && (char*)curr->prev + sizeof(Block) + curr->prev->size == (char*)curr) {
        curr->prev->size += curr->size + sizeof(Block);
        curr->prev->next = curr->next;
        if (curr->next) curr->next->prev = curr->prev;
    }
}

void MemoryAllocator::init_memory() {
    size_t totalSize = (char*)HEAP_END_ADDR - (char*)HEAP_START_ADDR;

    free = (Block*)HEAP_START_ADDR;
    free->size = totalSize;
    free->next = nullptr;
    free->prev = nullptr;
    used = nullptr;

}

size_t MemoryAllocator::mem_get_free_space() {
    size_t totalFree = 0;
    for (Block* curr = free; curr != nullptr; curr = curr->next) {
        totalFree += curr->size;
    }
    return totalFree;
}

size_t MemoryAllocator::mem_get_largest_free_block() {
    size_t largest = 0;
    for (Block* curr = free; curr != nullptr; curr = curr->next) {
        if (curr->size > largest) {
            largest = curr->size;
        }
    }
    return largest;
}