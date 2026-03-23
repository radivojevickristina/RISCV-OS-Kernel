#ifndef SYSCALL_CPP_HPP
#define SYSCALL_CPP_HPP
#include "../h/syscall_c.h"
#include "../h/sem.hpp"

void* operator new(size_t);
void* operator new[](size_t);

void operator delete(void*) noexcept;
void operator delete[] (void* ptr) noexcept;

class Thread {
    //   typedef Thread* thread_t;
public:
    Thread(void (*body)(void*), void* arg);
    virtual ~Thread();

    int start();

    static void dispatch();
    static int sleep(time_t time){return 1;}

    thread_t getMyHandle();

protected:
    Thread();
    virtual void run(){}

private:
    thread_t myHandle;
    void (*body)(void*);
    void* arg;
    static void threadWrapper(void* thread) {
        if(thread) {
            ((Thread*)thread)->run();
        }
    }
};


class Semaphore {
    // typedef Sem* sem_t;
public:
    Semaphore(unsigned init = 1);
    virtual ~Semaphore();

    int wait();
    int signal();


private:
    sem_t myHandle;
};

class Console {
public:
    static char getc ();
    static void putc (char);
};

#endif