#ifndef GLYPHS_H
#define GLYPHS_H

/*
* For this, many thanks to babbleberry and his Github, as well
* as his tutorial series. This should be code page 437
*/

#define GLYPH_WIDTH 8
#define GLYPH_HEIGHT 8
#define GLYPH_SIZE GLYPH_WIDTH * GLYPH_HEIGHT

/**
* Code Page 437 bitmap font
*/
extern const unsigned char font[256][GLYPH_SIZE];
extern const char logo[];

#endif
