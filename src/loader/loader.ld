__VIRTUAL_OFFSET = 0x8000000;

SECTIONS
{
    .vector : { */boot.s.o (.vector) }
    .text : {
        */boot.s.o (.text)
        */main.c.o (.text)
        * (.text)
    }
    .rodata : {
        * (.rodata*)
    }
    .data : {
        * (.data)
    }
    .bss : {
        * (.bss)
    }
    /DISCARD/ :
    {
  	*(.ARM.exidx)
    }
    .stack ALIGN(4) : { */boot.s.o (.stack) }

    . += __VIRTUAL_OFFSET;
    __KERNEL_BASE = .;
}

