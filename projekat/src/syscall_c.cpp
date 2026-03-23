#include "../h/syscall_c.h"


void *mem_alloc(size_t size){


    __asm__ volatile("mv a1, %0" :: "r"(size));
    __asm__ volatile("li a0, 0x01"); // Syscall kod za alokaciju

    __asm__ volatile("ecall");

    void* allocatedMem;
    __asm__ volatile("mv %0, a0" : "=r"(allocatedMem));
    return allocatedMem;

}
int mem_free(void *ptr){
    __asm__ volatile("mv a1, %0" :: "r"(ptr));
    __asm__ volatile("li a0, 0x02"); // Syscall kod za oslobađanje
    __asm__ volatile("ecall");

    uint64 result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return (int)result;
}

size_t mem_get_free_space(){
    __asm__ volatile("li a0, 0x03");
    __asm__ volatile("ecall");

    uint64 result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return (size_t)result;
}

size_t mem_get_largest_free_block(){
    __asm__ volatile("li a0, 0x04");
    __asm__ volatile("ecall");

    uint64 result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return (size_t)result;
}


int thread_create (thread_t* handle,void(*start_routine)(void*),void* arg){
    __asm__ volatile("mv a7, %0" :: "r"(arg));
    __asm__ volatile("mv a2, %0" :: "r"(start_routine));
    __asm__ volatile("mv a1, %0" :: "r"(handle));
    __asm__ volatile("li a0, 0x11"); // Syscall kod za kreiranje niti
    __asm__ volatile("ecall");

    uint64 threadID;
    __asm__ __volatile__("mv %0, a0" : "=r"(threadID));
    return (int)threadID;
}

int thread_create_nostart ( thread_t* handle, void ( *start_routine ) ( void* ), void* arg ) {
    uint64 ret;

    __asm__ volatile ( "mv a7, %0" : : "r"( arg ) );
    __asm__ volatile ( "mv a2, %0" : : "r"( start_routine ) );
    __asm__ volatile ( "mv a1, %0" : : "r"( handle ) );
    __asm__ volatile ( "li a0, 0x15" );

    __asm__ volatile ( "ecall" );

    __asm__ volatile ( "mv %0, a0" : "=r"( ret ) );

    return (int)ret;
}

int thread_exit (){
    __asm__ volatile("li a0, 0x12"); // Syscall kod za izlaz iz niti
    __asm__ volatile("ecall");

    uint64 result;
    __asm__ __volatile__("mv %0, a0" : "=r"(result));
    return (int)result;
}

void thread_dispatch (){
    __asm__ volatile("li a0, 0x13"); // Syscall kod za prekid trenutne niti
    __asm__ volatile("ecall");

}

int thread_start(TCB* thread ) {
    __asm__ volatile ( "mv a1, %0" : : "r"(thread) );
    __asm__ volatile ( "li a0, 0x14" );
    __asm__ volatile ( "ecall" );

    uint64 ret_value;
    __asm__ volatile("mv %0, a0" : "=r"(ret_value));
    return (int)ret_value;
}

int sem_open (sem_t* handle,unsigned init){
    __asm__ volatile("mv a2, %0" :: "r"(init));
    __asm__ volatile("mv a1, %0" :: "r"(handle));
    __asm__ volatile("li a0, 0x21"); // Syscall kod za otvaranje semafora
    __asm__ volatile("ecall");

    uint64 semID;
    __asm__ volatile("mv %0, a0" : "=r"(semID));
    return (int)semID;
}

int sem_close (sem_t handle){
    if (handle == nullptr) {
        return -1;
    }
    __asm__ volatile("mv a1, %0" :: "r"(handle));
    __asm__ volatile("li a0, 0x22"); // Syscall kod za zatvaranje semafora
    __asm__ volatile("ecall");

    uint64 result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return (int)result;
}

int sem_wait (sem_t id){
    if (id == nullptr) {
        return -1;
    }
    __asm__ volatile("mv a1, %0" :: "r"(id));
    __asm__ volatile("li a0, 0x23"); // Syscall kod za čekanje na semafor
    __asm__ volatile("ecall");

    uint64  result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return (int)result;
}

int sem_signal (sem_t id){
    if (id == nullptr) {
        return -1;
    }
    __asm__ volatile("mv a1, %0" :: "r"(id));
    __asm__ volatile("li a0, 0x24"); // Syscall kod za signalizaciju semafora
    __asm__ volatile("ecall");

    uint64 result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return (int)result;
}

int time_sleep (time_t time){return 0;}

char getc (){
    __asm__ volatile("li a0, 0x41");
    __asm__ volatile("ecall");

    uint64 ret_value;
    __asm__ volatile("mv %0, a0" : "=r"(ret_value));

    return (char)ret_value;

}

void putc (char c){
    __asm__ volatile ("mv a1, %0" : : "r" (c));
    __asm__ volatile("li a0, 0x42");
    __asm__ volatile("ecall");
}




