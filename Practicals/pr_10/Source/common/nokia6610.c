/*
 * nokia6610.c — драйвер РКІ Nokia 6610 (контролер PCF8833).
 * Посилка 9 біт: D/C (0 — команда, 1 — дані) + 8 біт, старшим уперед.
 * 8-бітний MSSP не формує 9 тактів, тому посилка передається двома
 * байтами при CS = 0: [D/C b7..b1] [b0 x x x x x x x]; після підйому
 * CS контролер відкидає неповне друге 9-бітне слово (7 зайвих бітів).
 */
#include "lcd_drv.h"

// Передача байта по SPI: запис у SSPBUF, очікування BF
void lcd_trans(unsigned char b)
{
    PIR1bits.SSPIF = 0;
    SSPBUF = b;
    while (!PIR1bits.SSPIF)     // кінець передачі байта
        ;
    (void)SSPBUF;               // скинути BF
}

void lcd_trans_com(unsigned char c)         // команда: D/C = 0
{
    LCD_CS = 0;
    lcd_trans(c >> 1);                      // 0, c7..c1
    lcd_trans((unsigned char)(c << 7));     // c0 + 7 зайвих бітів
    LCD_CS = 1;
}

void lcd_trans_data(unsigned char d)        // дані: D/C = 1
{
    LCD_CS = 0;
    lcd_trans((unsigned char)(0x80 | (d >> 1)));
    lcd_trans((unsigned char)(d << 7));
    LCD_CS = 1;
}

// Ініціалізація за рис. 2 / рис. 9 методички
void lcd_init(void)
{
    TRISC &= 0b10010011;        // RC2, RC3, RC5, RC6 — виходи
    LCD_CS = 1;
    SSPSTAT = 0x40;             // CKE = 1 — зсув по фронту, режим 0
    SSPCON = 0x20;              // SSPEN = 1, SPI Master, Fosc/4 = 1 МГц

    LCD_RST = 0;                // апаратне скидання
    __delay_ms(1);
    LCD_RST = 1;
    __delay_ms(10);

    lcd_trans_com(0x01);        // SWRESET — програмне скидання
    lcd_trans_com(0x11);        // SLEEPOUT — вихід зі сну
    lcd_trans_com(0x03);        // BSTRON — підвищувач напруги
    __delay_ms(10);
    lcd_trans_com(0x29);        // DISPON — дисплей увімкнено
    lcd_trans_com(0x13);        // NORON — нормальний режим
    lcd_trans_com(0x2B);        // PASET — рядки 0..131
    lcd_trans_data(0x00);
    lcd_trans_data(0x83);
    lcd_trans_com(0x2A);        // CASET — стовпці 0..131
    lcd_trans_data(0x00);
    lcd_trans_data(0x83);
    __delay_ms(5);
    lcd_trans_com(0x2C);        // RAMWR
    __delay_ms(50);
    lcd_trans_com(0x21);        // INVON — інверсія (за методичкою)
    lcd_trans_com(0x3A);        // COLMOD — 12 біт на піксель
    lcd_trans_data(0x03);
    __delay_ms(5);
    lcd_trans_com(0x36);        // MADCTL — напрям адресування
    lcd_trans_data(0x20);
    lcd_trans_com(0x25);        // SETCON — контрастність
    lcd_trans_data(0x3A);
}

// Вікно запису: CASET (стовпці X), PASET (рядки Y), RAMWR.
// Далі пам'ять пікселів заповнюється з автоінкрементом і
// переходом на новий рядок (Wrap-Around and Auto Increment).
void lcd_window(unsigned char x0, unsigned char y0,
                unsigned char x1, unsigned char y1)
{
    lcd_trans_com(0x2A);
    lcd_trans_data(x0);
    lcd_trans_data(x1);
    lcd_trans_com(0x2B);
    lcd_trans_data(y0);
    lcd_trans_data(y1);
    lcd_trans_com(0x2C);
}

// Два пікселі різних кольорів: RRRRGGGG BBBBrrrr ggggbbbb
void lcd_put2(unsigned int a, unsigned int b)
{
    lcd_trans_data((unsigned char)(a >> 4));
    lcd_trans_data((unsigned char)(((a & 0x0F) << 4) | (b >> 8)));
    lcd_trans_data((unsigned char)b);
}

// 12 біт на піксель: 2 пікселі = 3 байти RRRRGGGG BBBBRRRR GGGGBBBB
void lcd_fill_color(unsigned int c, unsigned int n)
{
    unsigned char b1 = (unsigned char)(c >> 4);
    unsigned char b2 = (unsigned char)(((c & 0x0F) << 4) | (c >> 8));
    unsigned char b3 = (unsigned char)c;
    for (unsigned int i = 0; i < (n + 1) / 2; i++)
    {
        lcd_trans_data(b1);
        lcd_trans_data(b2);
        lcd_trans_data(b3);
    }
}
