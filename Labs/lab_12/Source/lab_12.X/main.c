/*
 * Лабораторна робота №12 (методичка №11_12, розділ 4.6).
 * «Термінальний вольтметр»: АЦП + USART + керуючі ESC-послідовності.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 14): потенціометр 1 кОм — RA0/AN0; результат АЦП —
 * RB1..RB0 (ADRESH) і RD7..RD0 (ADRESL); TX/RX — термінал 9600 8N1.
 * STAGE задає етап виведення, як на рис. 15–18 методички:
 *   1 — неформатований потік кодів, 2 — окремі рядки,
 *   3 — "Uin = x,xx V", 4 — рамка з ESC-послідовностями.
 */

#include <xc.h>
#include <stdio.h>

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define _XTAL_FREQ 4000000
#ifndef STAGE
#define STAGE 4
#endif

void putch(char c)
{
    while (!PIR1bits.TXIF)
        ;
    TXREG = c;
}

void init(void)
{
    TRISA = 0xFF;
    TRISB = 0x00;
    TRISD = 0x00;
    PORTB = 0x00;
    PORTD = 0x00;
    ADCON1 = 0b10001110;        // праве вирівнювання, аналоговий AN0
    ADCON0 = 0b01000001;        // Fosc/8, AN0, ADON = 1
    TRISCbits.TRISC6 = 0;
    TRISCbits.TRISC7 = 1;
    SPBRG = 25;                 // 9600 біт/с
    TXSTA = 0b00100100;
    RCSTA = 0b10010000;
}

unsigned int adc_read(void)
{
    __delay_us(40);
    ADCON0bits.GO_nDONE = 1;
    while (ADCON0bits.GO_nDONE)
        ;
    PORTB = ADRESH;             // світлодіоди старших бітів
    PORTD = ADRESL;             // світлодіоди молодших бітів
    return ((unsigned int)ADRESH << 8) | ADRESL;
}

#if STAGE == 4
// Рамка: ESC[2J — очищення, ESC[r;cH — курсор, ESC[7m — інверсія
void frame(void)
{
    printf("\033[2J\033[0m");
    printf("\033[2;3H+-------------------+");
    printf("\033[3;3H|\033[7m    DC-VOLTMETR    \033[0m|");
    printf("\033[4;3H+---------+---------+");
    printf("\033[5;3H| Uin     |         |");
    printf("\033[6;3H+---------+---------+");
    printf("\033[7;3H| ADC     |         |");
    printf("\033[8;3H+---------+---------+");
    printf("\033[10;3HKN-42 Kobyletskyi M.");
}
#endif

void main(void)
{
    unsigned int code, mv;

    init();
#if STAGE == 4
    frame();
#endif
    while (1)
    {
        code = adc_read();
        mv = (unsigned int)(((unsigned long)code * 5000UL) >> 10);
#if STAGE == 1
        printf("%u", code);                     // неформатований потік
#elif STAGE == 2
        printf("%u\r\n", code);                 // кожне значення з нового рядка
#elif STAGE == 3
        printf("Uin = %u,%02u V   ADC = %u\r\n", mv / 1000, (mv % 1000) / 10, code);
#else
        printf("\033[5;15H\033[1;33m%u,%02uV\033[0m", mv / 1000, (mv % 1000) / 10);
        printf("\033[7;15H\033[1;36m%04u\033[0m", code);
        printf("\033[12;1H");                   // курсор під рамку
#endif
        __delay_ms(300);
    }
}
