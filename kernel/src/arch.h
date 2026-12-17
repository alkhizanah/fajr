#include <stdint.h>

void interrupts_disable(void);
void interrupts_enable(void);
void wait_for_interrupts(void);

void arch_init_bsp(uint64_t hddm_offset);
