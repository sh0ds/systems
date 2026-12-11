# systems

me learning how computers work from the bottom up, by building the stuff
myself. C, x86-64 asm, Lua and Verilog. mostly on an old Medion laptop
running Void.

## done

- `hello/` hello world in plain assembly, no libc
- `coreutils/` my own cat, wc and ls -l, checked against GNU by `test.sh`

## working on

- `hdlbits/` Verilog exercises, gates up to counters

## linux

a shell, my own malloc (good enough to run bash), a packet sniffer, a
kernel module, my own small linux for x86 and arm, a status page for my pi,
a small LLM running on an inference engine in C, a debugger on ptrace and
a compiler for a bit of C.

## hardware

gpio from the pi, then a pico 2: the sdk first, then bare registers, a
display driver from the datasheet, and PIO driving LEDs.

## verilog

my own RISC-V CPU, first simulated, then on a Tang Nano 20K with a serial
line and a picture on a screen. after that a small matrix unit that runs a
digit-recognising net I trained in C.

nothing here is meant to be used, it's all for learning.
