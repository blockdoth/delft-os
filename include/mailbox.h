#ifndef MAILBOX_H
#define MAILBOX_H
#include "stdlib/types.h"

// Virtual memory offset
// TODO: get from linker
#define VIRTUAL_OFFSET 0x80000000

#define MAILBOX_BASE 0xB880

#define MAILBOX_FULL_FLAG 0x80000000
#define MAILBOX_EMPTY_FLAG 0x40000000

#define MAILBOX_RESPONSE_ERR 0x80000001

#define MAILBOX_WRITE_STATUS 0x38
#define MAILBOX_WRITE_DATA 0x20
#define MAILBOX_READ_STATUS 0x18
#define MAILBOX_READ_DATA 0x00

#define MAILBOX_PROPERTY_CHANNEL 0x08

#define MAILBOX_TAG_ARM_MEMORY 0x00010005
#define MAILBOX_TAG_BOARD_REVISION 0x00010002

enum CPU_TYPE {
    CPU_BCM2835 = 0,
    CPU_BCM2836 = 1,
    CPU_BCM2837 = 2,
    CPU_BCM2711 = 3,
    CPU_UNKNOWN = 0x0f
};

enum BOARD_TYPE {
    BOARD_A = 0,
    BOARD_B = 1,
    BOARD_A_PLUS = 2,
    BOARD_B_PLUS = 3,
    BOARD_2B = 4,
    BOARD_ALPHA = 5,
    BOARD_CM1 = 6,
    BOARD_3B = 8,
    BOARD_Zero = 9,
    BOARD_CM3 = 0x0a,
    BOARD_ZERO_W = 0x0c,
    BOARD_3B_PLUS = 0x0d,
    BOARD_3A_PLUS = 0x0e,
    BOARD_INTERNAL = 0x0f,
    BOARD_CM3_PLUS = 0x10,
    BOARD_4B = 0x11,
    BOARD_ZERO_2_W = 0x12,
    BOARD_FOURHUDRED = 0x13,
    BOARD_CM4 = 0x14,
    BOARD_CM4S = 0x15,
    BOARD_UNKNOWN = 0xff
};

typedef struct memory_segment_t {
    uint32_t addr;
    uint32_t size;
} memory_segment_t;

typedef struct board_info_t {
    enum CPU_TYPE cpu;
    enum BOARD_TYPE board;
    uint8_t revision;
    uint32_t max_ram;
} board_info_t;

uint8_t get_memory_segments(memory_segment_t* result);
uint8_t get_board_info(board_info_t* info);

// I am exposing these functions for the sake of
// the VideoCore
uint32_t *mailbox_property_message(volatile uint32_t *buffer);

#endif
