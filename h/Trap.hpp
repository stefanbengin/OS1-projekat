#ifndef PROJECT_BASE_TRAP_HANDLER_HPP
#define PROJECT_BASE_TRAP_HANDLER_HPP
#include "../lib/hw.h"

class Trap{
private:
    static bool swts;
public:
    static void W_SWTS(bool x);
    static bool R_SWTS();
    static void supervisorTrap();
    static uint64 handleSyscall(uint64 id, void *a1, void *a2, void *a3, void*a4);
    static uint64 handleTimer();
    static uint64 handleKeyboard();
    static uint64 handleExceptions();
    static uint64 doEcall(uint64 id, void* a1 = nullptr, void *a2 = nullptr, void *a3 = nullptr, void *a4 = nullptr);
};


#endif