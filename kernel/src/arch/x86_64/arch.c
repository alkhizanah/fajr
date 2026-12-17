#include <stdint.h>

#include "../../arch.h"
#include "gdt.h"
#include "idt.h"
#include "paging.h"

void arch_init_bsp(uint64_t offset) {
    hddm_offset = offset;

    gdt_init();
    idt_init();
}
