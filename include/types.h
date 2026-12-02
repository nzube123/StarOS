#ifndef TYPES_H
#define TYPES_H

#include <stddef.h>
#include <stdint.h>

// Types already defined by stdint.h - just use them

// OS-specific types that don't conflict
typedef uint64_t os_time_t;

// OS-specific PCB structure
typedef struct ProcCtlBlock {
    uint32_t    pid;
    uint32_t    ppid;
    uint32_t    status;
    uint64_t    priority;
    uint64_t    stack_top;
    uint64_t    entry_point;
    uint64_t    user_esp;
    uint64_t    user_eip;
    uint64_t    pgd;
    uint64_t    runtime;
    uint64_t    start_time;
    struct ProcCtlBlock *next;
    struct ProcCtlBlock *prev;
    char        name[32];
    uint32_t    fd_count;
} PCB;

// OS-specific page table entry
typedef struct Pte {
    uint64_t present : 1;
    uint64_t writable : 1;
    uint64_t user_accessible : 1;
    uint64_t write_through : 1;
    uint64_t cache_disabled : 1;
    uint64_t accessed : 1;
    uint64_t dirty : 1;
    uint64_t pat : 1;
    uint64_t global : 1;
    uint64_t avail : 4;
    uint64_t physical_address : 40;
} Pte;

// OS-specific context structure
typedef struct {
    uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
    uint64_t rsi, rdi, rbp, rbx, rdx, rcx, rax;
    uint64_t rip, cs, rflags, rsp, ss;
} Context;

// OS-specific file descriptor structure
typedef struct FileDesc {
    uint32_t flags;
    uint32_t refcount;
    uint32_t padding;
} FileDesc;

// OS-specific enums (no extern declarations needed)
enum {
    SYS_READ    = 0,
    SYS_WRITE   = 1,
    SYS_OPEN    = 2,
    SYS_CLOSE   = 3,
    SYS_LSEEK   = 4,
    SYS_EXECVE  = 6,
    SYS_FORK    = 7,
    SYS_EXIIT   = 8,
    SYS_BRK     = 9,
    SYS_KILL    = 10,
    SYS_PAUSE   = 11,
    SYS_GETPID  = 14,
    SYS_GETCWD  = 15,
    SYS_CHDIR   = 20,
};

enum {
    PROC_RUNNING = 0,
    PROC_READY,
    PROC_WAITING,
    PROC_ZOMBIE,
};

enum {
    APP_LOADED = 0,
    APP_RUNNING,
    APP_ERROR,
};

#define PAGE_SIZE       4096
#define PHYSICAL_MEM    16 * 1024 * 1024
#define STACK_SIZE      4096
#define MAX_PROCESSES   128
#define MAX_FILES       64
#define MAX_APPS        64
#define MAX_ARGS        64
#define MAX_PATHLEN     256
#define MAX_LINE        1024

#endif
