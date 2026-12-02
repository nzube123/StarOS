#ifndef KERNEL_H
#define KERNEL_H

#include "types.h"
#include "memory.h"
#include "process.h"
#include "syscalls.h"
#include "fs.h"
#include "io.h"
#include "appstore.h"

extern MemoryManager     kmem;
extern ProcTable          proctab;
extern FileSystem         fs;
extern IOState            io;
extern AppStore           appstore;

void kernelmain(uint32_t magic, uint32_t addr);
void boot_gdt(void);
void boot_idt(void);
void enable_paging(MemoryManager *mm);
void timer_handler(void);
void shell(ProcTable *pt, FileSystem *fs, MemoryManager *mm, IOState *io);

#endif
