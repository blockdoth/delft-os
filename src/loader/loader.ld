SECTIONS
{
    .vector : { boot.o (.vector) }
    .text : {
        boot.o (.text)
        main.o (.text)
    }
    /DISCARD/ :
    {
  	*(.ARM.exidx)
    }
    .stack : { boot.o (.stack) }
}
