- `execve` executes program by path

- `brk` moves the end of the program's heap; malloc uses it to grab memory from the kernel in big chunks

- `mmap` makes a range of addresses stand for a file (read lazily, page by page) or for fresh memory (anonymous); the loader maps libc with it

- `printf` turns into a `write` syscall
