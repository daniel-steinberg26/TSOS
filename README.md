# TSOS

TSOS is a small educational 32-bit x86 operating system written in C and x86 Assembly. It was co-developed as the capstone project of the Magshimim Cyber Excellence Program to explore low-level operating-system concepts from boot to an interactive terminal.

The current implementation includes a custom boot process, kernel initialization, interrupt handling, memory management, disk access, a FAT-style file system, keyboard and screen drivers, and a command-line terminal.

> **Project status:** This is an educational project and is not intended for production use.

## Features

- Two-stage bootloader written in x86 Assembly
- 32-bit freestanding C kernel
- Global Descriptor Table (GDT) and Interrupt Descriptor Table (IDT)
- Interrupt and IRQ handling with PIC initialization
- Physical and virtual memory management with paging
- Kernel heap with dynamic allocation
- VGA text-mode screen driver and keyboard input
- CMOS real-time clock support
- ATA disk read/write support
- FAT-style file and directory management
- Interactive terminal with basic file-system commands

## Terminal commands

The terminal supports the following commands:

| Command | Purpose |
| --- | --- |
| `cd [path]` | Change the current directory; without a path, return to the root directory |
| `ls [path ...]` | List files in one or more directories |
| `touch <path ...>` | Create files |
| `mkdir <path ...>` | Create directories |
| `rm <path ...>` | Delete files |
| `rmdir <path ...>` | Delete directories |
| `cp <source> <destination>` | Copy a file |
| `mv <source> <destination>` | Move a file |
| `cat <path>` | Print a file's contents |
| `edit <path>` | Edit a file interactively |
| `write <path> "text"` | Append text to a file |
| `echo "text"` | Print text |
| `echo "text" > <path>` | Write text to a file |
| `clear` | Clear the screen |
| `time` | Display the current time |
| `date` | Display the current date |

Paths support nested directories and `..` for moving to a parent directory.

## Project structure

```text
boot0.asm, boot1.asm      Boot stages
initial_kernel.asm        Kernel entry point
gdt.*, idt.*              Descriptor-table setup
isr.asm, irq.asm           Interrupt and IRQ stubs
pic.*                     Programmable Interrupt Controller
pmm.*, pte.*, pde.*, vmm.*
                          Physical and virtual memory management
paging.asm                Paging-related assembly routines
heap.*                    Kernel heap allocation
screenDriver.*            VGA text-mode output and cursor handling
keyboard_driver.*         Keyboard input and line editing
clock.*                   CMOS clock and timing
ata.*, ata.asm            ATA disk I/O
fat16.*                   File-system implementation
terminal.*                Command parsing and terminal commands
hal.*                     Hardware abstraction helpers
kernel.c                  Kernel initialization sequence
Makefile                  Build and QEMU launch commands
linker.ld                 Kernel linker script
```

## Requirements

The build expects a Unix-like shell environment with:

- `make`
- `nasm`
- an `i686-elf-gcc` cross-compiler toolchain
- `qemu-system-x86_64`
- standard utilities such as `dd`, `find`, and `rm`

A cross-compiler is required because the kernel is freestanding and must not be linked against the host operating system's standard runtime.

## Build and run

Clone the repository and switch to the `terminal` branch:

```bash
git clone https://github.com/daniel-steinberg26/TSOS.git
cd TSOS
git checkout terminal
```

Build the disk image without starting QEMU:

```bash
make clean makeImg
```

Build and launch TSOS in QEMU:

```bash
make
```

Run an already built image:

```bash
make run
```

The generated disk image is named `tsos.img`.

## Initialization flow

At startup, the kernel initializes the following components before entering the terminal:

1. Screen output
2. GDT and IDT
3. Physical and virtual memory managers
4. PIC and clock
5. Keyboard driver
6. Kernel heap
7. File system
8. Interactive terminal

## Authors

Co-developed by:

- Daniel Steinberg
- Nadim Tuma

Created as the final project of the Magshimim Cyber Excellence Program.
