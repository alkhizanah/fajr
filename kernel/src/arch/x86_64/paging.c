#include <stdint.h>

#include "paging.h"

static inline uint64_t read_cr3(void) {
    uint64_t value;
    __asm__ volatile("mov %%cr3, %0" : "=r"(value));
    return value;
}

static inline void write_cr3(uint64_t value) {
    __asm__ volatile("mov %0, %%cr3" : : "r"(value) : "memory");
}

PageTable *get_active_page_table(void) {
    return (PageTable *)(read_cr3() + hhdm_offset);
}

void set_active_page_table(PageTable *page_table) {
    uint64_t ptr = (uint64_t)page_table;
    write_cr3(ptr - hhdm_offset);
}
