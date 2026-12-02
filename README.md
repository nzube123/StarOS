# Star OS

Star OS is a small educational x86 kernel written mostly in C. It boots with
GRUB using the Multiboot2 protocol, initializes a text console and a small set
of kernel services, then provides a command prompt. The project also contains
standalone C examples for a small collection of applications.

> **Scope:** This is a learning project, not a general-purpose or secure
> operating system. Process execution, paging, filesystem storage, and several
> system calls are simplified or incomplete. The app store currently tracks
> built-in app metadata; it does not download applications from a network or
> execute the separately compiled host binaries inside the kernel.

## Project layout

Paths below are relative to the project root:

| Path | Purpose |
| --- | --- |
| `boot/entry.S` | Multiboot2 header and 32-bit kernel entry/stack |
| `boot/linker.ld` | Kernel ELF layout and entry symbol |
| `boot/grub/grub.cfg` | GRUB menu configuration |
| `include/` | Kernel headers and shared data structures |
| `src/kernel.c` | Kernel initialization and interactive shell |
| `src/memory.c` | Early memory manager and page allocation scaffolding |
| `src/process.c` | Process table and basic process metadata |
| `src/syscalls.c` | System-call dispatch and wrappers |
| `src/fs.c` | In-memory filesystem scaffolding |
| `src/io.c` | VGA text output and keyboard input |
| `src/appstore.c` | Built-in app registry and app metadata operations |
| `src/libc.c` | Small freestanding string/memory/formatting routines |
| `user/apps/` | Standalone C application examples and their Makefile |
| `notes/PLAN.md` | Project goals and intended architecture |
| `tools/build_kernel.sh` | Kernel compile and link script |
| `Makefile` | Top-level build, ISO, run, and clean targets |
| `build/` | Generated kernel ELF, application binaries, and boot ISO |

## Languages and tools

- **C**: kernel, kernel support routines, and user application examples.
- **GNU x86 assembly**: the Multiboot2 entry point in `boot/entry.S`.
- **GRUB configuration**: boot menu in `boot/grub/grub.cfg`.
- **Make and Bash**: build orchestration in `Makefile`,
  `user/apps/Makefile`, and `tools/build_kernel.sh`.

The kernel is compiled as a freestanding 32-bit x86 ELF. Application examples
are compiled separately as normal host programs; they are not currently linked
into the kernel or packaged into its filesystem.

## Requirements

On Ubuntu/Debian, install the compiler, linker, GRUB rescue utilities, ISO
utilities, and emulator:

```sh
sudo apt update
sudo apt install build-essential gcc-multilib libc6-dev-i386 \
  grub-pc-bin grub-common xorriso mtools qemu-system-x86
```

`gcc-multilib` and `libc6-dev-i386` provide the 32-bit compile support used by
the current build script. `mtools` and `xorriso` are required by `grub-mkrescue`.

## Build and run locally

From the project root:

```sh
# Build the kernel ELF and all standalone C applications
make all

# Build the GRUB bootable ISO (also rebuilds the kernel)
make iso

# Boot the ISO in QEMU using SDL (avoids the GTK/GLib display backend)
make run
```

The generated files are:

- Kernel: `build/kernel.elf`
- Application binaries: `user/apps/build/`
- Bootable image: `build/star-os.iso`

To run the kernel in a graphical QEMU window without `make`, use:

```sh
qemu-system-x86_64 -display sdl -cdrom build/star-os.iso
```

If SDL is unavailable but you want to use a terminal, try QEMU's curses
backend from a terminal window:

```sh
qemu-system-x86_64 -display curses -cdrom build/star-os.iso
```

Close QEMU to shut down the emulator. The shell's `exit` command currently
halts the guest CPU rather than requesting a QEMU power-off.

To build only the standalone applications:

```sh
make -C user/apps
```

To remove generated outputs:

```sh
make clean
```

## Using the kernel shell

After boot, type commands at the `StarOS>` prompt. Supported commands include:

| Command | Behavior |
| --- | --- |
| `help` | Show the shell's built-in help |
| `ls` | Show the built-in app names |
| `list` | Print app-store metadata |
| `install <app>` | Mark a known app as installed in app-store state |
| `run <app>` | Request a process for a known app |
| `pwd` | Print the shell's current directory |
| `cd <dir>` | Update the filesystem's current-directory field |
| `echo <text>` | Print text |
| `status` | Show basic kernel status |
| `clear` | Clear the VGA console |
| `exit` | Halt the guest CPU |

The application binaries in `user/apps/build/` run on the host when launched
from the host terminal, for example:

```sh
./user/apps/build/calculator
```

They are demonstration programs and do not yet run as user processes within
the kernel.

## How the OS boots and works

1. **GRUB loads the kernel.** `grub-mkrescue` packages `build/kernel.elf` and
   the GRUB menu into the ISO. GRUB loads the ELF using its Multiboot2 header.
2. **Assembly entry transfers control.** `boot/entry.S` disables interrupts,
   establishes a temporary stack, and calls `kernelmain` with the bootloader
   information arguments.
3. **Kernel initialization runs.** `src/kernel.c` initializes the VGA console,
   memory manager, process table, filesystem state, app registry, and then
   starts the shell loop.
4. **Console I/O handles interaction.** `src/io.c` writes text to VGA memory
   and polls the PS/2 keyboard controller for input.
5. **Kernel services provide scaffolding.** The memory, process, filesystem,
   and syscall modules expose APIs used by the kernel code. The app store
   maintains metadata and creates basic process-table entries for run requests.

## Current limitations

This project is an early educational kernel, not yet the full design described
in `notes/PLAN.md`. In particular:

- The kernel currently enters in 32-bit protected mode; it is **not** an
  x86-64 long-mode kernel.
- GDT/IDT setup, interrupts, a timer-driven scheduler, and context switching
  are not implemented as full working subsystems.
- Paging activation is intentionally not enabled by the current build.
- Filesystem and file-descriptor support are in-memory scaffolding rather than
  persistent disk storage.
- The shell's app store does not download binaries. App run requests do not
  load or execute app code in user mode.
- The standalone app programs use the host C runtime and operate independently
  of the guest kernel.

See `notes/PLAN.md` for the intended future architecture and milestones.
