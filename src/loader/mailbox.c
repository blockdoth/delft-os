#include "mailbox.h"
#include "../hardware/mmio.h"

// TODO: remove this once stdlib implements
// for now this mimics https://elixir.bootlin.com/glibc/latest/source/sysdeps/arm/aeabi_memclr.c
void __aeabi_memclr8(void* dst, size_t n) {
    while (n--) {
        *(char*)dst = 0;
        ++dst;
    }
}

// https://github.com/raspberrypi/firmware/wiki/Accessing-mailboxes#memory-barriers--invalidatingflushing-data-cache
void invalidate_cache() {
    asm volatile(
        "mov r3, #0\n"
        "mcr p15, 0, r3, c7, c6, 0\n"
        "mcr p15, 0, r3, c7, c10, 0\n"
        "mcr p15, 0, r3, c7, c14, 0\n"
        "mcr p15, 0, r3, c7, c10, 4\n"
        "mcr p15, 0, r3, c7, c10, 5\n"
    );
}

uint32_t mailbox_read(uint8_t channel) {
    invalidate_cache();
    while (1) {
        while ((mmio_read(MAILBOX_BASE + MAILBOX_READ_STATUS) & MAILBOX_EMPTY_FLAG) != 0) ;

        uint32_t msg = mmio_read(MAILBOX_BASE + MAILBOX_READ_DATA);
        uint8_t msg_channel = msg & 0xf;
        if (msg_channel == channel) return msg & (~0xf);
    }
}

void mailbox_write(uint8_t channel, uint32_t data) {
    while ((mmio_read(MAILBOX_BASE + MAILBOX_WRITE_STATUS) & MAILBOX_FULL_FLAG) != 0) ;

    mmio_write(MAILBOX_BASE + MAILBOX_WRITE_DATA, (data & (~0xf)) | channel);
    invalidate_cache();
}

/*
 * Write buffer to the property tags channel, and return the reply read from the same channel
 * returns the data read from the channel
 */
uint32_t* mailbox_property_message(volatile uint32_t* buffer) {
    // Get address of above buffer
    uint32_t addr = (uint32_t)buffer - VIRTUAL_OFFSET;

    // Send command to the VC
    mailbox_write(8, addr);

    // Get reply from the VC
    uint32_t reply = mailbox_read(8) + VIRTUAL_OFFSET;

    // Convert result back to pointer (should be the same pointer as the address of the request above)
    return (uint32_t*)reply;
}

/*
 * Can return at most 1GB of memory, see docs for explanation
 * return 0 in case the lookup was successful and 1 otherwise
 */
uint8_t get_memory_segments(memory_segment_t* result) {
    /* [size] [request code] [memory tag] [request length] [request code] [padding for response.addr] [padding response.size] [end tag]*/
    volatile uint32_t __attribute__((aligned(16))) request[9] = {
        9*4, 0, MAILBOX_TAG_ARM_MEMORY, 0, 0, 0, 0, 0, 0
    };

    uint32_t* buffer = mailbox_property_message((uint32_t*)&request);

    // Check if VC replied correctly
    if (buffer[1] == MAILBOX_RESPONSE_ERR) {
        return 1;
    }
    result->addr = buffer[5];
    result->size = buffer[6];
    result->next = NULL;
    return 0;
}

uint32_t get_board_revision() {
    /* [size] [request code] [board revision tag] [request length] [request code] [padding for revision] [end tag]*/
    volatile uint32_t __attribute__((aligned(16))) request[8] = {
        7*4, 0, MAILBOX_TAG_BOARD_REVISION, 0, 0, 0, 0
    };

    uint32_t* buffer = mailbox_property_message((uint32_t*)&request);

    // Check if VC replied correctly
    if (buffer[1] == MAILBOX_RESPONSE_ERR) {
        // Invalid old-style code will result in error later
        return 0;
    }
    return buffer[5];
}

// Convert memory value in the revision code to memory size in bytes
uint32_t get_mem_size(uint8_t key) {
    switch (key) {
        case 0: return 256 * 1024 * 1024; // 256MB
        case 1: return 512 * 1024 * 1024; // 512MB
        case 2: return 1024 * 1024 * 1024; // 1GB
        case 3: return 2u * 1024 * 1024 * 1024; // 2GB
        default: return UINT32_MAX; // Max size for 32 bit
    }
}

// Fill board info for old type revision codes
// https://www.raspberrypi.com/documentation/computers/raspberry-pi.html#old-style-revision-codes
// returns 0 if code is recognized and 1 otherwise
uint8_t fill_old_info(board_info_t* info, uint32_t code) {
    info->cpu = CPU_BCM2835;
    switch (code) {
        case 2:
        case 3:
            info->board = BOARD_B;
            info->revision = 1;
            info->max_ram = get_mem_size(0);
            break;
        case 4:
        case 5:
        case 6:
            info->board = BOARD_B;
            info->revision = 2;
            info->max_ram = get_mem_size(0);
            break;
        case 7:
        case 8:
        case 9:
            info->board = BOARD_A;
            info->revision = 2;
            info->max_ram = get_mem_size(0);
            break;
        case 0x0d:
        case 0x0e:
        case 0x0f:
            info->board = BOARD_B;
            info->revision = 2;
            info->max_ram = get_mem_size(1);
            break;
        case 0x10:
        case 0x13:
            info->board = BOARD_B_PLUS;
            info->revision = 1;
            info->max_ram = get_mem_size(1);
            break;
        case 0x11:
        case 0x14:
            info->board = BOARD_CM1;
            info->revision = 1;
            info->max_ram = get_mem_size(1);
            break;
        case 0x12:
        case 0x15:
            info->board = BOARD_A_PLUS;
            info->revision = 1;
            info->max_ram = get_mem_size(0);
            break;
        default:
            return 1;
    }
    return 0;
}

// 0 indicates success, 1 indicates failure. See wiki for more info.
uint8_t get_board_info(board_info_t* info) {
    uint32_t revision_code = get_board_revision();
    if ((revision_code & (1 << 23)) != 0) {
        // New style revision code
        info->revision = revision_code & 0xf;
        info->board = (revision_code >> 4) & 0xff;
        info->cpu = (revision_code >> 12) & 0xf;
        uint8_t mem_key = (revision_code >> 20) & 0b111;
        info->max_ram = get_mem_size(mem_key);
    } else {
        // Old style revision code
        return fill_old_info(info, revision_code);
    }
    return 0;
}
