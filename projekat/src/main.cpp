#include "../h/syscall_cpp.hpp"
#include "../h/riscv.hpp"

extern void userMain();

int main()

{
    TCB *thread[2];
    Riscv::w_stvec((uint64) &Riscv::supervisorTrap);
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);
    thread_create(&thread[0],nullptr, nullptr);
    TCB::running = thread[0];


    TCB::createThread(&thread[1], reinterpret_cast<void (*)(void *)>(userMain), nullptr);

    while(!thread[1]->isFinished()) {
        thread_dispatch();
    }

    delete thread[1];

    return 0;
}
 /*
#include "../h/syscall_cpp.hpp"
#include "../h/print.hpp"
int main() {
    MemoryAllocator& allocator = MemoryAllocator::getInstance();
    printS("Ukupno slobodno pre alokacija: \n");
    printI(allocator.mem_get_free_space());
    printS("B \n");

    printS("Najveci slobodni blok pre alokacija: \n");
    printI(allocator.mem_get_largest_free_block() );
    printS("B \n");

    void* a = allocator.mem_alloc(100);
    allocator.mem_alloc(200);

    printS("Ukupno slobodno posle alokacija: \n");
    printI(allocator.mem_get_free_space());
    printS("B \n");

    printS("Najveci slobodni blok posle alokacija: \n");
    printI(allocator.mem_get_largest_free_block() );
    printS("B \n");

    allocator.mem_free(a);

    printS("Ukupno slobodno posle oslobadjanja prvog bloka: \n");
    printI(allocator.mem_get_free_space());
    printS("B \n");

    printS("Najveci slobodni blok posle oslobadjanja prvog bloka: \n");
    printI(allocator.mem_get_largest_free_block() );
    printS("B \n");



    return 0;
}
*/