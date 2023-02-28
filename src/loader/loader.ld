SECTIONS
{
    .vector : { boot.o (.vector) }
    .text : {
        boot.o (.text)
        main.o (.text)
        main.o (.rodata*)
        main.o (.data)
        main.o (.bss)
    }
    /DISCARD/ :
    {
  	*(.ARM.exidx)
    }
    .stack ALIGN(8) : { boot.o (.stack) }
}
