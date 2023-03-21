#ifndef VARIABLES_H
#define VARIABLES_H

#include <stdint.h>

#define VIRTUAL_OFFSET 0x80000000

extern uint32_t __KERNEL_TOP[];
#define KERNEL_TOP (uint32_t)__KERNEL_TOP

#endif