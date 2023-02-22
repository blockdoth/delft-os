BOOT_START_ADDR = 0x9000;

SECTIONS
{
    .vector : { boot.o (.vector) }
    . = BOOT_START_ADDR;
    .text : { boot.o (.text) }
}
