#include "../h/syscall_c.hpp"

#include "../h/Trap.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../lib/console.h"

#include "../h/RiscV.hpp"
#include "../h/print.hpp"
void* mem_alloc(size_t size){
    return (void*)Trap::doEcall(0x01, (void*)(1+(size-1)/MEM_BLOCK_SIZE));
}
int mem_free(void* ptr){
    return Trap::doEcall(0x02, ptr);
}
int thread_create(thread_t* handle, void(*start_routine)(void*), void* arg){
    uint64 *stack = (uint64*)MemoryAllocator::mem_alloc(1+(2*DEFAULT_STACK_SIZE*sizeof(uint64)-1)/MEM_BLOCK_SIZE);
    stack = stack + 2*DEFAULT_STACK_SIZE-1;
    Trap::doEcall(0x11, (void*)handle, (void*)start_routine,  arg, (void*)stack);
    return 0;
}
int thread_exit(){
    return Trap::doEcall(0x12);
}
void thread_dispatch(){
    Trap::doEcall(0x13);
}
int sem_open(sem_t* handle, unsigned init){
    return Trap::doEcall(0x21, (void*)handle, (void*)(uint64)init);
}
int sem_close(sem_t handle){
    return Trap::doEcall(0x22, (void*)handle);
}
int sem_wait(sem_t id){
    return Trap::doEcall(0x23, (void*)id);
}
int sem_signal(sem_t id){
    return Trap::doEcall(0x24, (void*)id);
}
int sem_timedwait(sem_t id, time_t timeout){
    return Trap::doEcall(0x25, (void*)id, (void*)timeout);
}
int sem_trywait(sem_t id){
    return Trap::doEcall(0x26, (void*)id);
}
int time_sleep(time_t time){
    return Trap::doEcall(0x31, (void*)time);
}
char getc(){
    return  Trap::doEcall(0x41);
}

void putc(char c){
    Trap::doEcall(0x42, (void*)(uint64)c);
}