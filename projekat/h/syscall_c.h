#ifndef SYSCALL_C_H
#define SYSCALL_C_H
#include "../h/MemoryAllocator.hpp"

void* mem_alloc(size_t size);

int mem_free(void* ptr);

size_t mem_get_largest_free_block();

size_t mem_get_free_space() ;


class TCB;

typedef TCB* thread_t;

int thread_create (thread_t* handle,void(*start_routine)(void*),void* arg);

int thread_exit ();

void thread_dispatch ();

int thread_start( TCB* thread );

int thread_create_nostart ( thread_t* handle, void ( *start_routine ) ( void* ), void* arg );

class Sem;

typedef Sem* sem_t;

int sem_open(sem_t* handle, unsigned init);

int sem_close(sem_t handle);

int sem_wait(sem_t id);

int sem_signal(sem_t id);

typedef unsigned long time_t;
int time_sleep (time_t);

char getc();

void putc(char c);

#endif
