#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "syscalls.h"
#include "types.h"
#include "memory.h"
#include "process.h"
#include "fs.h"
#include "io.h"
#include "kernel.h"

int sys_call(uint64_t args[6], MemoryManager *mm, ProcTable *pt, IOState *io) {
    if (!args || !mm || !pt || !io) return -1;
    int nr = (int)args[0];
    switch (nr) {
        case SYS_READ:
            return sys_read((const char*)args[1], (uint64_t)args[2]);
        case SYS_WRITE:
            return sys_write((const char*)args[1], (uint64_t)args[2]);
        case SYS_OPEN:
            return sys_open((const char*)args[1], (uint32_t)args[2], (uint32_t)args[3]);
        case SYS_CLOSE:
            return sys_close((int)args[1]);
        case SYS_LSEEK:
            return sys_lseek((int)args[1], (int)args[2], (int)args[3]);
        case SYS_EXECVE:
            return syscall_exec(pt, (const char*)args[1], (uint64_t)args[2], (uint64_t)args[3]);
        case SYS_FORK:
            return syscall_fork(pt, (uint32_t)args[1]);
        case SYS_EXIIT:
            return syscall_exit(pt, (uint32_t)args[1]);
        case SYS_BRK:
            return (int)sys_brk((uint64_t)args[1]);
        case SYS_KILL:
            return sys_kill((uint32_t)args[1], (int)args[2]);
        case SYS_GETPID:
            return (int)sys_getpid();
        case SYS_GETCWD:
            fs_getcwd(&fs, (char*)(uintptr_t)args[1], (uint64_t)args[2]);
            return 0;
        case SYS_CHDIR:
            return sys_chdir((const char*)args[1]);
        default:
            con_print(io, "[SYSCALL] Unknown syscall", COLOR_LIGHTRED);
            con_putchar(io, 10, COLOR_WHITE);
            return -1;
    }
}

int sys_read(const char *buf, uint64_t count) {
    (void)buf; (void)count;
    return 0;
}

int sys_write(const char *buf, uint64_t count) {
    return fs_write(&fs, FD_STDOUT, buf, count);
}

int sys_open(const char *path, uint32_t flags, uint32_t mode) {
    return fs_open(&fs, path, flags, mode);
}

int sys_close(int fd) {
    return fs_close(&fs, fd);
}

int sys_lseek(int fd, int offset, int whence) {
    return (int)fs_lseek(&fs, fd, offset, whence);
}

int sys_execve(const char *path, uint64_t argc, uint64_t argv) {
    uint64_t args[6] = {SYS_EXECVE, (uint64_t)path, argc, argv, 0, 0};
    return sys_call(args, &kmem, &proctab, &io);
}

int sys_fork(void) {
    uint64_t args[6] = {SYS_FORK, 0, 0, 0, 0, 0};
    return sys_call(args, &kmem, &proctab, &io);
}

int sys_exit(int status) {
    uint64_t args[6] = {SYS_EXIIT, (uint64_t)status, 0, 0, 0, 0};
    return sys_call(args, &kmem, &proctab, &io);
}

uint64_t sys_brk(uint64_t new_brk) {
    uint64_t args[6] = {SYS_BRK, new_brk, 0, 0, 0, 0};
    return (uint64_t)sys_call(args, &kmem, &proctab, &io);
}

int sys_kill(uint32_t pid, int sig) {
    uint64_t args[6] = {SYS_KILL, (uint64_t)pid, (uint64_t)sig, 0, 0, 0};
    return sys_call(args, &kmem, &proctab, &io);
}

int sys_pause(void) {
    uint64_t args[6] = {SYS_PAUSE, 0, 0, 0, 0, 0};
    return sys_call(args, &kmem, &proctab, &io);
}

uint32_t sys_getpid(void) {
    uint64_t args[6] = {SYS_GETPID, 0, 0, 0, 0, 0};
    return (uint32_t)sys_call(args, &kmem, &proctab, &io);
}

char *sys_getcwd(char *buf, uint64_t size) {
    return fs_getcwd(&fs, buf, size);
}

int sys_chdir(const char *path) {
    return fs_chdir(&fs, path);
}
