#ifndef OS1_VEZBE07_RISCV_CONTEXT_SWITCH_1_SYNCHRONOUS_CCB_HPP
#define OS1_VEZBE07_RISCV_CONTEXT_SWITCH_1_SYNCHRONOUS_CCB_HPP

#include "../lib/hw.h"
#include "scheduler.hpp"
#include "vector.hpp"

class _thread{
public:
    using Body = void (*)(void*);

    ~_thread() { delete[] (stack-DEFAULT_STACK_SIZE+1); }

    bool isFinished() const { return finished; }

    void setFinished(bool value) { finished = value; }

    void block() { blocked = true;}

    void unblock() { blocked = false;}

    void setSleeping(bool x) { sleeping = x;}

    bool isBlocked() const { return blocked;}

    bool isSleeping() const { return sleeping;}

    bool isPeriodic() const {return periodicThread;}

    void setPeriodic(bool b) {periodicThread = b;}

    void incrementTimeSlice();

    uint64 getCurrentTimeSlice() const {return currentTimeSlice;}
    uint64 getMaxTimeSlice() const {return maxTimeSlice;}

    static uint64 create_thread(_thread **handle, Body body, void *arg, uint64 *sp);

    static void yield();

    static uint64 exit();

    static _thread *running;

    static void addSleepQueue(_thread *thr);

    static int removeZerosSleepQueue();

    static int removeFromSleepQueue(_thread* thr);

    static int updateSleepQueueTimes();

    static void join(_thread *thr);

    static uint64 sleep(uint64 time);

    static _thread *idle;

    int supervisorModeDepth = 0;

    static void print_sleep();

private:
    _thread(Body body, void *arg, uint64 *sp) :
            body(body),
            arg(arg),
            stack(sp),
            context({(uint64)&thread_wrapper, (uint64)sp}),
            finished(false),
            blocked(false),
            sleeping(false),
            periodicThread(false),
            currentTimeSlice(0),
            sleepTimeLeft(0),
            maxTimeSlice(DEFAULT_TIME_SLICE),
            prevSleeping(nullptr),
            nextSleeping(nullptr)
    {
        if (body != nullptr) { Scheduler::putFirst(this);}
    }

    struct Context{
        uint64 ra;
        uint64 sp;
    };

    Body body;
    void *arg;
    uint64 *stack;
    Context context;
    bool finished;
    bool blocked;
    bool sleeping;
    bool periodicThread;
    uint64 currentTimeSlice;
    time_t sleepTimeLeft;
    uint64 maxTimeSlice;

    _thread *prevSleeping;
    _thread *nextSleeping;
    static _thread *sleepQueueStart;
    static _thread *sleepQueueEnd;

    vector <_thread*> blockingWithJoin{};

    static void contextSwitch(Context *oldContext, Context *runningContext);

    static void dispatch();

    static void thread_wrapper();
};

#endif //OS1_VEZBE07_RISCV_CONTEXT_SWITCH_1_SYNCHRONOUS_CCB_HPP
