/*
 * Лабораторна робота №11 (методичка №11_12, п. 1-7).
 * Використання модуля USART. Передача та прийом інформації.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Термінали: 9600 біт/с, 8 біт, без парності, 1 стоп-біт.
 * RC7/RX <- термінал ПЕРЕДАЧА, RC6/TX -> термінал ПРИЙОМ.
 * printf() виводить текст через putch(), getch() читає байт.
 */

#include <xc.h>
#include <stdio.h>

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define _XTAL_FREQ 4000000

volatile unsigned char last;    // останній прийнятий байт
unsigned int count;             // кількість прийнятих байтів

void usart_init(void)
{
    TRISCbits.TRISC6 = 0;       // TX — вихід
    TRISCbits.TRISC7 = 1;       // RX — вхід
    SPBRG = 25;                 // 9600 біт/с при 4 МГц, BRGH = 1
    TXSTA = 0b00100100;         // TXEN = 1, асинхронний, BRGH = 1
    RCSTA = 0b10010000;         // SPEN = 1, CREN = 1
}

// Виведення символу — викликається функцією printf()
void putch(char c)
{
    while (!PIR1bits.TXIF)      // TXREG зайнятий
        ;
    TXREG = c;
}

// Читання символу з термінала (прототип int getch(void) — у stdio.h XC8)
int getch(void)
{
    if (RCSTAbits.OERR)         // скинути переповнення
    {
        RCSTAbits.CREN = 0;
        RCSTAbits.CREN = 1;
    }
    while (!PIR1bits.RCIF)      // чекати байт
        ;
    return RCREG;
}

void main(void)
{
    char c;

    usart_init();
    // п. 4: ім'я символами ASCII
    printf("Markiian\r\n");
    printf("KN-42, USART 9600 8N1\r\n> ");

    count = 0;
    while (1)
    {
        c = (char)getch();      // п. 5: читання з термінала
        last = c;               // для перегляду в пам'яті даних
        count++;
        if (c == '\r')          // Enter -> новий рядок і запрошення
        {
            printf("\r\n[%u] > ", count);
        }
        else
        {
            putch(c);           // п. 6-7: ехо / переадресування
        }
    }
}
