#ifndef SYSCALLS_H
#define SYSCALLS_H

#include "types.h"
#include "process.h"
#include "memory.h"
#include "io.h"
#include "fs.h"

int     sys_read(const char *buf, uint64_t count);
int     sys_write(const char *buf, uint64_t count);
int     sys_open(const char *path, uint32_t flags, uint32_t mode);
int     sys_close(int fd);
int     sys_lseek(int fd, int offset, int whence);
int     sys_execve(const char *path, uint64_t argc, uint64_t argv);
int     sys_fork(void);
int     sys_exit(int status);
uint64_t sys_brk(uint64_t new_brk);
int     sys_kill(uint32_t pid, int sig);
int     sys_pause(void);
uint32_t sys_getpid(void);
char   *sys_getcwd(char *buf, uint64_t size);
int     sys_chdir(const char *path);

int sys_call(uint64_t args[6], MemoryManager *mm, ProcTable *pt, IOState *io);

#endif
