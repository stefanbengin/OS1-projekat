#include "../h/syscall_cpp.hpp"
#include "../h/_thread.hpp"
#include "../h/_sem.hpp"
void* operator new(size_t size);
void operator delete(void* chunk);
class PeriodicThreadWrapper{
public:
    static void run(void* pt){
        PeriodicThread *periodicThread = (PeriodicThread*)pt;
        while(periodicThread->period != 0){
            periodicThread->periodicActivation();
            time_sleep((uint64)periodicThread->period);
        }
        //thread_exit();
    }
};
class ThreadRunWrapper{
public:
    static void start(void* thr) {
        Thread* thread = (Thread*)thr;
        thread->run();
        thread_exit();
    }
};
Thread::Thread(void (* body)(void*), void* arg){
    this->body = body;
    this->arg = arg;
    this->myHandle = nullptr;
}

Thread::~Thread(){
    delete myHandle;
}
int Thread::start(){
    if(this->body == nullptr) this->body = (void(*)(void*))&ThreadRunWrapper::start;
    if(this->arg == nullptr) this->arg = this;
    return thread_create(&myHandle, this->body, this->arg);
}

void Thread::dispatch(){
   thread_dispatch();
}
Thread::Thread()
{
    this->myHandle = nullptr;
    this->body = nullptr;
    this->arg  = nullptr;
}
int Thread::sleep(time_t time){
    return time_sleep(time);
}
PeriodicThread::PeriodicThread(time_t period):Thread(){
    this->period = period;
    this->start();
}
void PeriodicThread::terminate(){
    period = 0;
}
Semaphore::Semaphore(unsigned int init){
    sem_open(&myHandle, init);
}

Semaphore::~Semaphore(){
    sem_close(myHandle);
}

int Semaphore::wait(){
    return sem_wait(this->myHandle);
}
int Semaphore::signal(){
    return sem_signal(this->myHandle);
}
int Semaphore::timed_Wait(time_t timeout) {
    return sem_timedwait(this->myHandle, timeout);
}
int Semaphore::tryWait() {
    return sem_trywait(this->myHandle);
}

char Console::getc(){
    return ::getc();
}
void Console::putc(char c){
    ::putc(c);
}