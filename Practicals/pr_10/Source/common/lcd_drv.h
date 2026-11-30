/*
 * lcd_drv.h — інтерфейс драйвера графічного РКІ (логічне поле 132x132,
 * колір 12 біт RGB 4:4:4). Реалізації:
 *   nokia6610.c — PCF8833 (Nokia 6610), 9-бітні посилки (методичка);
 *   ili9341.c   — ILI9341 (моделювання в SimulIDE, де PCF8833 немає).
 * Підключення (рис. 1 методички): RESET — RC2, SCK — RC3, SDO — RC5,
 * CS — RC6; для ILI9341 додатково D/C — RC0.
 */
#ifndef LCD_DRV_H
#define LCD_DRV_H

#include <xc.h>

#ifndef _XTAL_FREQ
#define _XTAL_FREQ 4000000
#endif

#define LCD_W 132
#define LCD_H 132

#define LCD_RST  PORTCbits.RC2
#define LCD_CS   PORTCbits.RC6
#define LCD_DC   PORTCbits.RC0      // лише ILI9341

void lcd_trans(unsigned char b);            // 8 біт через SPI (MSSP)
void lcd_init(void);                        // ініціалізація дисплея
void lcd_window(unsigned char x0, unsigned char y0,
                unsigned char x1, unsigned char y1);
void lcd_fill_color(unsigned int color, unsigned int n);  // n пікселів
void lcd_put2(unsigned int a, unsigned int b);            // 2 пікселі різних кольорів

#endif
