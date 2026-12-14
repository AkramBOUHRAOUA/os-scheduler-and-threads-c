# OS scheduler and threads in C

Two small operating-systems projects in C from the systems course of my third year at Aix-Marseille University.

## A mini kernel on a simulated CPU

`scheduler-simulator/` contains a simulated CPU that runs programs written in a toy assembly language. The course gave us the CPU emulator (`cpu.c`), the assembler (`asm.c`) and the main loop (`simul.c`). My part is the kernel in `systeme.c`:

- a thread table with up to 20 threads, each `READY`, `SLEEP` or waiting on `GETCHAR`
- a preemptive round-robin scheduler, driven by clock interrupts
- the system calls `exit`, `puti`, `putc`, `new_thread`, `sleep` and `getchar`
- keyboard interrupts, which wake up the threads waiting for a key
- waking sleeping threads when their time is up

```bash
cd scheduler-simulator
make
./simul        # runs prog1.asm: counts, reads a key, sleeps 4 s, then exits
```

## Thread synchronisation with pthreads

`threads/` has two exercises:

- `philosophes.c` is the dining philosophers problem, solved with one mutex and a condition variable. A philosopher only starts eating when both neighbours are thinking, so nobody deadlocks.
- `PTHREAD_MUTEX.c` has red and blue painter threads that must take turns, synchronised with a mutex, `pthread_cond_wait` and `pthread_cond_broadcast`.

```bash
cd threads
gcc -Wall -pthread philosophes.c -o philosophes && ./philosophes
gcc -Wall -pthread PTHREAD_MUTEX.c -o painters && ./painters
```
