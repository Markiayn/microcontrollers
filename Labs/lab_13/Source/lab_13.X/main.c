/*
 * Лабораторна робота №13 (методичка №13-14, розділ 3).
 * Протокол 1-Wire: передача трьох інформаційних байтів у SRAM
 * (scratchpad) давача DS18B20 і перевірка запису.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 1 методички): DQ DS18B20 — RB5, підтяжка 4,7 кОм.
 * Індивідуальне завдання: TH = +14 °C (номер у журналі),
 * TL = +5 °C (день народження), конфігурація 7Fh (12 біт).
 * Після запису scratchpad (9 байт) читається командою BEh;
 * байти 2, 3, 4 мають дорівнювати 0Eh, 05h, 7Fh.
 */

#include <xc.h>

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define _XTAL_FREQ 4000000
#define DQ_BIT 5                // DQ — RB5
#include "ds18b20.h"

#define TH_VALUE  0x0E          // +14 °C
#define TL_VALUE  0x05          // +5 °C
#define CFG_12BIT 0x7F          // R1 = R0 = 1 — 12 біт

unsigned char scratch[9];       // прочитаний scratchpad
unsigned char presence;         // 1 — давач відповів
unsigned char write_ok;         // 1 — TH, TL, config записані вірно

void main(void)
{
    TRISB = 0xFF;               // RB5 — лінія DQ (вхід = «1»)
    PORTB = 0x00;
    TRISD = 0x00;               // PORTD — індикація результату
    PORTD = 0x00;

    presence = ds18b20_init();

    // 1) запис трьох байтів у SRAM: TH, TL, config
    ds18b20_write_scratch(TH_VALUE, TL_VALUE, CFG_12BIT);

    // 2) перевірка: читання всього scratchpad (9 байт)
    ds18b20_init();
    com(DS_SKIP_ROM);
    com(DS_READ_SCR);
    for (unsigned char i = 0; i < 9; i++)
        scratch[i] = recieve();

    write_ok = (scratch[2] == TH_VALUE) && (scratch[3] == TL_VALUE)
               && (scratch[4] == CFG_12BIT);
    PORTD = write_ok ? 0x01 : 0x80;   // RD0 — успіх, RD7 — помилка

    while (1)
        ;
}
