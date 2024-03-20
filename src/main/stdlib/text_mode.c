#include "stdlib/text_mode.h"
#include "glyphs.h"

// NOTE: the framebuffer must be setup first, as otherwise also the text cursor will be
// unintialised, not to mention the memory that we want to write to.

// Writing text to the screen at the current cursor position
// param: string, the string that will be written
// return (TODO:) the number of characters written

/*
* Method to write a newline, when the cursor reaches the bottom of the screen
* then it will shift the entire buffer (TODO: using DMA)
* and allow you to continue writing to the screen for ease of use
*/
void write_newline() {
    text_cursor.y += GLYPH_HEIGHT;
    text_cursor.x = 0;

    // if there is a newline at the bottom of
    // the screen then we must shift everything
    // for this we should copy and shift the entire memory
    // this is probably best done with the DMA
    // TODO: use a DMA here, like a normal person

    // we must shift is an entire GLYPH_HEIGHT
}

