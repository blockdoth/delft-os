SECTIONS
{
    .vector : { boot.o (.vector) }
    .text : {
        boot.o (.text)
        main.o (.text)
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
    .stack ALIGN(4) : { boot.o (.stack) }
}
