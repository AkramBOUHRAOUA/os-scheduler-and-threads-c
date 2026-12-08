# Operating Systems in C – Scheduler Simulator & Thread Synchronization

Two operating-systems projects in C, from the Systems course of the 3rd year Computer Science degree (Licence 3), Aix-Marseille University.

## 1. Mini OS kernel on a simulated CPU (`scheduler-simulator/`)

A small simulated CPU runs programs written in a toy assembly language. I wrote the **kernel** in `systeme.c`:

- a **thread table** (up to 20 threads) with the states `READY`, `SLEEP`, `GETCHAR`;
- a **preemptive round-robin scheduler**, driven by clock interrupts;
- **system calls**: `exit`, `puti` / `putc` (output), `new_thread`, `sleep`, `getchar`;
- **keyboard interrupt** handling, which wakes up the threads waiting for a character;
- timed wake-up of sleeping threads.

The CPU emulator (`cpu.c`), the assembler (`asm.c`) and the `main` loop (`simul.c`) were provided by the course.

```bash
cd scheduler-simulator
make
./simul        # runs prog1.asm: counts, reads a key, sleeps 4 s, exits
```

## 2. Thread synchronization with pthreads (`threads/`)

- **`philosophes.c`**: the classic *dining philosophers* problem, solved with a mutex and a condition variable. A philosopher eats only when both neighbours are thinking, so there is no deadlock.
- **`PTHREAD_MUTEX.c`**: red and blue *painters* (threads) that have to alternate colors, synchronized with a mutex and `pthread_cond_wait` / `broadcast`.

```bash
cd threads
gcc -Wall -pthread philosophes.c -o philosophes && ./philosophes
gcc -Wall -pthread PTHREAD_MUTEX.c -o painters && ./painters
```

## Skills

Interrupts and system calls, process scheduling, POSIX threads, mutexes, condition variables, preventing deadlocks.
