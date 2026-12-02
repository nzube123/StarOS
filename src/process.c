#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "process.h"
#include "types.h"
#include "memory.h"
#include "io.h"
#include "kernel.h"

void proc_init(ProcTable *pt) {
    memset(pt->procs, 0, sizeof(pt->procs));
    pt->count = 0;
    pt->capacity = MAX_PROCESSES;
    pt->running = NULL;
    pt->ready_queue = NULL;
    pt->waiting_queue = NULL;
    pt->last_switch = 0;
}

PCB *alloc_proc(ProcTable *pt) {
    for (uint32_t i = 0; i < pt->capacity; i++) {
        uint32_t idx = 1 + i;
        if (idx < MAX_PROCESSES && !pt->procs[idx]) {
            PCB *p = (PCB*)kmem_alloc(sizeof(PCB));
            if (!p) return NULL;
            memset(p, 0, sizeof(PCB));
            p->pid = idx;
            p->ppid = 0;
            p->status = PROC_READY;
            p->priority = 1;
            p->user_esp = 0;
            p->user_eip = 0;
            p->pgd = 0;
            p->runtime = 0;
            p->start_time = 0;
            p->next = NULL;
            p->prev = NULL;
            pt->procs[idx] = p;
            pt->count++;
            return p;
        }
    }
    return NULL;
}

void free_proc(ProcTable *pt, PCB *p) {
    if (!p) return;
    if (p->pid < MAX_PROCESSES) pt->procs[p->pid] = NULL;
    kmem_free(p);
    pt->count--;
}

PCB *find_proc(ProcTable *pt, uint32_t pid) {
    if (pid < MAX_PROCESSES) return pt->procs[pid];
    return NULL;
}

int create_process(ProcTable *pt, const char *name, uint64_t entry, uint64_t stack, uint64_t pgd) {
    PCB *p = alloc_proc(pt);
    if (!p) return -1;
    strncpy(p->name, name, 31);
    p->name[31] = 0;
    p->entry_point = entry;
    p->stack_top = stack;
    p->pgd = pgd;
    p->start_time = 0;
    p->status = PROC_READY;
    p->next = pt->ready_queue;
    if (pt->ready_queue) pt->ready_queue->prev = p;
    pt->ready_queue = p;
    p->prev = NULL;
    return p->pid;
}

void context_save(PCB *p, Context *ctx) {
    if (!p || !ctx) return;
}

void context_restore(Context *ctx) {
    if (!ctx) return;
}

void schedule(ProcTable *pt) {
    if (!pt) return;
    PCB *next = pt->ready_queue;
    if (!next) {
        while (1) {}
    }
    while (next->status != PROC_READY && next->next)
        next = next->next;
    if (next->status == PROC_READY) {
        pt->running = next;
        pt->running->status = PROC_RUNNING;
    }
}

void schedule_switch(ProcTable *pt, PCB *prev, PCB *next) {
    Context ctx;
    context_save(prev, &ctx);
    if (next) {
        pt->running = next;
        pt->running->status = PROC_RUNNING;
        context_restore(&ctx);
    }
}

int syscall_exec(ProcTable *pt, const char *path, uint64_t argc, uint64_t argv) {
    (void)pt; (void)argc; (void)argv;
    con_print(&io, "[EXEC] ", COLOR_LIGHTGREEN);
    con_print(&io, path, COLOR_WHITE);
    con_print(&io, "\n", COLOR_LIGHTGREEN);
    return 0;
}

int syscall_fork(ProcTable *pt, uint32_t pid) {
    (void)pt; (void)pid;
    return 0;
}

int syscall_exit(ProcTable *pt, uint32_t pid) {
    PCB *p = find_proc(pt, pid);
    if (p) {
        p->status = PROC_ZOMBIE;
        con_print(&io, "[EXIT] Process ", COLOR_LIGHTRED);
        con_print(&io, p->name, COLOR_WHITE);
        con_print(&io, " (pid=", COLOR_LIGHTRED);
        char num[32];
        snprintf(num, sizeof(num), "%d", pid);
        con_print(&io, num, COLOR_WHITE);
        con_print(&io, ")", COLOR_LIGHTRED);
        con_print(&io, "\n", COLOR_LIGHTRED);
    }
    return 0;
}

void proc_kill(ProcTable *pt, uint32_t pid) {
    PCB *p = find_proc(pt, pid);
    if (p) p->status = PROC_ZOMBIE;
}

void proc_exit(ProcTable *pt, PCB *p) {
    if (p) p->status = PROC_ZOMBIE;
}

void proc_wake(ProcTable *pt, PCB *p) {
    if (p) p->status = PROC_READY;
}

void proc_stop(ProcTable *pt, PCB *p) {
    if (p) p->status = PROC_WAITING;
}

PCB* find_next_ready(ProcTable *pt) {
    if (pt->ready_queue && pt->ready_queue->status == PROC_READY)
        return pt->ready_queue;
    PCB *p = pt->ready_queue;
    while (p) {
        if (p->status == PROC_READY) return p;
        p = p->next;
    }
    return NULL;
}
