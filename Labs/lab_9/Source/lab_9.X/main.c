/*
 * Лабораторна робота №9 (методичка №10-11, частина 1).
 * Робота з модулем АЦП: код на світлодіоди портів B і C.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 1 методички): потенціометр RV1 між +5 В і
 * загальним проводом, повзунок — RA0/AN0.
 * Результат 10-бітного перетворення:
 *   ADRESH (біти 9..8) — світлодіоди RB1..RB0,
 *   ADRESL (біти 7..0) — світлодіоди RC7..RC0.
 */

#include <xc.h>

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define _XTAL_FREQ 4000000

void init_ports(void)
{
    PORTB = 0x00;
    PORTC = 0x00;
    TRISA = 0xFF;               // RA0/AN0 — аналоговий вхід
    TRISB = 0x00;               // RB0, RB1 — старші біти
    TRISC = 0x00;               // RC0..RC7 — молодші біти
}

void init_adc(void)
{
    // ADFM = 1 — праве вирівнювання (ADRESH = 000000xx),
    // PCFG3:0 = 1110 — аналоговий лише AN0, Vref = Vdd/Vss
    ADCON1 = 0b10001110;
    // ADCS1:0 = 01 — Fosc/8 (Tad = 2 мкс при 4 МГц),
    // CHS2:0 = 000 — канал AN0, ADON = 1 — модуль увімкнено
    ADCON0 = 0b01000001;
}

unsigned int adc_read(void)
{
    __delay_us(40);             // заряд конденсатора Chold
    ADCON0bits.GO_nDONE = 1;    // старт перетворення
    while (ADCON0bits.GO_nDONE) // чекати завершення (~12 Tad)
        ;
    return ((unsigned int)ADRESH << 8) | ADRESL;
}

void main(void)
{
    unsigned int code;

    init_ports();
    init_adc();
    while (1)                   // безперервне вимірювання
    {
        code = adc_read();
        PORTB = (unsigned char)(code >> 8);   // біти 9..8
        PORTC = (unsigned char)code;          // біти 7..0
    }
}
