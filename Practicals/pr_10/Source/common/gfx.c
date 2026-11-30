/*
 * gfx.c — графічні примітиви поверх драйвера lcd_drv.h.
 * Колір — 12 біт 0xRGB.
 */
#include "lcd_drv.h"
#include "font8x8.h"

static unsigned char cur_x, cur_y;          // позиція курсора

// Заливка прямокутної області (BOX_DRW): одне вікно + n пікселів,
// контролер сам переходить на наступний рядок (Wrap-Around)
void BOX_DRW(unsigned char x0, unsigned char y0,
             unsigned char x1, unsigned char y1, unsigned int color)
{
    lcd_window(x0, y0, x1, y1);
    lcd_fill_color(color, (unsigned int)(x1 - x0 + 1) * (y1 - y0 + 1));
}

void CURSOR_XY(unsigned char x, unsigned char y)    // курсор у [X;Y]
{
    cur_x = x;
    cur_y = y;
}

void COLOR_XY(unsigned int color)                   // піксель під курсором
{
    if (cur_x >= LCD_W || cur_y >= LCD_H)
        return;
    lcd_window(cur_x, cur_y, cur_x, cur_y);
    lcd_fill_color(color, 1);
}

static void pixel(int x, int y, unsigned int color)
{
    if (x < 0 || y < 0)
        return;
    CURSOR_XY((unsigned char)x, (unsigned char)y);
    COLOR_XY(color);
}

// Відрізок: алгоритм Брезенхема (цілочисельний, будь-який нахил,
// тобто всі комбінації знаків у Y = (+/-a)X + (+/-c))
void LINE_XY(int x0, int y0, int x1, int y1, unsigned int color)
{
    int dx = x1 > x0 ? x1 - x0 : x0 - x1;
    int dy = y1 > y0 ? y0 - y1 : y1 - y0;      // -|dy|
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2;

    while (1)
    {
        pixel(x0, y0, color);
        if (x0 == x1 && y0 == y1)
            break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

// Коло: алгоритм Брезенхема для рівняння x^2 + y^2 = R^2,
// по 8 симетричних точок на кожному кроці
void CIRCLE(int x0, int y0, int r, unsigned int color)
{
    int x = 0, y = r, d = 3 - 2 * r;

    while (y >= x)
    {
        pixel(x0 + x, y0 + y, color); pixel(x0 - x, y0 + y, color);
        pixel(x0 + x, y0 - y, color); pixel(x0 - x, y0 - y, color);
        pixel(x0 + y, y0 + x, color); pixel(x0 - y, y0 + x, color);
        pixel(x0 + y, y0 - x, color); pixel(x0 - y, y0 - x, color);
        if (d < 0)
            d += 4 * x + 6;
        else
        {
            d += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

// Символ 8x8: вікно 8x8, 64 пікселі рядок за рядком
void CHAR_XY(unsigned char x, unsigned char y, char c,
             unsigned int fg, unsigned int bg)
{
    const char *p = FONT_CHARS;
    unsigned char idx = 0;
    while (p[idx] && p[idx] != c)
        idx++;
    if (!p[idx])
        idx = 0;                            // невідомий символ — пробіл
    lcd_window(x, y, x + 7, y + 7);
    for (unsigned char row = 0; row < 8; row++)
    {
        unsigned char bits = FONT8X8[idx][row];
        for (unsigned char col = 0; col < 8; col += 2)  // по 2 пікселі
            lcd_put2((bits & (0x80 >> col)) ? fg : bg,
                     (bits & (0x40 >> col)) ? fg : bg);
    }
}

void STRING_XY(unsigned char x, unsigned char y, const char *s,
               unsigned int fg, unsigned int bg)
{
    while (*s)
    {
        CHAR_XY(x, y, *s++, fg, bg);
        x += 8;
    }
}
