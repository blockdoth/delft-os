__VIRTUAL_OFFSET = 0x8000000;

SECTIONS
{
    .vector : { boot.o (.vector) }
    .text : {
        boot.o (.text)
        boot.o (.data)
        main.o (.text)
        main.o (.rodata*)
        main.o (.data)
        main.o (.bss)
    }
    /DISCARD/ :
    {
  	*(.ARM.exidx)
    }
    .stack ALIGN(4) : { boot.o (.stack) }

    . += __VIRTUAL_OFFSET;
    __KERNEL_BASE = .;

    .vector : { boot.o (.vector) }
    .text : {
        boot.o (.text)
        boot.o (.data)
        main.o (.text)
        main.o (.rodata*)
        main.o (.data)
        main.o (.bss)
    }
    /DISCARD/ :
    {
  	*(.ARM.exidx)
    }
    .stack ALIGN(4) : { boot.o (.stack) }
}
