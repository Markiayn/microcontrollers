/*
 * Лабораторна робота №8 (методичка №7-8, тема 2).
 * Взаємодія клавіатурної матриці та символьного РКІ.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * РКІ HD44780 16x2: RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7.
 * Клавіатура 3x4 (рис. 7 методички):
 *   стовпці (виходи, активна «1», через 1 кОм):
 *     стовпець 1 — RC2, стовпець 2 — RC1, стовпець 3 — RC0;
 *   рядки (входи, стяжка 10 кОм на GND):
 *     A (1 2 3) — RC4, B (4 5 6) — RC5, C (7 8 9) — RC6, D (* 0 #) — RC7.
 * Символ натиснутої кнопки виводиться на РКІ: "PRESS <символ>".
 */

#include <xc.h>
#include "LCD.h"

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

// Символ кожної кнопки [рядок][стовпець]
const char KEY_CHAR[4][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'},
    {'*', '0', '#'}
};

// Маска стовпця: 1 — RC2, 2 — RC1, 3 — RC0
const unsigned char COL_MASK[3] = {0x04, 0x02, 0x01};

void init_ports(void)
{
    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;
    TRISB = 0b11111000;         // керування РКІ
    TRISC = 0b11110000;         // RC0..RC2 — стовпці, RC4..RC7 — рядки
    TRISD = 0x00;               // шина даних РКІ
}

// Сканування клавіатури: повертає символ або 0, якщо не натиснуто
char scan_keypad(void)
{
    for (unsigned char col = 0; col < 3; col++)
    {
        PORTC = COL_MASK[col];          // «1» на один стовпець
        __delay_us(50);                 // встановлення рівнів
        unsigned char rows = PORTC >> 4;
        for (unsigned char row = 0; row < 4; row++)
        {
            unsigned char bit = (unsigned char)(1u << row);
            if (rows & bit)             // «1» у рядку — кнопку натиснуто
            {
                __delay_ms(20);         // пауза від брязкоту
                while ((PORTC >> 4) & bit)
                    ;                   // чекати відпускання
                PORTC = 0x00;
                return KEY_CHAR[row][col];
            }
        }
    }
    PORTC = 0x00;
    return 0;
}

void main(void)
{
    char key;

    init_ports();
    lcd_init();
    lcd_com(0x0C);                      // курсор вимкнено
    lcd_com(0x80 + 1);
    lcd_string("Keyboard - LCD");
    lcd_com(0xC0 + 4);
    lcd_string("PRESS");

    while (1)                           // опитування ~ кожні 1 мс
    {
        key = scan_keypad();
        if (key != 0)
        {
            lcd_com(0xC0 + 10);         // позиція після "PRESS "
            lcd_data(key);              // символ натиснутої кнопки
        }
    }
}
