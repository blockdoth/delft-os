SECTIONS
{
    .text : {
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
}

