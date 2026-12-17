#pragma once

#include <stdint.h>
#include <stdbool.h>

#define PT_ENTRIES      512
#define PAGE_SIZE       4096ULL
#define PTE_ADDR_MASK   0x000FFFFFFFFFF000ULL

#define PTE_P    (1ULL << 0)
#define PTE_RW   (1ULL << 1)
#define PTE_US   (1ULL << 2)
#define PTE_PWT  (1ULL << 3)
#define PTE_PCD  (1ULL << 4)
#define PTE_A    (1ULL << 5)
#define PTE_D    (1ULL << 6)   /* leaf only */
#define PTE_PS   (1ULL << 7)   /* PDPT/PD: 1 GiB / 2 MiB page */
#define PTE_PAT  (1ULL << 7)   /* PT (4 KiB leaf) only */
#define PTE_G    (1ULL << 8)
#define PTE_NX   (1ULL << 63)

typedef union {
    uint64_t raw;
    struct {
        uint64_t present       : 1;
        uint64_t writable      : 1;
        uint64_t user          : 1;
        uint64_t write_through : 1;
        uint64_t cache_disable : 1;
        uint64_t accessed      : 1;
        uint64_t dirty         : 1;
        uint64_t huge          : 1;   /* PS, or PAT in a PT */
        uint64_t global        : 1;
        uint64_t avl_lo        : 3;
        uint64_t frame         : 40;  /* phys >> 12 */
        uint64_t avl_hi        : 11;
        uint64_t nx            : 1;
    };
} PageTableEntry;

typedef struct {
    PageTableEntry e[PT_ENTRIES];
} __attribute__((aligned(4096))) PageTable;

_Static_assert(sizeof(PageTableEntry) == 8, "PageTableEntry must be 8 bytes");
_Static_assert(sizeof(PageTable) == 4096, "PageTable must be 4 KiB");

#define PML4_IDX(v)  (((uint64_t)(v) >> 39) & 0x1FF)
#define PDPT_IDX(v)  (((uint64_t)(v) >> 30) & 0x1FF)
#define PD_IDX(v)    (((uint64_t)(v) >> 21) & 0x1FF)
#define PT_IDX(v)    (((uint64_t)(v) >> 12) & 0x1FF)
#define PAGE_OFF(v)  ((uint64_t)(v) & 0xFFF)

// Set in arch_init_bsp
static uint64_t hhdm_offset;

static inline PageTableEntry pte_make(uint64_t phys, uint64_t flags) {
    return (PageTableEntry){ .raw = (phys & PTE_ADDR_MASK) | flags };
}

static inline uint64_t pte_phys(PageTableEntry e)    { return e.raw & PTE_ADDR_MASK; }
static inline bool     pte_present(PageTableEntry e) { return e.raw & PTE_P; }
static inline bool     pte_huge(PageTableEntry e)    { return e.raw & PTE_PS; }

PageTable *get_active_page_table(void);
void set_active_page_table(PageTable *);
