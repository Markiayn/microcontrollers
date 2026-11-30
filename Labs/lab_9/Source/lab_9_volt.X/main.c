/*
 * Лабораторна робота №9 (методичка №10-11, частина 2).
 * Програма «ВОЛЬТМЕТР»: 10-розрядний АЦП + знакосимвольний РКІ.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 11 методички): потенціометр 10 кОм — RA0/AN0;
 * РКІ HD44780 16x2: RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7.
 * Рядок 1: " - ADC/Volt - ", рядок 2: "U = X.XXV".
 */

#include <xc.h>
#include "LCD.h"

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

void init_ports(void)
{
    PORTB = 0x00;
    PORTD = 0x00;
    TRISA = 0xFF;               // RA0/AN0 — аналоговий вхід
    TRISB = 0b11111000;         // RB0..RB2 — керування РКІ
    TRISD = 0x00;               // шина даних РКІ
}

void init_adc(void)
{
    ADCON1 = 0b10001110;        // праве вирівнювання, аналоговий AN0
    ADCON0 = 0b01000001;        // Fosc/8, канал AN0, ADON = 1
}

unsigned int adc_read(void)
{
    __delay_us(40);             // час вибірки
    ADCON0bits.GO_nDONE = 1;    // старт перетворення
    while (ADCON0bits.GO_nDONE)
        ;
    return ((unsigned int)ADRESH << 8) | ADRESL;
}

// Виведення напруги у форматі X.XX з позиції 0xC4
void show_voltage(unsigned int code)
{
    // U, мВ = code * 5000 / 1024 (32-бітна арифметика)
    unsigned int mv = (unsigned int)(((unsigned long)code * 5000UL) >> 10);
    unsigned char whole = (unsigned char)(mv / 1000);         // ціла частина
    unsigned char frac = (unsigned char)((mv % 1000) / 10);   // сотні мВ

    lcd_com(0xC4);              // 2-й рядок, позиція 5
    lcd_data('0' + whole);      // ціла частина
    lcd_data('.');
    lcd_data('0' + frac / 10);  // десяті
    lcd_data('0' + frac % 10);  // соті
    lcd_data('V');
}

void main(void)
{
    init_ports();
    init_adc();
    lcd_init();
    lcd_com(0x0C);              // курсор вимкнено

    lcd_com(0x81);              // рядок 1
    lcd_string(" - ADC/Volt - ");
    lcd_com(0xC0);              // рядок 2
    lcd_string("U = ");

    while (1)                   // безперервне вимірювання
    {
        show_voltage(adc_read());
        __delay_ms(100);        // оновлення 10 разів на секунду
    }
}
