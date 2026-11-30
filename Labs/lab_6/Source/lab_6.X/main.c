/*
 * Лабораторна робота №6, ч.1. Налагодження програми обробки
 * переривання від модуля TMR0 (програма ПР4).
 * PIC16F84A, Fosc = 4 МГц (Tцикл = 1 мкс), MPLAB X, XC8.
 *
 * Схема (рис. 1 методички):
 *   сегменти a..g, dp — RB0..RB7 (через резистори 500 Ом);
 *   розряд 1 — транзистор VT1 (база від RA2),
 *   розряд 2 — транзистор VT2 (база від RA3);
 *   жовтий світлодіод — RA1 (через 100 Ом).
 * Переривання TMR0 (дільник 1:64) виконує динамічну
 * індикацію числа 14; основна програма блимає LED RA1
 * з періодичністю 0,5 с на програмних затримках.
 */

#include <xc.h>

// 1. Конфігурація: XT, WDT вимкнено
#pragma config FOSC = XT, WDTE = OFF, PWRTE = OFF, CP = OFF

#define _XTAL_FREQ 4000000

// 2. Виводи
#define LED     PORTAbits.RA1
#define DIGIT1  PORTAbits.RA2
#define DIGIT2  PORTAbits.RA3

// 3. Число на індикаторі — номер у журналі групи
#define NUM_TENS   1
#define NUM_UNITS  4

// 4. TMR0: 1:64, 78 відліків -> 78 * 64 = 4992 мкс
#define TMR0_START (256 - 78)

// Коди символів 0..9 для ССІ (біти: dp g f e d c b a)
const unsigned char MAS[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

volatile unsigned char digit;   // 0 — десятки, 1 — одиниці

// 5. Обробник переривання: перемикання розрядів ССІ
void __interrupt() isr(void)
{
    if (INTCONbits.T0IF)        // джерело — переповнення TMR0
    {
        TMR0 = TMR0_START;      // новий інтервал 5 мс
        INTCONbits.T0IF = 0;    // скинути прапорець
        DIGIT1 = 0;             // погасити обидва розряди
        DIGIT2 = 0;
        if (digit == 0)
        {
            PORTB = MAS[NUM_TENS];  // код десятків
            DIGIT1 = 1;             // засвітити розряд 1
            digit = 1;
        }
        else
        {
            PORTB = MAS[NUM_UNITS]; // код одиниць
            DIGIT2 = 1;             // засвітити розряд 2
            digit = 0;
        }
    }
}

// 6. Ініціалізація портів
void init_ports(void)
{
    PORTA = 0x00;
    PORTB = 0x00;
    TRISA = 0b00010001;         // RA1, RA2, RA3 — виходи
    TRISB = 0x00;               // сегменти — виходи
}

// 7. Ініціалізація TMR0 і переривань
void init_tmr0(void)
{
    // RBPU=1, T0CS=0 (Fosc/4), PSA=0 (дільник на TMR0),
    // PS2..PS0 = 101 -> 1:64
    OPTION_REG = 0b10000101;
    TMR0 = TMR0_START;
    digit = 0;
    INTCONbits.T0IF = 0;
    INTCONbits.T0IE = 1;        // дозволити переривання TMR0
    INTCONbits.GIE = 1;         // глобальний дозвіл
}

void main(void)
{
    init_ports();
    init_tmr0();

    while (1)                   // основна програма
    {
        LED = 1;                // LED світиться 0,5 с
        __delay_ms(500);
        LED = 0;                // LED погашено 0,5 с
        __delay_ms(500);
    }
}
