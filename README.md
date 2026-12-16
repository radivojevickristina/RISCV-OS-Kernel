# Mini OS Kernel for RISC-V

A small multithreaded operating-system kernel for the **RISC-V** architecture, written in **C++ and RISC-V assembly**. It runs on bare metal in QEMU. The kernel provides memory allocation, threads, semaphores, and console I/O through a system-call interface.

Built for the *Operating Systems 1* course at the University of Belgrade, School of Electrical Engineering.

## Features

- **Memory allocator**: `mem_alloc` / `mem_free` over a free list of blocks (first fit, block-aligned). Adjacent free blocks are merged. `mem_get_free_space` and `mem_get_largest_free_block` report allocator state.
- **Threads**: create, start, dispatch, and exit, with a FIFO scheduler. Context switching is written in assembly (`contextSwitch.S`).
- **Semaphores**: `sem_open`, `sem_wait`, `sem_signal`, `sem_close`, with blocked-thread queues.
- **System calls**: the user-mode API uses `ecall`. The supervisor trap handler (`supervisorTrap.S`, `riscv.cpp`) saves registers and dispatches calls by function code.
- **Console**: `getc` / `putc`.
- **Three API layers**:
  - ABI (system-call numbers in registers)
  - C API (`syscall_c.h`)
  - C++ API with `Thread`, `Semaphore`, and `Console` classes, plus `new`/`delete` overloads (`syscall_cpp.hpp`)

## Architecture

```text
 user code (userMain)
        │  C++ API: Thread, Semaphore, Console
        ▼
 C API: thread_create, sem_wait, mem_alloc, …
        │  ecall
        ▼
 supervisorTrap (asm) ──► Riscv::handleSupervisorTrap
        │
        ├── MemoryAllocator
        ├── TCB + Scheduler  ──► contextSwitch (asm)
        ├── Sem
        └── Console
```

## Project structure

```text
projekat/
├── h/                    # Headers
│   ├── MemoryAllocator.hpp
│   ├── tcb.hpp           # Thread control block
│   ├── scheduler.hpp
│   ├── sem.hpp
│   ├── riscv.hpp         # CSR access, trap handling
│   ├── syscall_c.h       # C API
│   └── syscall_cpp.hpp   # C++ API
└── src/
    ├── supervisorTrap.S  # Trap entry and register save/restore
    ├── contextSwitch.S   # Thread context switch
    ├── registersUtil.S
    └── *.cpp
```

## Building and running

The project builds on the course's bare-metal environment: a RISC-V GCC toolchain, QEMU (`qemu-system-riscv64`), and the course-provided `Makefile`, `lib/hw.lib` and `lib/console.lib`. **These files are not in this repository.** To build, copy `h/` and `src/` into the course's project skeleton and run:

```bash
make qemu
```

## Known limitations

- Preemptive time slicing is not enabled; threads switch when they call `thread_dispatch` or block.
- `time_sleep` / `Thread::sleep` is not implemented.

## What I learned

- How a trap goes from user mode into the supervisor and back (`stvec`, `sepc`, `scause`, `sstatus`)
- How to save and restore thread context in assembly
- How to design a memory allocator without a standard library
- How to build synchronization primitives on top of a scheduler

## Author

**Kristina Radivojević** · [GitHub](https://github.com/radivojevickristina)
