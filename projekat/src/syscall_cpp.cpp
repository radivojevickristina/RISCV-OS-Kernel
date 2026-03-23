#include "../h/syscall_cpp.hpp"

void* operator new(size_t size){
    return mem_alloc(size);
}

void* operator new[](size_t size){
    return mem_alloc(size);
}

void operator delete(void* ptr) noexcept{
mem_free(ptr);
}

void operator delete[] (void* ptr) noexcept{
mem_free(ptr);
}

Thread::Thread(void (*body)(void*), void* arg){
    thread_create(&myHandle, body, arg);
}

Thread::~Thread(){
    delete myHandle;
}

int Thread::start(){
    return thread_start(this->myHandle);
}

void Thread::dispatch(){
    thread_dispatch();
}

Thread::Thread() {
    thread_create_nostart( &myHandle, &threadWrapper, this );
}

thread_t Thread::getMyHandle() {
    if(myHandle){
        return this->myHandle;
    }
    return nullptr;
}

Semaphore::Semaphore(unsigned init){
    sem_open(&this->myHandle,init);
}

Semaphore::~Semaphore(){
    sem_close(myHandle);
}

int Semaphore::wait(){
    return sem_wait(myHandle);
}
int Semaphore::signal(){
    return sem_signal(myHandle);
}

char Console::getc (){
    return getc();
}
void Console::putc (char c){
    putc(c);
}
