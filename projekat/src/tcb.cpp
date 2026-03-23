#include "../h/tcb.hpp"
#include "../h/riscv.hpp"

TCB *TCB::running = nullptr;
int TCB::ID = 0;

//uint64 TCB::timeSliceCounter = 0;
TCB::TCB( Body body, void* arg) :
        body(body),
        stack(body != nullptr ? new uint64[STACK_SIZE] : nullptr),
        context({body != nullptr ? (uint64) thread_wrapper : 0,body != nullptr ? (uint64) &stack[STACK_SIZE] : 0}),
        //timeSlice(timeSlice),
        arg(arg),
        finished(false),
        blocked(false),
        started(false)
{
    indeksNiti = TCB::ID++;
}

int TCB::createThread(thread_t *handle, Body body, void *arg)
{
    *handle = new TCB(body, arg);
    if(*handle == nullptr)  return -1;
    if(body!= nullptr) {
        (*handle)->set_started(true);
        Scheduler::put(*handle);
    }
    return (*handle)->indeksNiti;
}

int TCB::createThread_nostart(thread_t* handle, Body body1, void* arg){
    *handle =  new TCB(body1, arg);
    if(*handle == nullptr) return -1;
    return (*handle)->indeksNiti;
}

int TCB::start(thread_t thread){
    if(thread->is_started()) return -1;
    thread->set_started(true);
    if(thread->body != nullptr) Scheduler::put(thread);
    return 0;
}

void TCB::yield()
{
    __asm__ volatile("li a0, 0x13");
    __asm__ volatile ("ecall");
}

void TCB::dispatch()
{
    TCB* old = running;
    if(old != nullptr && !old->isFinished() && !old->isBlocked()){
        Scheduler::put(old);
    }
    running = Scheduler::get();
    contextSwitch(&old->context,&running->context);
}

int TCB::exit() {
    TCB::running->setFinished(true);
    TCB::yield();
    return 0;
}

void TCB::thread_wrapper()
{
    Riscv::popSppSpie();
    running->body(running->arg);
    running->setFinished(true);
    yield();
}