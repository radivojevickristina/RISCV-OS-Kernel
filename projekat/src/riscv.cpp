#include "../h/riscv.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/sem.hpp"
#include "../lib/console.h"

void Riscv::popSppSpie(){
    Riscv::mc_sstatus(Riscv::SSTATUS_SPP);
    __asm__ volatile("csrw sepc, ra");
    __asm__ volatile("sret");
}

void Riscv::handleSupervisorTrap(){

    uint64 scause = r_scause();

    if(scause == 0x0000000000000008UL || scause==0x0000000000000009UL) {

        uint64 volatile sss = r_sepc() + 4;
        uint64 volatile sstatus = r_sstatus();
        size_t function_code;
        __asm__ volatile("mv %0, a0" : "=r" (function_code));

        if(function_code==0x01){
            void *ptr;
            size_t size = 0;
            __asm__ volatile("mv %0, a1" : "=r" (size));
            ptr = MemoryAllocator::getInstance().mem_alloc(size);

            __asm__ volatile("mv a0, %0":: "r"(ptr));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x02){
            void *ptr;
            uint64 ret = 0;
            __asm__ volatile("mv %0, a1" : "=r" (ptr));
            ret = MemoryAllocator::getInstance().mem_free(ptr);

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x03){
            uint64 ret = 0;
            ret = MemoryAllocator::getInstance().mem_get_free_space();

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x04){
            uint64 ret = 0;
            ret = MemoryAllocator::getInstance().mem_get_largest_free_block();

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x11){
            thread_t* handle;
            Body body;
            void* args;
            uint64 ret = 0;
            __asm__ volatile("mv %0, a1" : "=r" (handle));
            __asm__ volatile("mv %0, a2" : "=r" (body));
            __asm__ volatile("mv %0, a7" : "=r" (args));
            ret = TCB::createThread(handle, body, args);

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");

        }else if(function_code==0x12){
            uint64 ret = 0;
            ret = TCB::exit();

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x14){
            TCB* thread;
            __asm__ volatile ( "mv %0, a1" : "=r"(thread) );

            TCB::start( thread );
            uint64 ret = 0;

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x13){
            TCB::dispatch();
        } else if(function_code==0x15) {
            void* args;
            Body body;
            thread_t* thread;
            uint64 ret = 0;
            __asm__ volatile ( "mv %0, a1" : "=r"( thread ) );
            __asm__ volatile ( "mv %0, a2" : "=r"( body ) );
            __asm__ volatile ( "mv %0, a7" : "=r"( args ) );

            ret = TCB::createThread_nostart( thread, body, args);


            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");

        }else if(function_code==0x21){
            Sem** handle;
            unsigned init;
            uint64 ret = 0;
            __asm__ volatile("mv %0, a1" : "=r" (handle));
            __asm__ volatile("mv %0, a2" : "=r" (init));
            ret = Sem::open(handle, init);

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x22){
            Sem* handle;
            uint64 ret = 0;
            __asm__ volatile("mv %0, a1" : "=r" (handle));
            ret = Sem::close(handle);

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x23){
            Sem* handle;
            uint64 ret = 0;
            __asm__ volatile("mv %0, a1" : "=r" (handle));
            ret = Sem::wait(handle);

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x24){
            Sem* handle;
            uint64 ret = 0;
            __asm__ volatile("mv %0, a1" : "=r" (handle));
            ret = Sem::signal(handle);

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x41){
            char ret;

            ret = __getc();

            __asm__ volatile("mv a0, %0":: "r"(ret));
            __asm__ volatile("sd a0, 10*8(fp)");
        }else if(function_code==0x42){
            char c;

            __asm__ volatile("mv %0, a1" : "=r" (c));
            __putc(c);
        }else{
            printS("ERROR: INVALID OPERATION CODE");
        }
        w_sstatus(sstatus);
        w_sepc(sss);

    }else if(scause == 0x8000000000000009UL) {
        console_handler();
    }
    else if(scause == 0x8000000000000001UL) {
        mc_sip(SIP_SSIP);
    }
    else{
        printS("----------------------------\n");
        printS("ERROR\nscause:");
        printI(scause);
        printS("\nsepc:");
        printI(r_sepc());
        printS("\nstval:");
        printI(r_stval());
        printS("\n");
        printS("----------------------------\n");

    }
}

void Riscv::handleConsoleInterrupt() {
    console_handler();
}
