__VIRTUAL_OFFSET = 0x8000000;

SECTIONS {
    .vector : { 
        */boot.s.o (.vector) 
    }
    .text.boot : {
        */boot.s.o (.text.boot)
    }
    .rodata.boot : {
        */boot.s.o (.rodata*)
    }
    .data.boot : {
        */boot.s.o (.data.boot)
    }
    .bss.boot : {
        */boot.s.o (.bss.boot)
    }
    /DISCARD/ :
    {
  	*(.ARM.exidx)
    }
    .stack.boot ALIGN(4) : { */boot.s.o (.stack.boot) }

    . += __VIRTUAL_OFFSET;
    __KERNEL_BASE = .;
   .text : AT(ADDR(.text) - __VIRTUAL_OFFSET) {
        *(EXCLUDE_FILE (*/boot.s.o) .text)
        *(.rodata*)
    } 
    .data : AT(ADDR(.data) - __VIRTUAL_OFFSET) {
        *(EXCLUDE_FILE (*/boot.s.o) .data)   
    } 
    .bss : AT(ADDR(.bss) - __VIRTUAL_OFFSET) {
        *(EXCLUDE_FILE (*/boot.s.o) .bss)   
    } 

    . = ALIGN(1024 * 1024);
}