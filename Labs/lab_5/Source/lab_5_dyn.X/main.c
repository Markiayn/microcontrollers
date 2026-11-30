/*
 * Лабораторна робота №5, п. 3.5. Динамічна індикація з
 * відліком часу модулем TMR0 (без переривань).
 * PIC16F84A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 1 методички): сегменти a..g, dp — RB0..RB7,
 * розряд 1 — VT1 від RA2, розряд 2 — VT2 від RA3.
 * TMR0 з дільником 1:64 відмірює 5 мс світіння кожного
 * розряду -> період оновлення індикатора ≈ 10 мс.
 */

#include <xc.h>

#pragma config FOSC = XT, WDTE = OFF, PWRTE = OFF, CP = OFF

#define DIGIT1  PORTAbits.RA2
#define DIGIT2  PORTAbits.RA3

#define NUM_TENS   1            // на індикаторі — 14
#define NUM_UNITS  4

// 1:64 -> 64 мкс на відлік; 78 відліків = 4992 мкс
#define TMR0_5MS  (256 - 78)

const unsigned char MAS[10] = { // коди 0..9 (dp g f e d c b a)
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

// Очікування 5 мс: TMR0 заряджено, чекаємо прапорець T0IF
void wait_5ms(void)
{
    TMR0 = TMR0_5MS;            // запис також обнуляє дільник
    INTCONbits.T0IF = 0;
    while (!INTCONbits.T0IF)    // T0IF = 1 при переході FFh -> 00h
        ;
}

void main(void)
{
    TRISA = 0b00010011;         // RA2, RA3 — виходи
    TRISB = 0x00;               // сегменти — виходи
    PORTB = 0x00;
    DIGIT1 = 0;
    DIGIT2 = 0;
    // T0CS = 0 (Fosc/4), PSA = 0 (дільник на TMR0), 1:64
    OPTION_REG = 0b10000101;
    INTCON = 0;                 // переривання не використовуються

    while (1)
    {
        PORTB = MAS[NUM_TENS];  // розряд 1 — десятки
        DIGIT1 = 1;
        wait_5ms();
        DIGIT1 = 0;

        PORTB = MAS[NUM_UNITS]; // розряд 2 — одиниці
        DIGIT2 = 1;
        wait_5ms();
        DIGIT2 = 0;
    }
}
