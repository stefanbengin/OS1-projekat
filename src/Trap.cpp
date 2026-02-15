#include "../h/Trap.hpp"
#include "../h/RiscV.hpp"
#include "../lib/console.h"
#include "../h/MemoryAllocator.hpp"
#include "../h/_thread.hpp"
#include "../h/_sem.hpp"
#include "../lib/console.h"

#include "../h/print.hpp"
#include "../h/Console.hpp"

bool Trap::swts = false;
void Trap::W_SWTS(bool x) {
    swts = x;
}
bool Trap::R_SWTS(){
    return swts;
}
uint64 Trap::doEcall(uint64 id, void *a1, void *a2, void *a3, void *a4) {
    __asm__ volatile("ecall");
    uint64 ret_val = RiscV::r_a0();
    return ret_val;
}
uint64 Trap::handleSyscall(uint64 id, void *a1, void *a2, void *a3, void *a4){

    uint64 volatile sepc = RiscV::r_sepc() + 4;
    uint64 volatile sstatus = RiscV::r_sstatus();
    uint64 ret_val = 0;
    if(_thread::running)_thread::running->supervisorModeDepth++;

    if(id == 0x01) ret_val = (uint64)MemoryAllocator::mem_alloc((uint64)a1);
    else if(id == 0x02) ret_val = MemoryAllocator::mem_free(a1);
    else if(id == 0x11) ret_val = _thread::create_thread((_thread**)a1, (void (*)(void*))a2, (void*)a3, (uint64*)a4);
    else if(id == 0x12) ret_val = _thread::exit();
    else if(id == 0x13) _thread::yield();
    else if(id == 0x21) ret_val = _sem::create_semaphore((_sem**)a1, (uint64)a2);
    else if(id == 0x22) {((_sem*)a1)->close(); ret_val = MemoryAllocator::mem_free((_sem*)a1);}
    else if(id == 0x23) ret_val = ((_sem*)a1)->wait();
    else if(id == 0x24) ret_val = ((_sem*)a1)->signal();
    else if(id == 0x25) ret_val = ((_sem*)a1)->timedWait((time_t)a2);
    else if(id == 0x26) ret_val = ((_sem*)a1)->tryWait();
    else if(id == 0x31) ret_val = _thread::sleep((time_t)a1);
    else if(id == 0x41) ret_val = IO::_getc();
    else if(id == 0x42) IO::_putc((char)(uint64)a1);

    if(_thread::running)_thread::running->supervisorModeDepth--;
    RiscV::w_sstatus(sstatus);
    RiscV::w_sepc(sepc);
    return ret_val;
}

uint64 Trap::handleTimer(){
    uint64 volatile sepc = RiscV::r_sepc();
    uint64 volatile sstatus = RiscV::r_sstatus();

    while ((*((char *) CONSOLE_STATUS) & CONSOLE_TX_STATUS_BIT) && !IO::Output.is_empty()) {
        char c = IO::Output.get();
        *(volatile char *) CONSOLE_TX_DATA = c;
    }
    RiscV::mc_sip(RiscV::SIP_SSIE);

    //if(_thread::updateSleepQueueTimes() > 0) _thread::yield();
    _thread::updateSleepQueueTimes();
    _thread::running->incrementTimeSlice();
    if(_thread::running->getCurrentTimeSlice() == 0)_thread::running->yield();

    RiscV::w_sstatus(sstatus);
    RiscV::w_sepc(sepc);
    return 0;
}
uint64 Trap::handleKeyboard() {
    uint64 volatile sepc = RiscV::r_sepc();
    uint64 volatile sstatus = RiscV::r_sstatus();
    if (plic_claim() == CONSOLE_IRQ) {
        if ((*((char *) CONSOLE_STATUS) & CONSOLE_RX_STATUS_BIT)) {
            volatile char c = *(char *) CONSOLE_RX_DATA;
            IO::Input.put(c);
        }
        plic_complete(CONSOLE_IRQ);
    }
    RiscV::w_sstatus(sstatus);
    RiscV::w_sepc(sepc);
    return 0;
}
uint64 Trap::handleExceptions() {
    const uint64 volatile scause = RiscV::r_scause();
    if (scause == 0x0000000000000002UL) print("Exception: Illegal instruction\n");
    else if (scause == 0x0000000000000005UL) print("Exception: Illegal read address\n");
    else if (scause == 0x0000000000000007UL) print("Exception: Illegal write address\n");
    const uint64 volatile stval = RiscV::r_stval();
    const uint64 volatile sstatus = RiscV::r_sstatus();
    const uint64 volatile sepc = RiscV::r_sepc();
    print("stval: ");print(stval);print("\n");
    print("scause: ");print(scause);print("\n");
    print("sstatus: ");print(sstatus);print("\n");
    print("sepc: ");print(sepc);print("\n");

    //_thread::print_sleep();

    while ((*((char *) CONSOLE_STATUS) & CONSOLE_TX_STATUS_BIT) && !IO::Output.is_empty()) {
        char c = IO::Output.get();
        *(volatile char *) CONSOLE_TX_DATA = c;
    }
    while(1){}
    return -1;
}
