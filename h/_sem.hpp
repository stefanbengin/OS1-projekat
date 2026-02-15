#ifndef PROJECT_BASE_SEM_HPP
#define PROJECT_BASE_SEM_HPP
#include "../lib/hw.h"
#include "../h/_thread.hpp"
class _sem
{
public:
    static uint64 create_semaphore(_sem** handle, uint32 initial_value = 1);
    void close();
    int wait();
    int signal();
    int timedWait(time_t timeout);
    int tryWait();
    long value() const{
        return val;
    };
protected:
    void block();
    void unblock();
private:
    //initial value must be >= 0
    explicit _sem(uint32 initial_value) : val(initial_value){}
    int val;
    bool is_closed = false;
    List<_thread> blocked_threads;
};
#endif