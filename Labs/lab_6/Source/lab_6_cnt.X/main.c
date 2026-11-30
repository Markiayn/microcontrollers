/*
 * Лабораторна робота №6, ч.2. Лічильник натискань кнопки
 * з динамічною індикацією в обробнику переривання TMR0.
 * PIC16F84A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 8 методички):
 *   кнопка — RA0 (підтяжка 10 кОм до +5 В, натиснуто = 0);
 *   сегменти a..g, dp — RB0..RB7;
 *   розряд 1 (десятки) — VT1 від RA2,
 *   розряд 2 (одиниці) — VT2 від RA3.
 * Основна програма опитує кнопку (рис. 9), обробник
 * переривання виводить кількість натискань (рис. 10).
 */

#include <xc.h>

#pragma config FOSC = XT, WDTE = OFF, PWRTE = OFF, CP = OFF

#define _XTAL_FREQ 4000000

#define BUTTON  PORTAbits.RA0   // 0 — кнопку натиснуто
#define DIGIT1  PORTAbits.RA2
#define DIGIT2  PORTAbits.RA3

#define TMR0_START (256 - 78)   // 1:64 -> 4992 мкс

const unsigned char M[10] = {   // коди 0..9 (dp g f e d c b a)
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

// Дані, що передаються в обробник переривання
volatile unsigned char des;     // десятки
volatile unsigned char odn;     // одиниці
volatile unsigned char digit;   // поточний розряд

// Обробник переривання: динамічна індикація (рис. 10)
void __interrupt() isr(void)
{
    if (INTCONbits.T0IF)
    {
        TMR0 = TMR0_START;
        INTCONbits.T0IF = 0;
        DIGIT1 = 0;             // погасити розряди
        DIGIT2 = 0;
        if (digit == 0)
        {
            PORTB = M[des];     // десятки -> розряд 1
            DIGIT1 = 1;
            digit = 1;
        }
        else
        {
            PORTB = M[odn];     // одиниці -> розряд 2
            DIGIT2 = 1;
            digit = 0;
        }
    }
}

void init(void)
{
    PORTA = 0x00;
    PORTB = 0x00;
    TRISA = 0b00010001;         // RA0 — вхід кнопки, RA2/RA3 — виходи
    TRISB = 0x00;
    OPTION_REG = 0b10000101;    // TMR0: Fosc/4, дільник 1:64
    TMR0 = TMR0_START;
    des = 0;
    odn = 0;
    digit = 0;
    INTCONbits.T0IF = 0;
    INTCONbits.T0IE = 1;
    INTCONbits.GIE = 1;
}

void main(void)
{
    unsigned char tmp = 0;      // кількість натискань
    unsigned char d, o;

    init();
    while (1)
    {
        while (BUTTON == 1);    // чекати натискання
        __delay_ms(20);         // пауза від брязкоту
        if (BUTTON == 1)
            continue;           // це була завада
        while (BUTTON == 0);    // чекати відпускання
        __delay_ms(20);

        tmp++;                  // ще одне натискання
        if (tmp > 99)
            tmp = 0;            // дворозрядний ССІ: 0..99

        d = 0;                  // розклад на десятки й одиниці
        o = tmp;                // відніманням 10 (рис. 9)
        while (o >= 10)
        {
            o -= 10;
            d++;
        }
        INTCONbits.GIE = 0;     // передати обидві цифри разом
        des = d;
        odn = o;
        INTCONbits.GIE = 1;
    }
}
