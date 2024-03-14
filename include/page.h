#ifndef PAGE_H
#define PAGE_H

#include "stdlib/stdint.h"
#include "page_types.h"

void invalidate_registers();

void *allocate_l2_table(uint32_t addr, uint32_t access_perm);

#endif
