# systems

me learning how computers work from the bottom up, by building the
stuff myself instead of just reading about it.

three areas, roughly:

- **linux**: what happens under libc. syscalls, my own versions of
  the usual tools, and further down towards the kernel.
- **microcontrollers**: what a chip does without an OS. starting with
  the SDK, then going down to the registers and the datasheet.
- **hardware**: digital logic in Verilog, first simulated, then on a
  real FPGA.

stack: C (C11, always with `-Wall -Wextra` and the sanitizers),
x86-64 asm, Lua for small tools, Verilog. mostly on an old Medion
laptop running Void, plus a pi 5, a pico 2 and a Tang Nano 20K.

whenever there's a real version of something (GNU coreutils, say),
mine gets diffed against it until the output matches.

## what's here

- `hello/` hello world in plain assembly, no libc
- `coreutils/` my own cat, wc and ls -l, checked against GNU by `test.sh`
- `hdlbits/` Verilog exercises

nothing here is meant to be used, it's all for learning.
