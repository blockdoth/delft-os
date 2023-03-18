#include "../hardware/uart.h"
#include "../loader/mailbox.h"
#include "../stdlib/format.h"
#include "page.h"
#include "devicetree.h"

int main(void) {

    void *dtb;
    asm("mov %0, r2" : "=r"(dtb));

    enable_vm();

    uart_init();

    println("DTB pointer @ 0x{}", F((uint32_t)dtb, .base=16));

    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("[ERROR]: Failed to get memory");
    } else {
        // FIXME: will return addr 0, size 0 - mailbox doesn't like ARM MMU enabled
        println("VC: ARM RAM from 0x{}; size= 0x{}", F(mem_info.addr, .base=16), F(mem_info.size, .base=16));
    }

    device_info_t devinfo = parse_device_tree(dtb);
    if (devinfo.memory_map_size > 0 && devinfo.parse_error == DT_PARSE_SUCCESS) {
        println("DTB: ARM RAM from 0x{}; size= 0x{}", F(devinfo.memory_map[0].addr, .base=16), F(devinfo.memory_map[0].size, .base=16));
    }

    println("something");

    println("another");

    while (1) {
        asm("nop");
    }
}
