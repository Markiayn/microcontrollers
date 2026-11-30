/*
 * Лабораторна робота №7 (тема 1). Спряження РКІ з
 * мікроконтролером. PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 1 методички): РКІ LM016L (HD44780, 16x2),
 * RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7.
 * На РКІ виводяться ім'я та прізвище латиницею.
 */

#include <xc.h>

// Конфігурація для кварцу 4 МГц
#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define _XTAL_FREQ 4000000

#define LCD_RS    PORTBbits.RB0   // 0 — команда, 1 — дані
#define LCD_RW    PORTBbits.RB1   // 0 — запис у РКІ
#define LCD_E     PORTBbits.RB2   // строб
#define LCD_DATA  PORTD           // шина даних D0..D7

// Строб запису: дані фіксуються РКІ по спаду E
void zapys(void)
{
    LCD_E = 1;
    __delay_us(1);
    LCD_E = 0;
}

// Передача команди (RS = 0) з очікуванням її виконання
void lcd_com(unsigned char com)
{
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_DATA = com;
    zapys();
    if (com <= 0x03)            // Clear / Return home — 1,53 мс
        __delay_us(1600);
    else                        // решта команд — 39 мкс
        __delay_us(50);
}

// Передача коду символу (RS = 1)
void lcd_data(unsigned char dat)
{
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_DATA = dat;
    zapys();
    __delay_us(50);
}

// Ініціалізація РКІ, 8-розрядний інтерфейс
void lcd_init(void)
{
    __delay_ms(40);             // > 30 мс після вмикання
    lcd_com(0x38);              // 8 біт, 2 рядки, 5x8
    lcd_com(0x0C);              // дисплей увімк., курсор вимк.
    lcd_com(0x01);              // очищення
    lcd_com(0x06);              // інкремент адреси
}

// Виведення рядка, що закінчується нулем
void lcd_string(const char *s)
{
    while (*s)
        lcd_data(*s++);
}

void main(void)
{
    PORTB = 0x00;               // ініціалізація портів
    PORTD = 0x00;
    TRISB = 0b11111000;         // RB0..RB2 — виходи
    TRISD = 0x00;               // RD0..RD7 — виходи
    lcd_init();                 // ініціалізація РКІ

    lcd_com(0x80 + 4);          // рядок 1, позиція 4
    lcd_string("Markiian");
    lcd_com(0xC0 + 2);          // рядок 2, позиція 2
    lcd_string("Kobyletskyi");

    while (1)
        ;
}
