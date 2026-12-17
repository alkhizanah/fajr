#include <stdint.h>

#include "paging.h"

#define CR3_ADDR_MASK 0x000FFFFFFFFFF000ULL

static inline uint64_t read_cr3(void) {
    uint64_t value;
    __asm__ volatile("mov %%cr3, %0" : "=r"(value));
    return value;
}

static inline void write_cr3(uint64_t value) {
    __asm__ volatile("mov %0, %%cr3" : : "r"(value) : "memory");
}

PageTable *get_active_page_table(void) {
    uint64_t phys = read_cr3() & CR3_ADDR_MASK;
    return (PageTable *)(uintptr_t)(phys + hhdm_offset);
}

void set_active_page_table(PageTable *page_table) {
    uint64_t phys = ((uint64_t)(uintptr_t)page_table - hhdm_offset) & CR3_ADDR_MASK;
    write_cr3(phys);
}
