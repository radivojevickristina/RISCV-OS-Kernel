#ifndef TCB_HPP
#define TCB_HPP
#include "../h/scheduler.hpp"

typedef TCB* thread_t;
using Body = void (*) (void*);
class TCB
{
public:
    ~TCB() { delete[] stack; }

    bool isFinished() const { return finished; }

    void setFinished(bool value) { finished = value; }

    bool isBlocked() const { return blocked; }

    void setBlocked(bool value) { blocked = value; }

    bool is_started(){return started;}

    void set_started(bool b){started=b;}

    //uint64 getTimeSlice() const { return timeSlice; }

    //using Body = void (*)(void*);

    static int createThread(thread_t* handle,Body body, void *arg);
    static int createThread_nostart(thread_t*, Body, void*);

    static void yield();

    static int start(thread_t tcb);

    static int exit();
    static void dispatch();

    static TCB *running;

private:
    TCB( Body body, void* arg) ;

    struct Context
    {
        uint64 ra;
        uint64 sp;
    };

    Body body;
    uint64 *stack;
    Context context;
    //uint64 timeSlice;
    void* arg;
    bool finished;
    bool blocked;
    bool started;

    static int ID;
    int indeksNiti;

    friend class Riscv;

    static void thread_wrapper();

    static void contextSwitch(Context *oldContext, Context *runningContext);


    //static uint64 timeSliceCounter;

    static uint64 constexpr STACK_SIZE = 1024;
    //static uint64 constexpr TIME_SLICE = 2;
};

#endif