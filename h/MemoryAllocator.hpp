#ifndef PROJECT_BASE_MEMORY_ALLOCATOR_HPP
#define PROJECT_BASE_MEMORY_ALLOCATOR_HPP
#include "../lib/hw.h"



class MemoryAllocator{
private:
    struct ChunkHeader{
        bool isFree;
        size_t size;
        ChunkHeader *prevHeader, *nextHeader;
    };
    static ChunkHeader *start, *end;
    MemoryAllocator();
public:
    static void init();
    static void *mem_alloc(size_t numberOfBlocks);
    static int mem_free(void* ptr);
};
#endif