.extern _ZN4Trap13handleSyscallEmPvS0_S0_S0_
.extern _ZN4Trap11handleTimerEv
.extern _ZN4Trap14handleKeyboardEv
.extern _ZN4Trap16handleexceptionsEv

.extern _ZN4Trap6W_SWTSEb
.extern _ZN4Trap6R_SWTSEv

.align 4
.global _ZN4Trap14supervisorTrapEv
.type _ZN4Trap14supervisorTrapEv, @function
_ZN4Trap14supervisorTrapEv:

    addi sp, sp, -256
    .irp index, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    sd x\index, \index * 8(sp)
    .endr

    csrr a6, scause
    li a5, 0x0000000000000008
    beq a6, a5, p1
    li a5, 0x0000000000000009
    beq a6, a5, p1
    li a5, 0x8000000000000001
    beq a6, a5, p2
    li a5, 0x8000000000000009
    beq a6, a5, p3
    j p4

    p1: call _ZN4Trap13handleSyscallEmPvS0_S0_S0_
    j PopRetA0
    p2: call _ZN4Trap11handleTimerEv
    j PopALL
    p3: call _ZN4Trap14handleKeyboardEv
    j PopALL
    p4: call _ZN4Trap16handleExceptionsEv
    j PopALL

    PopRetA0:
    .irp index, 0,1,2,3,4,5,6,7,8,9,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    ld x\index, \index * 8(sp)
    .endr
    addi sp, sp, 256
    sret
    PopALL:
    .irp index, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    ld x\index, \index * 8(sp)
    .endr
    addi sp, sp, 256
    sret

.global _ZN5RiscV14switch_to_userEv
.type _ZN5RiscV14switch_to_userEv, @function
_ZN5RiscV14switch_to_userEv:
    csrw sepc, ra
    sret

.global _ZN5RiscV20switch_to_supervisorEv
.type _ZN5RiscV20switch_to_supervisorEv, @function
_ZN5RiscV20switch_to_supervisorEv:
    li a0, 0x1
    call _ZN4Trap6W_SWTSEb
    ecall
    li a0, 0x0
    call _ZN4Trap6W_SWTSEb
    ret