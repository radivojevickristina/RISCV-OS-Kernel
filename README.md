# Small OS Kernel for RISC-V

A small operating system kernel for the RISC-V processor, written in C++ and RISC-V assembly. It runs without any other operating system underneath, in the QEMU emulator.

I made it for the Operating Systems 1 course at the University of Belgrade, School of Electrical Engineering.

## What the kernel does

- **Memory allocation.** `mem_alloc` and `mem_free` manage memory in blocks. The allocator keeps a list of free blocks and uses the first block that is big enough (first fit). When memory is freed, neighbouring free blocks are joined into one.
- **Threads.** Threads can be created, started, paused (`thread_dispatch`) and ended. The scheduler keeps ready threads in a FIFO queue. Switching between threads is written in assembly (`contextSwitch.S`).
- **Semaphores.** `sem_open`, `sem_wait`, `sem_signal` and `sem_close`. A thread that waits on a semaphore is blocked until another thread signals.
- **System calls.** User code calls the kernel with the `ecall` instruction. The trap handler (`supervisorTrap.S` and `riscv.cpp`) saves the registers, reads the call number and runs the right kernel function.
- **Console.** `getc` and `putc` for reading and printing characters.

User code can use the kernel in two ways:

- a C interface (`syscall_c.h`): `thread_create`, `sem_wait`, `mem_alloc`, ...
- a C++ interface (`syscall_cpp.hpp`): the `Thread`, `Semaphore` and `Console` classes, plus `new` and `delete` that use the kernel's allocator

## How a system call goes through the kernel

```text
user code  ->  C++ API (Thread, Semaphore)  ->  C API (thread_create, sem_wait, ...)
           ->  ecall  ->  supervisorTrap (assembly)  ->  Riscv::handleSupervisorTrap
           ->  MemoryAllocator / TCB + Scheduler / Sem / Console
```

## Project structure

```text
projekat/
  h/
    MemoryAllocator.hpp   memory allocator
    tcb.hpp               thread control block
    scheduler.hpp         queue of ready threads
    sem.hpp               semaphores
    riscv.hpp             access to RISC-V registers, trap handling
    syscall_c.h           C interface for user code
    syscall_cpp.hpp       C++ interface for user code
  src/
    supervisorTrap.S      entry into the kernel, saving and restoring registers
    contextSwitch.S       switching between threads
    registersUtil.S       helper functions for registers
    main.cpp              kernel start: sets up traps and starts userMain
    *.cpp                 implementation of the headers above
```

## How to run it

The kernel can't be built from this repository alone. The course gives every student a base project and a virtual machine, and this repository contains only my code, the `h/` and `src/` folders. The base project contains:

- `Makefile`
- `lib/hw.lib` and `lib/console.lib`: low-level hardware and console code
- test programs that define `userMain()`, the function the kernel starts as its first user thread

The course virtual machine already has the RISC-V GCC toolchain and QEMU (`qemu-system-riscv64`) installed.

### Steps

1. Start the course virtual machine (or any Linux with the RISC-V GCC toolchain and QEMU installed) and open the course base project.
2. Copy the `h` and `src` folders from `projekat/` in this repository into the base project. Replace the existing files if asked.
3. Open a terminal in the base project folder and build and start the kernel:

   ```bash
   make clean
   make qemu
   ```

4. The kernel starts, runs `userMain()` from the course test files and prints the output in the terminal.
5. To stop QEMU, press `Ctrl+A`, then `X`.

To debug with GDB, use `make qemu-gdb` in one terminal and connect to it with GDB in another terminal, if the course Makefile has this target.

### Trying the C++ API

A small test program could look like this:

```cpp
#include "../h/syscall_cpp.hpp"

void worker(void* arg) {
    Console::putc('A');
}

void userMain() {
    Thread t(worker, nullptr);
    t.start();
    Thread::dispatch();
}
```

## Known limitations

- There is no preemption: threads change only when a thread calls `thread_dispatch`, blocks on a semaphore or ends. Time slicing is started in the code but turned off.
- `time_sleep` / `Thread::sleep` is not implemented.

## What I learned

- how the processor goes from user mode to the kernel and back (`stvec`, `sepc`, `scause`, `sstatus`)
- how to save and restore all registers of a thread in assembly
- how to write a memory allocator without any standard library
- how to build semaphores on top of a scheduler

## Author

Kristina Radivojević, https://github.com/radivojevickristina
