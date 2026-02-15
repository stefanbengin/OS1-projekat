#include "../h/_sem.hpp"
#include "../h/Console.hpp"
IOBuffer IO::Input{};
IOBuffer IO::Output{};

void IOBuffer::init() {
    this->buffer.init();
    _sem::create_semaphore(&this->empty, 0);
}

void IOBuffer::put(char c) {
    this->buffer.put(c);
    this->empty->_sem::signal();
}

char IOBuffer::get() {
    this->empty->_sem::wait();
    //this->empty->_sem::timedWait(10000000);
    char ret = this->buffer.get();
    return ret;
}

void IO::init() {
    Input.init();
    Output.init();
}

char IO::_getc() {
    return Input.get();
}

void IO::_putc(char c) {
    Output.put(c);
}
