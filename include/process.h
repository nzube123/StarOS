#ifndef PROCESS_H
#define PROCESS_H

#include "types.h"
#include "memory.h"
#include "io.h"

#define STACK_SIZE  4096
#define MAX_PROCS   128

typedef struct ProcTable {
    PCB     *procs[MAX_PROCESSES];
    uint32_t count;
    uint32_t capacity;
    PCB     *running;
    PCB     *ready_queue;
    PCB     *waiting_queue;
    uint64_t last_switch;
} ProcTable;

void   proc_init(ProcTable *pt);
PCB   *alloc_proc(ProcTable *pt);
void   free_proc(ProcTable *pt, PCB *p);
PCB   *find_proc(ProcTable *pt, uint32_t pid);
int    create_process(ProcTable *pt, const char *name, uint64_t entry, uint64_t stack, uint64_t pgd);
void   schedule(ProcTable *pt);
void   schedule_switch(ProcTable *pt, PCB *prev, PCB *next);
void   context_save(PCB *p, Context *ctx);
void   context_restore(Context *ctx);
int    syscall_exec(ProcTable *pt, const char *path, uint64_t argc, uint64_t argv);
int    syscall_fork(ProcTable *pt, uint32_t pid);
int    syscall_exit(ProcTable *pt, uint32_t pid);
void   proc_kill(ProcTable *pt, uint32_t pid);
void   proc_exit(ProcTable *pt, PCB *p);
void   proc_wake(ProcTable *pt, PCB *p);
void   proc_stop(ProcTable *pt, PCB *p);
PCB*   find_next_ready(ProcTable *pt);

#endif
