/* gfx.h — графічні примітиви (поле 132x132, колір 0xRGB) */
#ifndef GFX_H
#define GFX_H

#define C_BLACK  0x000
#define C_WHITE  0xFFF
#define C_RED    0xF00
#define C_GREEN  0x0F0
#define C_BLUE   0x00F
#define C_YELLOW 0xFF0
#define C_CYAN   0x0FF
#define C_NAVY   0x013
#define C_ORANGE 0xF80

void BOX_DRW(unsigned char x0, unsigned char y0,
             unsigned char x1, unsigned char y1, unsigned int color);
void CURSOR_XY(unsigned char x, unsigned char y);
void COLOR_XY(unsigned int color);
void LINE_XY(int x0, int y0, int x1, int y1, unsigned int color);
void CIRCLE(int x0, int y0, int r, unsigned int color);
void CHAR_XY(unsigned char x, unsigned char y, char c,
             unsigned int fg, unsigned int bg);
void STRING_XY(unsigned char x, unsigned char y, const char *s,
               unsigned int fg, unsigned int bg);

#endif
