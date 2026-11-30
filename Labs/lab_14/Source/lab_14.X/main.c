/*
 * Лабораторна робота №14 (методичка №13-14, розділ 5).
 * Налагодження програми «ТЕРМОМЕТР» з DS18B20 і РКІ.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 15 методички): DQ DS18B20 — RB7, підтяжка 10 кОм;
 * РКІ HD44780: RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7.
 * Порядок: ініціалізація МК -> ініціалізація РКІ -> конвертування ->
 * читання 2 байтів -> перетворення -> цифри -> виведення.
 * Індикація: знак, ціла частина і десяті долі градуса.
 */

#include <xc.h>
#include "LCD.h"
#include "ds18b20.h"

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

void init_ports(void)
{
    PORTB = 0x00;
    PORTD = 0x00;
    TRISB = 0b11111000;         // RB0..RB2 — РКІ, RB7 — DQ
    TRISD = 0x00;
}

// Виведення температури: raw — 16-біт код, 1 LSB = 1/16 °C
void show_temp(int raw)
{
    unsigned int a;
    unsigned char whole, tenth;

    lcd_com(0xC3);
    if (raw < 0)                // доповняльний код -> модуль і знак
    {
        lcd_data('-');
        a = (unsigned int)(-raw);
    }
    else
    {
        lcd_data('+');
        a = (unsigned int)raw;
    }
    whole = (unsigned char)(a >> 4);                   // ціла частина
    tenth = (unsigned char)(((a & 0x0F) * 10u) >> 4);  // десяті
    if (whole >= 100)
        lcd_data('0' + whole / 100);
    if (whole >= 10)
        lcd_data('0' + (whole / 10) % 10);
    lcd_data('0' + whole % 10);
    lcd_data('.');
    lcd_data('0' + tenth);
    lcd_data(0xDF);             // знак градуса
    lcd_string("C    ");
}

void main(void)
{
    init_ports();               // ініціалізація МК
    lcd_init();                 // ініціалізація РКІ
    lcd_com(0x0C);
    lcd_com(0x82);
    lcd_string("THERMOMETER");
    if (!ds18b20_init())
    {
        lcd_com(0xC0);
        lcd_string("No sensor!");
        while (1)
            ;
    }
    while (1)
        show_temp(ds18b20_read_temp());   // 44h, 750 мс, BEh, 2 байти
}
