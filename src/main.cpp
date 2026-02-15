
#include "../h/_thread.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/syscall_c.hpp"
#include "../h/RiscV.hpp"
#include "../h/Trap.hpp"
#include "../h/_sem.hpp"
#include "../h/Console.hpp"
#include "../lib/console.h"

#include "../h/scheduler.hpp"
extern void userMain();
void user_main_wrapper(void*){
    userMain();
}

void idle(void *ptr){
    _thread::running->block();
    while(1){

    }
}

#include "../h/syscall_cpp.hpp"
void aktivacijaA(){
    __putc('A');__putc('\n');
}
void aktivacijaB(){
    __putc('B');__putc('\n');
}
/*
class PT1:public PeriodicThread{
public:
    PT1():PeriodicThread(10){}
    void periodicActivation() {__putc('A');__putc('\n');}
};
void periodTest(){
    PeriodicThread *pt1;
    pt1 = new PT1();
    time_sleep(100);
    __putc('E'); __putc('\n');
    pt1->terminate();
}
*/
_thread *main_thread;
int main(){
    RiscV::w_stvec((uint64)&Trap::supervisorTrap);
    MemoryAllocator::init();
    IO::init();

    thread_create(&main_thread, nullptr, nullptr);
    _thread::running = main_thread;
    thread_create(&_thread::idle, &idle, nullptr);

    RiscV::switch_to_user();

    userMain();
    //periodTest();

    while(!IO::Output.is_empty()){}
    delete _thread::idle;
    return 0;
}
