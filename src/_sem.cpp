#include "../h/_sem.hpp"
#include "../h/print.hpp"
#include "../lib/console.h"
uint64 _sem::create_semaphore(_sem** handle, uint32 initial_value){
    _sem* created_semaphore = new _sem(initial_value);
    if (handle != nullptr) *handle = created_semaphore;
    else return -1;
    return 0;
}

void _sem::block(){
    _thread::running->block();
    blocked_threads.addLast(_thread::running);
    _thread::yield();
}

void _sem::unblock(){
    _thread* unblocked_thread = blocked_threads.removeFirst();
    unblocked_thread->unblock();
    if(!unblocked_thread->isSleeping())Scheduler::put(unblocked_thread);
    else{
        _thread::removeFromSleepQueue(unblocked_thread);
    }
}
int _sem::wait(){
    if (--this->val < 0) block();
    if(is_closed) {return -1;}
    return 0;
}
int _sem::signal(){
    if (++this->val <= 0) this->unblock();
    return 0;
}
int _sem::timedWait(time_t timeout) {
    if (this->val > 0) {
        this->val--;
        return 0;
    }
    this->val--;
    _thread::running->block();
    blocked_threads.addLast(_thread::running);
    _thread::sleep(timeout);
    if (blocked_threads.is_in_list(_thread::running)) {
        blocked_threads.remove(_thread::running);
        this->val++;
        return -2;
    }
    else {
        if(is_closed) return -1;
        return 0;
    }
}
int _sem::tryWait() {
    if(this->val <= 0) return -1;
    else this->val--;
    if(this->val == 0) return 0;
    return 1;
}
void _sem::close(){
    is_closed = true;
    while (this->blocked_threads.peekFirst() != nullptr){
        _thread* unblocked_thread = blocked_threads.removeFirst();
        unblocked_thread->unblock();
        if(unblocked_thread->isSleeping())_thread::removeFromSleepQueue(unblocked_thread);
        Scheduler::put(unblocked_thread);
    }
}