/* Offset between virtual and physical addresses */
__VIRTUAL_OFFSET = 0x80000000;

/* Page table starts at 0x4000 and takes up 0x4000 space */
__PT_OFFSET = 0x8000;

SECTIONS {
    .vector : { 
        */boot.s.o (.vector) 
    }
    .text.boot : {
        */boot.s.o (.text)
        */stacks.s.o (.text)
    }
    .rodata.boot : {
        */boot.s.o (.rodata*)
    }
    .data.boot : {
        */boot.s.o (.data)
    }
    .bss.boot : {
        */boot.s.o (.bss)
    }
    /DISCARD/ : {
  	    *(.ARM.exidx)
    }

    . = ALIGN(4);
    . += __PT_OFFSET;
    . += __VIRTUAL_OFFSET;
    __KERNEL_BASE = .;

    .text : AT(ADDR(.text) - __VIRTUAL_OFFSET) {
        *(EXCLUDE_FILE (*/boot.s.o */stacks.s.o) .text)
        *(.rodata*)
    }

    .data : AT(ADDR(.data) - __VIRTUAL_OFFSET){
        *(EXCLUDE_FILE (*/boot.s.o) .data)
     }

    .bss : AT(ADDR(.bss) - __VIRTUAL_OFFSET) {
        *(EXCLUDE_FILE (*/boot.s.o) .bss)
    }

    . = ALIGN(1024 * 1024);
    __KERNEL_TOP = .;
}
