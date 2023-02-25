SECTIONS
{
    .vector : { boot.o (.vector) }
    .text : {
        boot.o (.text)
        main.o (.text)
    }
    .ARM.exidx : {
        *(.ARM.exidx)
    }
    .stack : { boot.o (.stack) }
}
