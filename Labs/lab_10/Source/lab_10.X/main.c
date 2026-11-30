/*
 * Лабораторна робота №10 (методичка №10-11, частина 3).
 * Просте реле напруги: АЦП + клавіатура + РКІ.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 15 методички):
 *   потенціометр 1 кОм — RA0/AN0 (вхідна напруга U);
 *   РКІ HD44780: RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7;
 *   LED-RED — RB4 (реле вимкнено), LED-GREEN — RB5 (реле увімкнено);
 *   клавіатура 3x4: стовпці 1..3 — RC2, RC1, RC0 (через 1 кОм),
 *   рядки A..D — RC4..RC7 (стяжка 10 кОм на GND).
 * При вмиканні з клавіатури вводиться поріг Umax (0..5 В, «#» — OK).
 * U >= Umax — реле ON (зелений), U < Umax — реле OFF (червоний).
 */

#include <xc.h>
#include "LCD.h"

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define LED_RED   PORTBbits.RB4
#define LED_GREEN PORTBbits.RB5

const char KEY_CHAR[4][3] = {
    {'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}, {'*', '0', '#'}
};
const unsigned char COL_MASK[3] = {0x04, 0x02, 0x01};

void init_ports(void)
{
    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;
    TRISA = 0xFF;               // AN0 — аналоговий вхід
    TRISB = 0b11001000;         // RB0..RB2 РКІ, RB4/RB5 — світлодіоди
    TRISC = 0b11110000;         // стовпці — виходи, рядки — входи
    TRISD = 0x00;
    ADCON1 = 0b10001110;        // праве вирівнювання, аналоговий AN0
    ADCON0 = 0b01000001;        // Fosc/8, канал AN0, ADON = 1
}

char scan_keypad(void)
{
    for (unsigned char col = 0; col < 3; col++)
    {
        PORTC = COL_MASK[col];
        __delay_us(50);
        unsigned char rows = PORTC >> 4;
        for (unsigned char row = 0; row < 4; row++)
        {
            unsigned char bit = (unsigned char)(1u << row);
            if (rows & bit)
            {
                __delay_ms(20);
                while ((PORTC >> 4) & bit)
                    ;
                PORTC = 0x00;
                return KEY_CHAR[row][col];
            }
        }
    }
    PORTC = 0x00;
    return 0;
}

// Введення порогу Umax: цифра 0..5, підтвердження «#»
unsigned char input_umax(void)
{
    char key;
    signed char umax = -1;

    lcd_com(0x01);
    lcd_string("Set Umax 0..5 V");
    lcd_com(0xC0);
    lcd_string("Umax = _  <#>=OK");
    while (1)
    {
        key = scan_keypad();
        if (key >= '0' && key <= '5')
        {
            umax = (signed char)(key - '0');
            lcd_com(0xC7);
            lcd_data(key);
        }
        else if (key == '#' && umax >= 0)
            return (unsigned char)umax;
    }
}

unsigned int adc_read(void)
{
    __delay_us(40);
    ADCON0bits.GO_nDONE = 1;
    while (ADCON0bits.GO_nDONE)
        ;
    return ((unsigned int)ADRESH << 8) | ADRESL;
}

void main(void)
{
    unsigned char umax;
    unsigned int mv;

    init_ports();
    lcd_init();
    lcd_com(0x0C);
    umax = input_umax();
    lcd_com(0x01);

    while (1)
    {
        mv = (unsigned int)(((unsigned long)adc_read() * 5000UL) >> 10);
        lcd_com(0x80);
        if (mv >= (unsigned int)umax * 1000)    // порівняння з порогом
        {
            LED_RED = 0;
            LED_GREEN = 1;
            lcd_string("Relay > ON ");
        }
        else
        {
            LED_GREEN = 0;
            LED_RED = 1;
            lcd_string("Relay > OFF");
        }
        lcd_com(0xC0);                          // U=1.79V<  Umax=3
        lcd_string("U=");
        lcd_data('0' + (char)(mv / 1000));
        lcd_data('.');
        lcd_data('0' + (char)((mv % 1000) / 100));
        lcd_data('0' + (char)((mv % 100) / 10));
        lcd_string(mv >= (unsigned int)umax * 1000 ? "V>=" : "V< ");
        lcd_string(" Umax=");
        lcd_data('0' + (char)umax);
        __delay_ms(100);
    }
}
