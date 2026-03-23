#include "../h/scheduler.hpp"

List<TCB> Scheduler::threads;

TCB *Scheduler::get()
{
    return threads.removeFirst();
}

void Scheduler::put(TCB *tcb)
{
    threads.addLast(tcb);
}