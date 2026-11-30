/*
 * LCD.c — функції роботи з РКІ HD44780 (8-розрядна шина).
 */
#include "LCD.h"

// Строб запису: дані фіксуються РКІ по спаду E
void zapys(void)
{
    LCD_E = 1;
    __delay_us(1);              // тривалість імпульсу E
    LCD_E = 0;
}

// Передача команди: RS = 0, R/W = 0
void lcd_com(unsigned char com)
{
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_DATA = com;
    zapys();
    if (com <= 0x03)            // Clear / Return home
        __delay_us(1600);       // виконуються 1,53 мс
    else
        __delay_us(50);         // решта команд — 39 мкс
}

// Передача даних (код символу): RS = 1, R/W = 0
void lcd_data(unsigned char dat)
{
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_DATA = dat;
    zapys();
    __delay_us(50);             // запис у DDRAM — 43 мкс
}

// Ініціалізація РКІ у 8-розрядному режимі
void lcd_init(void)
{
    __delay_ms(40);             // після вмикання живлення > 30 мс
    lcd_com(0x38);              // 8 біт, 2 рядки, шрифт 5x8
    lcd_com(0x0F);              // дисплей увімк., курсор, блимання
    lcd_com(0x01);              // очищення дисплея
    lcd_com(0x06);              // інкремент адреси, без зсуву
}

// Виведення рядка, що закінчується нулем
void lcd_string(const char *s)
{
    while (*s)
        lcd_data(*s++);
}
