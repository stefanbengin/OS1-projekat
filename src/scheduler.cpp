//
// Created by marko on 20.4.22..
//

#include "../h/scheduler.hpp"

List<_thread> Scheduler::readyCoroutineQueue;

_thread *Scheduler::get()
{
    return readyCoroutineQueue.removeFirst();
}

void Scheduler::put(_thread *ccb)
{
    readyCoroutineQueue.addLast(ccb);
}
void Scheduler::putFirst(_thread *ccb)
{
    readyCoroutineQueue.addFirst(ccb);
}
bool Scheduler::isEmpty() {
    if(readyCoroutineQueue.peekFirst() != nullptr) return false;
    return true;
}