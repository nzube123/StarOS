# CIT211 OS BUILD PLAN

## Goal
Build a complete, functional operating system that can actually download and run apps (not just hello world).

## Architecture: Multiboot2 x86-64 Kernel in C

### Layer 1: Boot & Startup
- GRUB multiboot2 bootloader (configured in boot/grub/grub.cfg)
- kernelmain() entry point
- Set up GDT (code/data segments)
- Set up IDT (IRQ handlers)
- Enable paging
- Switch to protected mode (64-bit long mode)

### Layer 2: Memory Management
- Physical page allocator (bitmap per 4KB page)
- Virtual memory: 4-level paging (x86-64)
- Kernel heap (buddy allocator -> malloc/free)
- Memory protection (read/write/execute flags)

### Layer 3: Process Management
- Process Control Block (PCB) structure
- Process table (dynamic array)
- Process creation (new_process syscall)
- Context switching (save/restore registers, stack)
- Preemptive scheduler (round-robin with time quantum)
- User/kernel mode with privilege levels

### Layer 4: System Calls
- Syscall table (function pointers)
- Syscalls: read, write, exit, open, close, exec, fork, brk, kill, pause
- Syscall handler via interrupt 0x80
- User-space syscall wrapper

### Layer 5: File System
- Simple file system layer
- File open/read/write/close
- Directory enumeration
- App storage in /apps/

### Layer 6: I/O & Display
- VGA text mode console (write chars to 0xB8000)
- Keyboard IRQ handler + simple input
- Console output with color

### Layer 7: Shell
- Simple command-line interpreter
- Built-in commands: help, ls, cd, echo, run, install, status, exit
- Command parsing and execution

### Layer 8: App Store / Package Manager
- App package format (binary + metadata)
- App registry in apps/ directory
- Commands: install <app>, list, run, uninstall
- Apps are compiled C programs that use system calls
- Store has: calculator, text editor, file manager, clock, notepad

## Build Steps
1. Write boot/loader utilities (build tools)
2. Write kernel core (memory, process, syscalls, fs, io)
3. Compile kernel with gcc -ffreestanding -c
4. Link kernel with ld to elf64
5. Bundle with GRUB multiboot2
6. Build userland apps
7. Package manager tools
8. Test with QEMU

## Course Integration (CIT211)
- Exercise answers in exercises/ folder
- Each OS component maps to a course module
- Detailed explanations in notes/ folder

## Testing
- QEMU with -kernel build/kernel.elf
- Test: shell works, apps run, package manager works
