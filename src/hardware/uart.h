#ifndef UART_H
#define UART_H

#include "../stdlib/types.h"

#define UART_DR 0x201000
#define UART_FR 0x201018
#define UART_IBRD 0x201024
#define UART_FBRD 0x201028
#define UART_CR 0x201030
#define UART_IMSC 0x201038
#define UART_LCRH 0x20102c

// 16 MiB for MMIO addresses 
// Physical addresses range from 0x20000000 to 0x20FFFFFF for peripherals. (BCM 2835 Peripheral manual)
#define UART_MIB 0x10

void uart_init();

uint8_t uart_recv();

void uart_send(uint8_t value);

#endif
