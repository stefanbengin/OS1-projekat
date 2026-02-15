//
// Created by marko on 20.4.22..
//

#include "../h/_thread.hpp"
#include "../h/RiscV.hpp"


#include "../h/syscall_c.hpp"
#include "../h/print.hpp"
_thread *_thread::running = nullptr;
_thread *_thread::sleepQueueStart = nullptr;
_thread *_thread::sleepQueueEnd = nullptr;
_thread *_thread::idle = nullptr;

uint64 _thread::create_thread(_thread **handle, Body body, void *arg, uint64 *sp)
{
    *handle = new _thread(body, arg, sp);
    if(body != nullptr) yield();
    return 0;
}
void _thread::yield()
{
    RiscV::pushRegisters();
    _thread::dispatch();
    RiscV::popRegisters();
}
void _thread::dispatch()
{
    _thread *old = running;
    bool sch_empty = Scheduler::isEmpty();
    if (!old->isFinished() && !old->isBlocked() && !old->isSleeping()) { Scheduler::put(old); }
    if(sch_empty) running = _thread::idle;
    else running = Scheduler::get();

    _thread::contextSwitch(&old->context, &running->context);

    _thread *thr;
    while(_thread::running->blockingWithJoin.size() > 0){
        thr = _thread::running->blockingWithJoin.pop_back();
        if(thr->isSleeping()) removeFromSleepQueue(thr);
    }
    if(running->supervisorModeDepth == 1) RiscV::w_sstatus(0x0);
}
uint64 _thread::exit()
{
    if(Scheduler::isEmpty()) return -1;
    running->setFinished(true);
    yield();
    return 0;
}
void _thread::thread_wrapper() {
    RiscV::switch_to_user();
    running->body(running->arg);
    thread_exit();
}
void _thread::incrementTimeSlice() {
    if(currentTimeSlice >= maxTimeSlice) {
       currentTimeSlice = 0;
    }
    else currentTimeSlice++;
}
void _thread::print_sleep(){
    static int i = 0;print((uint64)i);i++;
    print("_POCETAK:\n");

    print((uint64)_thread::sleepQueueStart); print(" je start\n");
    print((uint64)_thread::sleepQueueEnd); print(" je end\n");

    for(_thread *t = _thread::running->sleepQueueStart; t != nullptr; t = t->nextSleeping){
        print((uint64)t->prevSleeping);print("     ");
        print((uint64)t);print("     ");
        print((uint64)t->nextSleeping);print("\n");

    }
    print("KRAJ\n");
};
void _thread::addSleepQueue(_thread *thr){
    if(_thread::sleepQueueStart == nullptr){
        _thread::sleepQueueStart = thr;
        _thread::sleepQueueEnd = thr;
        return;
    }
    _thread *t = _thread::sleepQueueStart;
    for(; t != nullptr; t = t->nextSleeping){
        if(thr->sleepTimeLeft < t->sleepTimeLeft) break;
        thr->sleepTimeLeft = thr->sleepTimeLeft - t->sleepTimeLeft;
    }
    if(t == nullptr) {
        _thread::sleepQueueEnd->nextSleeping = thr;
        thr->prevSleeping = _thread::sleepQueueEnd;
        _thread::sleepQueueEnd = thr;
    }
    else {
        thr->prevSleeping = t->prevSleeping;
        thr->nextSleeping = t;
        if(thr->prevSleeping)thr->prevSleeping->nextSleeping = thr;
        if(thr->nextSleeping)thr->nextSleeping->prevSleeping = thr;
        if(t == _thread::sleepQueueStart) _thread::sleepQueueStart = thr;
    }
    /*
    for(; t != nullptr; t = t->nextSleeping){
        t->sleepTimeLeft = t->sleepTimeLeft - thr->sleepTimeLeft;
    }*/
    if(t != nullptr) t->sleepTimeLeft = t->sleepTimeLeft - thr->sleepTimeLeft;
}
int _thread::removeFromSleepQueue(_thread* thr){
    if(!thr->prevSleeping && !thr->nextSleeping && sleepQueueStart != thr && sleepQueueEnd != thr) return -1;
    _thread *prv = thr->prevSleeping, *nxt = thr->nextSleeping;
    if(nxt != nullptr) nxt->sleepTimeLeft = nxt->sleepTimeLeft + thr->sleepTimeLeft;
    thr->sleepTimeLeft = 0;
    if(nxt) nxt->prevSleeping = prv;
    if(prv) prv->nextSleeping = nxt;
    if(thr == _thread::sleepQueueStart) sleepQueueStart = nxt;
    if(thr == _thread::sleepQueueEnd) sleepQueueEnd = prv;
    thr->nextSleeping = nullptr;
    thr->prevSleeping = nullptr;
    thr->setSleeping(false);
    thr->unblock();
    Scheduler::putFirst(thr);
    return 1;
}
int _thread::removeZerosSleepQueue(){
    int ret_val = 0;
    while(sleepQueueStart && sleepQueueStart->sleepTimeLeft <= 0) ret_val += removeFromSleepQueue(_thread::sleepQueueStart);
    return ret_val - (ret_val == 0);
    /*
    _thread *old_start, *new_start;
    while(_thread::sleepQueueStart != nullptr && _thread::sleepQueueStart->sleepTimeLeft <= 0){
        old_start = _thread::sleepQueueStart;
        new_start = old_start->nextSleeping;
        _thread::sleepQueueStart = new_start;
        if(new_start)new_start->prevSleeping = nullptr;
        old_start->nextSleeping = nullptr;
        old_start->setSleeping(false);
        Scheduler::putFirst(old_start);
    }
    if(_thread::sleepQueueStart == nullptr) _thread::sleepQueueEnd = nullptr;
    */
}
int _thread::updateSleepQueueTimes(){
    if(_thread::sleepQueueStart == nullptr) return -1;
    if(_thread::sleepQueueStart->sleepTimeLeft > 0) {_thread::sleepQueueStart->sleepTimeLeft--; return 0;}
    else return _thread::removeZerosSleepQueue();
}
uint64 _thread::sleep(time_t time){
    if(time <= 0) return -1;
    _thread::running->setSleeping(true);
    _thread::running->sleepTimeLeft = time;
    _thread::addSleepQueue(_thread::running);
    _thread::yield();
    return 0;
}
void _thread::join(_thread *thr) {
    thr->blockingWithJoin.push_back(_thread::running);
    _thread::sleep(999999999);
}
