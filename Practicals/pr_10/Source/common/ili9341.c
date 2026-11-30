/*
 * ili9341.c — драйвер РКІ ILI9341 для моделювання в SimulIDE.
 * Набір команд MIPI DCS той самий, що в PCF8833 (01, 11, 29, 2A, 2B,
 * 2C, 36, 3A), відмінності: окремий вивід D/C замість 9-го біта,
 * координати по 2 байти, колір 16 біт RGB 5:6:5.
 */
#include "lcd_drv.h"

// У SimulIDE 1.1 передача через MSSP (SPI Master) PIC16F877 не
// завершується, тому для моделювання байт передається програмно
// (SPI режим 0, старший біт першим) на тих самих виводах SCK/SDO.
#define SCK PORTCbits.RC3
#define SDO PORTCbits.RC5

void lcd_trans(unsigned char b)
{
    for (unsigned char i = 0; i < 8; i++)
    {
        SDO = (b & 0x80) ? 1 : 0;
        SCK = 1;
        SCK = 0;
        b <<= 1;
    }
}

static void com(unsigned char c)
{
    LCD_DC = 0;
    LCD_CS = 0;
    lcd_trans(c);
    LCD_CS = 1;
}

static void dat(unsigned char d)
{
    LCD_DC = 1;
    LCD_CS = 0;
    lcd_trans(d);
    LCD_CS = 1;
}

void lcd_init(void)
{
    TRISC &= 0b10010010;        // RC0, RC2, RC3, RC5, RC6 — виходи
    LCD_CS = 1;
    SSPCON = 0x00;              // MSSP вимкнено — програмний SPI
    PORTCbits.RC3 = 0;

    LCD_RST = 0;
    __delay_ms(1);
    LCD_RST = 1;
    __delay_ms(10);
    com(0x01);                  // SWRESET
    __delay_ms(5);
    com(0x11);                  // SLEEPOUT
    __delay_ms(10);
    com(0x3A);                  // COLMOD — 16 біт
    dat(0x55);
    com(0x36);                  // MADCTL — MX (дзеркало X) + BGR
    dat(0x48);
    com(0x29);                  // DISPON
}

void lcd_window(unsigned char x0, unsigned char y0,
                unsigned char x1, unsigned char y1)
{
    com(0x2A);                  // CASET
    dat(0); dat(x0); dat(0); dat(x1);
    com(0x2B);                  // PASET
    dat(0); dat(y0); dat(0); dat(y1);
    com(0x2C);                  // RAMWR
}

// 12 біт RGB 4:4:4 -> 16 біт RGB 5:6:5
static unsigned int to565(unsigned int c)
{
    unsigned char r = (unsigned char)((c >> 8) & 0x0F);
    unsigned char g = (unsigned char)((c >> 4) & 0x0F);
    unsigned char b = (unsigned char)(c & 0x0F);
    return ((unsigned int)((r << 1) | (r >> 3)) << 11)
         | ((unsigned int)((g << 2) | (g >> 2)) << 5)
         | (unsigned int)((b << 1) | (b >> 3));
}

void lcd_put2(unsigned int a, unsigned int b)
{
    unsigned int x = to565(a), y = to565(b);
    LCD_DC = 1;
    LCD_CS = 0;
    lcd_trans((unsigned char)(x >> 8));
    lcd_trans((unsigned char)x);
    lcd_trans((unsigned char)(y >> 8));
    lcd_trans((unsigned char)y);
    LCD_CS = 1;
}

void lcd_fill_color(unsigned int c, unsigned int n)
{
    unsigned int c16 = to565(c);
    unsigned char hi = (unsigned char)(c16 >> 8), lo = (unsigned char)c16;

    LCD_DC = 1;
    LCD_CS = 0;
    for (unsigned int i = 0; i < n; i++)
    {
        lcd_trans(hi);
        lcd_trans(lo);
    }
    LCD_CS = 1;
}
