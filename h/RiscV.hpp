//
// Created by marko on 20.4.22..
//

#ifndef OS1_VEZBE07_RISCV_CONTEXT_SWITCH_1_SYNCHRONOUS_RISCV_HPP
#define OS1_VEZBE07_RISCV_CONTEXT_SWITCH_1_SYNCHRONOUS_RISCV_HPP

#include "../lib/hw.h"

class RiscV
{
public:
    static void switch_to_user();
    static void switch_to_supervisor();

    // pop sstatus.spp and sstatus.spie bits (has to be a non inline function)
    static void popSppSpie();

    // push x3..x31 registers onto stack
    static void pushRegisters();

    // pop x3..x31 registers onto stack
    static void popRegisters();

    static uint64 r_scause();

    static void w_scause(uint64 scause);

    static uint64 r_sepc();

    static void w_sepc(uint64 sepc);

    static uint64 r_sp();

    static void w_sp(uint64 sepc);

    static uint64 r_stvec();

    static void w_stvec(uint64 stvec);

    static uint64 r_stval();

    static void w_stval(uint64 stval);

    enum BitMaskSip
    {
        SIP_SSIE = (1 << 1),
        SIP_STIE = (1 << 5),
        SIP_SEIE = (1 << 9),
    };

    static void ms_sip(uint64 mask);

    static void mc_sip(uint64 mask);

    static void ms_sie(uint64 mask);

    static void mc_sie(uint64 mask);

    static uint64 r_sip();

    static void w_sip(uint64 sip);

    static uint64 r_sie();

    static void w_sie(uint64 sip);

    enum BitMaskSstatus
    {
        SSTATUS_SIE = (1 << 1),
        SSTATUS_SPIE = (1 << 5),
        SSTATUS_SPP = (1 << 8),
    };

    static void ms_sstatus(uint64 mask);

    static void mc_sstatus(uint64 mask);

    static uint64 r_sstatus();

    static void w_sstatus(uint64 sstatus);

    static uint64 r_a0();

    static void w_a0(uint64 val);

    static uint64 r_a1();

    static void w_a1(uint64 val);

    static uint64 r_a2();

    static void w_a2(uint64 val);

    static uint64 r_a3();

    static void w_a3(uint64 val);

    static uint64 r_a4();

    static void w_a4(uint64 val);
private:

};

inline uint64 RiscV::r_scause()
{
    uint64 volatile scause;
    __asm__ volatile ("csrr %[scause], scause" : [scause] "=r"(scause));
    return scause;
}

inline void RiscV::w_scause(uint64 scause)
{
    __asm__ volatile ("csrw scause, %[scause]" : : [scause] "r"(scause));
}

inline uint64 RiscV::r_sepc()
{
    uint64 volatile sepc;
    __asm__ volatile ("csrr %[sepc], sepc" : [sepc] "=r"(sepc));
    return sepc;
}

inline void RiscV::w_sepc(uint64 sepc)
{
    __asm__ volatile ("csrw sepc, %[sepc]" : : [sepc] "r"(sepc));
}

inline uint64 RiscV::r_stvec()
{
    uint64 volatile stvec;
    __asm__ volatile ("csrr %[stvec], stvec" : [stvec] "=r"(stvec));
    return stvec;
}

inline void RiscV::w_stvec(uint64 stvec)
{
    __asm__ volatile ("csrw stvec, %[stvec]" : : [stvec] "r"(stvec));
}

inline uint64 RiscV::r_stval()
{
    uint64 volatile stval;
    __asm__ volatile ("csrr %[stval], stval" : [stval] "=r"(stval));
    return stval;
}

inline void RiscV::w_stval(uint64 stval)
{
    __asm__ volatile ("csrw stval, %[stval]" : : [stval] "r"(stval));
}

inline void RiscV::ms_sip(uint64 mask)
{
    __asm__ volatile ("csrs sip, %[mask]" : : [mask] "r"(mask));
}

inline void RiscV::mc_sip(uint64 mask)
{
    __asm__ volatile ("csrc sip, %[mask]" : : [mask] "r"(mask));
}

inline void RiscV::ms_sie(uint64 mask)
{
    __asm__ volatile ("csrs sie, %[mask]" : : [mask] "r"(mask));
}

inline void RiscV::mc_sie(uint64 mask)
{
    __asm__ volatile ("csrc sie, %[mask]" : : [mask] "r"(mask));
}

inline uint64 RiscV::r_sip()
{
    uint64 volatile sip;
    __asm__ volatile ("csrr %[sip], sip" : [sip] "=r"(sip));
    return sip;
}

inline void RiscV::w_sip(uint64 sip)
{
    __asm__ volatile ("csrw sip, %[sip]" : : [sip] "r"(sip));
}

inline uint64 RiscV::r_sie()
{
    uint64 volatile sie;
    __asm__ volatile ("csrr %[sie], sie" : [sie] "=r"(sie));
    return sie;
}
inline void RiscV::w_sie(uint64 sie)
{
    __asm__ volatile ("csrw sie, %[sie]" : : [sie] "r"(sie));
}
inline void RiscV::ms_sstatus(uint64 mask)
{
    __asm__ volatile ("csrs sstatus, %[mask]" : : [mask] "r"(mask));
}

inline void RiscV::mc_sstatus(uint64 mask)
{
    __asm__ volatile ("csrc sstatus, %[mask]" : : [mask] "r"(mask));
}

inline uint64 RiscV::r_sstatus()
{
    uint64 volatile sstatus;
    __asm__ volatile ("csrr %[sstatus], sstatus" : [sstatus] "=r"(sstatus));
    return sstatus;
}

inline void RiscV::w_sstatus(uint64 sstatus)
{
    __asm__ volatile ("csrw sstatus, %[sstatus]" : : [sstatus] "r"(sstatus));
}
inline uint64 RiscV::r_sp()
{
    uint64 volatile sp;
    __asm__ volatile ("mv %[dst], a0":[dst]"=r"(sp));
    return sp;
}

inline void RiscV::w_sp(uint64 sp)
{
    __asm__ volatile ("mv sp, %[src]": : [src]"r"(sp));
}

inline uint64 RiscV::r_a0() {
    uint64 volatile val;
    __asm__ volatile ("mv %[dst], a0":[dst]"=r"(val));
    return val;
}

inline void RiscV::w_a0(uint64 val) {
    __asm__ volatile ("mv a0, %[src]": : [src]"r"(val));
}

inline uint64 RiscV::r_a1() {
    uint64 volatile val;
    __asm__ volatile ("mv %[dst], a1":[dst]"=r"(val));
    return val;
}

inline void RiscV::w_a1(uint64 val) {
    __asm__ volatile ("mv a1, %[src]": : [src]"r"(val));
}

inline uint64 RiscV::r_a2() {
    uint64 volatile val;
    __asm__ volatile ("mv %[dst], a2":[dst]"=r"(val));
    return val;
}

inline void RiscV::w_a2(uint64 val) {
    __asm__ volatile ("mv a2, %[src]": : [src]"r"(val));
}

inline uint64 RiscV::r_a3() {
    uint64 volatile val;
    __asm__ volatile ("mv %[dst], a3":[dst]"=r"(val));
    return val;
}

inline void RiscV::w_a3(uint64 val) {
    __asm__ volatile ("mv a3, %[src]": : [src]"r"(val));
}

inline uint64 RiscV::r_a4() {
    uint64 volatile val;
    __asm__ volatile ("mv %[dst], a4":[dst]"=r"(val));
    return val;
}
inline void RiscV::w_a4(uint64 val) {
    __asm__ volatile ("mv a4, %[src]": : [src]"r"(val));
}
#endif //OS1_VEZBE07_RISCV_CONTEXT_SWITCH_1_SYNCHRONOUS_RISCV_HPP
