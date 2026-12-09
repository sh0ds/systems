- `execve` executes program by path
- `brk` moves the end of the program's heap; `malloc` uses it to grab memory from the kernel in big chunks
- `mmap` makes a range of addresses stand for a file (read lazily, page by page) or for fresh memory (anonymous); the loader maps libc with it
- `printf` turns into a `write` syscall


Why the three hellos differ:

- `printf`: dynamically linked. The loader maps libc (`openat` + `mmap`),
  sets it up, then `printf` allocates a buffer (`brk`) and calls `write`.
- `write(2)` in C: still libc and the loader, but no stdio buffer.
- asm: no libc, no loader. `execve`, `write`, `exit`.
