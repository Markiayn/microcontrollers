/*
 * Практична робота №8. Протокол 1-Wire.
 * Взаємодія мікроконтролера з давачем температури DS18B20.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 1 методички): DQ DS18B20 — RB7 (підтяжка 4,7 кОм),
 * РКІ HD44780: RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7.
 * 3.3: запис TH, TL і конфігурації в SRAM давача;
 * 3.4: індикатор температури "T=xx°C" (рис. 2-3).
 */

#include <xc.h>
#include "LCD.h"
#include "ds18b20.h"

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define TH_VALUE  14            // верхня межа тривоги, °C
#define TL_VALUE  5             // нижня межа тривоги, °C
#define CFG_12BIT 0x7F          // 12-бітна роздільна здатність

void init_ports(void)
{
    PORTB = 0x00;
    PORTD = 0x00;
    TRISB = 0b11111000;         // RB0..RB2 — РКІ, RB7 — DQ (вхід)
    TRISD = 0x00;
}

void main(void)
{
    int raw;
    unsigned char t;

    init_ports();
    lcd_init();
    lcd_com(0x0C);
    lcd_com(0x80);
    lcd_string(ds18b20_init() ? "DS18B20 found" : "No DS18B20!");

    // 3.3: три інформаційні байти в SRAM давача
    ds18b20_write_scratch(TH_VALUE, TL_VALUE, CFG_12BIT);

    while (1)                   // 3.4: індикатор температури
    {
        raw = ds18b20_read_temp();
        t = (unsigned char)(raw >> 4);      // ціла частина, °C
        lcd_com(0xC0);
        lcd_string("T=");
        if (t >= 100)
            lcd_data('0' + t / 100);
        lcd_data('0' + (t / 10) % 10);
        lcd_data('0' + t % 10);
        lcd_data(0xDF);         // знак градуса в CGROM HD44780
        lcd_string("C   ");
    }
}
