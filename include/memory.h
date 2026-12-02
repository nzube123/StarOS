#ifndef MEMORY_H
#define MEMORY_H

#include "types.h"

typedef struct PhysPageAllocator {
    uint64_t *map;
    uint64_t total_pages;
    uint64_t next_free;
} PhysPageAllocator;

typedef struct Vma {
    uint64_t start;
    uint64_t end;
    uint8_t present : 1;
    uint8_t writable : 1;
    uint8_t user_accessible : 1;
    uint8_t _pad : 5;
    uint8_t refcount;
    struct Vma *next;
} Vma;

typedef struct MemoryManager {
    PhysPageAllocator ppa;
    Pte *page_directory;
    uint64_t heap_start;
    uint64_t heap_end;
    uint64_t heap_brk;
    Vma **vma_list;
    uint32_t vma_count;
    uint32_t vma_capacity;
} MemoryManager;

void* kmem_alloc(uint64_t size);
void  kmem_free(void *ptr);
void  phys_page_init(PhysPageAllocator *ppa, uint64_t total_pages);
uint64_t phys_alloc_page(PhysPageAllocator *ppa);
void    phys_free_page(PhysPageAllocator *ppa, uint64_t page_frame);
int     mem_init(MemoryManager *mm, uint64_t phys_base, uint64_t total_mem);
void    mem_map_kernel(MemoryManager *mm);
void    activate_page_table(uint64_t pgd);
int     map_page(MemoryManager *mm, uint64_t virt, uint64_t phys, uint8_t flags);
int     unmap_page(MemoryManager *mm, uint64_t virt);
uint64_t get_kheap(MemoryManager *mm);
void*   kmalloc(MemoryManager *mm, uint64_t size);
void    kfree(MemoryManager *mm, void *ptr);

#endif
