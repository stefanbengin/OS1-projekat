#include "../h/MemoryAllocator.hpp"
MemoryAllocator::ChunkHeader *MemoryAllocator::start = nullptr;
MemoryAllocator::ChunkHeader *MemoryAllocator::end = nullptr;
void MemoryAllocator::init() {
    start = (ChunkHeader*)HEAP_START_ADDR;
    end = (ChunkHeader*)HEAP_END_ADDR;
    start->isFree = true;
    start->size = (char*)HEAP_END_ADDR - (char*)HEAP_START_ADDR - sizeof(ChunkHeader);
    start->prevHeader = nullptr;
    start->nextHeader = nullptr;
}
void* MemoryAllocator::mem_alloc(size_t numberOfBlocks){
    if(numberOfBlocks <= 0) return nullptr;
    for(ChunkHeader *ch = start; ch < end; ch = (ChunkHeader*)(ch->size + sizeof(ChunkHeader) + (char*)ch)){
        if (ch->isFree && ch->size > sizeof(ChunkHeader) + MEM_BLOCK_SIZE*numberOfBlocks){
            ChunkHeader *newChunkHeader = (ChunkHeader*)(MEM_BLOCK_SIZE*numberOfBlocks + sizeof(ChunkHeader) + (char*)ch);
            newChunkHeader->size = ch->size - MEM_BLOCK_SIZE*numberOfBlocks - sizeof(ChunkHeader);
            ch->size = MEM_BLOCK_SIZE*numberOfBlocks;
            newChunkHeader->isFree = true;
            ch->isFree = false;
            newChunkHeader->prevHeader = ch;
            newChunkHeader->nextHeader = ch->nextHeader;
            ch->nextHeader = newChunkHeader;
            return (char*)ch + sizeof(ChunkHeader);
        }
        if(ch->isFree && ch->size >= MEM_BLOCK_SIZE*numberOfBlocks){
            ch->isFree = false;
            return (char*)ch + sizeof(ChunkHeader);
        }
    }
    return nullptr;
}
int MemoryAllocator::mem_free(void* ptr){
    if(ptr == nullptr) return -1;
    if(ptr < HEAP_START_ADDR || ptr >= HEAP_END_ADDR) return -2;
    ChunkHeader *p = (ChunkHeader*)ptr - 1;
    if(p->isFree) return -3;
    ChunkHeader *prv = p->prevHeader;
    ChunkHeader *nxt = p->nextHeader;
    p->isFree = true;
    if(nxt && nxt->isFree){
        p->nextHeader = nxt->nextHeader;
        p->size  = p->size + sizeof(ChunkHeader) + nxt->size;
    }
    if(prv && prv->isFree){
        prv->nextHeader = p->nextHeader;
        prv->size = prv->size + sizeof(ChunkHeader) + p->size;
    }
    return 0;
}