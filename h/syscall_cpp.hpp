#ifndef _syscall_cpp
#define _syscall_cpp
#include "syscall_c.hpp"

void* operator new(size_t);
void operator delete(void*);

class Thread{
    friend class ThreadRunWrapper;
public:
    Thread(void (* body)(void*), void* arg);
    virtual ~Thread();

    int start();

    static void dispatch();
    static int sleep(time_t);

protected:
    Thread();
    virtual void run(){}

private:
    thread_t myHandle;
    void (*body)(void*); void* arg;
};

class Semaphore{
public:
    Semaphore(unsigned init = 1);
    virtual ~Semaphore();
    int wait();
    int signal();
    int timed_Wait(time_t);
    int tryWait();

private:
    sem_t myHandle;
};
class PeriodicThreadWrapper;

class PeriodicThread : public Thread{
    friend class PeriodicThreadWrapper;
public:
    void terminate();
protected:
    PeriodicThread(time_t period);
    virtual void periodicActivation(){}
private:
    time_t period;
    void run() {
        while(this->period != 0){
            this->periodicActivation();
            time_sleep((uint64)this->period);
        }
        //thread_exit();
    }
};
class Console{
public:
    static char getc();
    static void putc(char);
};

#endif