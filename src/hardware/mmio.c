#include "mmio.h"

void mmio_write_no_offset(uint32_t offset, uint32_t value);
void mmio_write(uint32_t offset, uint32_t value);
uint32_t mmio_read(uint32_t offset);
