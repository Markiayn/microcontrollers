/*
 * Практична робота №7. Використання модуля USART.
 * Передача та прийом інформації в асинхронному режимі.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * RC6/TX і RC7/RX -> (MAX232) -> COM-порт ПК / термінал.
 * Формат: 9600 біт/с, 8 біт даних, без парності, 1 стоп-біт.
 * 1) передача символів імені;
 * 2) читання даних з термінала;
 * 3) переадресування прийнятих символів назад у термінал.
 */

#include <xc.h>

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define _XTAL_FREQ 4000000

// Ім'я в кодах ASCII (Додаток 1 методички): "Markiian"
const unsigned char NAME[] = {
    0x4D, 0x61, 0x72, 0x6B, 0x69, 0x69, 0x61, 0x6E, 0x0D, 0x0A, 0
};

void usart_init(void)
{
    TRISCbits.TRISC6 = 0;       // TX — вихід
    TRISCbits.TRISC7 = 1;       // RX — вхід
    // BRGH = 1: швидкість = Fosc / (16 * (SPBRG + 1))
    // 4 000 000 / (16 * 26) = 9615 біт/с (похибка +0,16 %)
    SPBRG = 25;
    TXSTA = 0b00100100;         // TXEN = 1, SYNC = 0, BRGH = 1
    RCSTA = 0b10010000;         // SPEN = 1, CREN = 1 (8 біт)
}

// Передача одного байта: чекати звільнення TXREG
void usart_send(unsigned char c)
{
    while (!PIR1bits.TXIF)
        ;
    TXREG = c;
}

// Прийом одного байта: чекати RCIF, обробити переповнення
unsigned char usart_receive(void)
{
    if (RCSTAbits.OERR)         // переповнення буфера приймача
    {
        RCSTAbits.CREN = 0;
        RCSTAbits.CREN = 1;
    }
    while (!PIR1bits.RCIF)
        ;
    return RCREG;
}

void main(void)
{
    unsigned char i, data;

    usart_init();

    for (i = 0; NAME[i] != 0; i++)  // 1) ім'я в термінал
        usart_send(NAME[i]);

    while (1)
    {
        data = usart_receive();     // 2) байт з термінала
        usart_send(data);           // 3) переадресування
    }
}
