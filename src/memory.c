#include <stddef.h>
#include <string.h>
#include "memory.h"
#include "types.h"

// Physical page allocator
static uint64_t phys_page_map[PHYSICAL_MEM / PAGE_SIZE / 64 + 1];
static uint64_t total_phys_pages = 0;
static uint64_t next_free_page = 0;

// Static kernel heap
static uint64_t kernel_heap[2048];
static uint64_t kernel_heap_brk = 0;
static uint64_t kernel_heap_max = sizeof(kernel_heap);

// Access the global MemoryManager
MemoryManager *g_mm = NULL;

// Find next free physical page
uint64_t next_free_phys(void) {
    uint64_t i, j;
    for (i = 0; i < (PHYSICAL_MEM / PAGE_SIZE / 64); i++) {
        if (phys_page_map[i] != ~0ULL) {
            for (j = 0; j < 64; j++) {
                uint64_t bit = 1ULL << j;
                if ((phys_page_map[i] & bit) == 0) {
                    uint64_t page = (i * 64 + j) * PAGE_SIZE;
                    phys_page_map[i] |= bit;
                    return page;
                }
            }
        }
    }
    return 0;
}

// Free a physical page
void free_phys_page(uint64_t page) {
    uint64_t idx = (page / PAGE_SIZE) / 64;
    uint64_t bit = 1ULL << (page / PAGE_SIZE % 64);
    if (idx < (PHYSICAL_MEM / PAGE_SIZE / 64))
        phys_page_map[idx] &= ~bit;
}

// Initialize physical page allocator
void phys_page_init(PhysPageAllocator *ppa, uint64_t total_pages) {
    memset(phys_page_map, 0, sizeof(phys_page_map));
    total_phys_pages = total_pages;
    next_free_page = 0;
    ppa->map = (uint64_t*)phys_page_map;
    ppa->total_pages = total_pages;
    ppa->next_free = 0;
}

// Allocate a physical page
uint64_t phys_alloc_page(PhysPageAllocator *ppa) {
    if (next_free_page >= ppa->total_pages)
        return 0;
    uint64_t page = next_free_page * PAGE_SIZE;
    next_free_page++;
    return page;
}

// Free a physical page
void phys_free_page(PhysPageAllocator *ppa, uint64_t page) {
    if (page >= ppa->total_pages * PAGE_SIZE)
        return;
    uint64_t idx = (page / PAGE_SIZE) / 64;
    uint64_t bit = 1ULL << (page / PAGE_SIZE % 64);
    if (idx < (PHYSICAL_MEM / PAGE_SIZE / 64))
        phys_page_map[idx] &= ~bit;
}

// Initialize memory manager
int mem_init(MemoryManager *mm, uint64_t phys_base, uint64_t total_mem) {
    if (!mm) return -1;
    if (total_mem < PAGE_SIZE * 2) return -1;
    
    // Initialize page directory
    mm->page_directory = (Pte*)kmem_alloc(PAGE_SIZE * 8);
    if (!mm->page_directory) return -1;
    memset(mm->page_directory, 0, PAGE_SIZE);
    
    // Initialize physical page allocator
    phys_page_init(&mm->ppa, total_mem / PAGE_SIZE);
    
    mm->heap_start = (uint64_t)kernel_heap;
    mm->heap_end = (uint64_t)kernel_heap + sizeof(kernel_heap);
    mm->heap_brk = (uint64_t)kernel_heap;
    kernel_heap_brk = (uint64_t)kernel_heap;
    kernel_heap_max = mm->heap_end;
    
    mm->vma_list = NULL;
    mm->vma_count = 0;
    mm->vma_capacity = 0;
    
    // Set global pointer
    g_mm = mm;
    
    // Identity map kernel from phys_base
    uint64_t vaddr = 0;
    uint64_t paddr = phys_base;
    uint64_t end = phys_base + total_mem;
    
    while (vaddr < end) {
        if (vaddr % PAGE_SIZE != 0) { vaddr = (vaddr + PAGE_SIZE) & ~(PAGE_SIZE - 1); continue; }
        if (paddr % PAGE_SIZE != 0) { paddr = (paddr + PAGE_SIZE) & ~(PAGE_SIZE - 1); continue; }
        
        if (vaddr < 0x10000000000ULL) {
            mm->page_directory[vaddr >> 12].present = 1;
            mm->page_directory[vaddr >> 12].writable = 1;
            mm->page_directory[vaddr >> 12].user_accessible = 1;
            mm->page_directory[vaddr >> 12].physical_address = (paddr - phys_base) >> 12;
            mm->page_directory[vaddr >> 12].accessed = 1;
            mm->page_directory[vaddr >> 12].dirty = 1;
        }
        vaddr += PAGE_SIZE;
        paddr += PAGE_SIZE;
    }
    
    return 0;
}

// Activate page table
void activate_page_table(uint64_t pgd) {
    (void)pgd;
}

// Map a virtual page to a physical page
int map_page(MemoryManager *mm, uint64_t virt, uint64_t phys, uint8_t flags) {
    (void)mm; (void)virt; (void)phys; (void)flags;
    return -1;
}

// Unmap a page
int unmap_page(MemoryManager *mm, uint64_t virt) {
    (void)mm; (void)virt;
    return 0;
}

// Get heap start
uint64_t get_kheap(MemoryManager *mm) {
    return mm->heap_start;
}

// Kernel malloc - simple bump allocator
void* kmem_alloc(uint64_t size) {
    if (size == 0) return NULL;
    uint64_t aligned = (size + 7) & ~7ULL;
    
    if (kernel_heap_brk + aligned <= kernel_heap_max) {
        void *ptr = (void*)kernel_heap_brk;
        kernel_heap_brk += aligned;
        return ptr;
    }
    
    // Try to allocate from physical pages
    if (g_mm) {
        uint64_t phys = phys_alloc_page(&g_mm->ppa);
        if (phys) {
            kernel_heap_brk = phys;
            kernel_heap_max = phys + aligned;
            return (void*)phys;
        }
    }
    return NULL;
}

// Kernel free
void kmem_free(void *ptr) {
    (void)ptr;
}
