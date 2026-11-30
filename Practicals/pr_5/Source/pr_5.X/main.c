/*
 * Практична робота №5. Керування алфавітно-символьним РКІ.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 1 методички): РКІ LM016L (HD44780, 16x2),
 * RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7.
 * На РКІ виводяться ім'я та прізвище латиницею.
 */

#include <xc.h>
#include "LCD.h"

// Конфігурація для кварцу 4 МГц
#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

// Ініціалізація портів
void init_ports(void)
{
    PORTB = 0x00;
    PORTD = 0x00;
    TRISB = 0b11111000;         // RB0..RB2 — виходи керування РКІ
    TRISD = 0x00;               // RD0..RD7 — шина даних
}

void main(void)
{
    init_ports();
    lcd_init();

    lcd_com(LCD_LINE1);         // рядок 1, позиція 0
    lcd_string("Markiian");
    lcd_com(LCD_LINE2);         // рядок 2, позиція 0
    lcd_string("Kobyletskyi");

    while (1)                   // зображення лишається на РКІ
        ;
}
