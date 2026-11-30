/*
 * LCD.h — керування алфавітно-символьним РКІ HD44780
 * (LM016L, 16x2) по 8-розрядній шині.
 * RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7.
 */
#ifndef LCD_H
#define LCD_H

#include <xc.h>

#ifndef _XTAL_FREQ
#define _XTAL_FREQ 4000000
#endif

#define LCD_RS    PORTBbits.RB0   // 0 — команда, 1 — дані
#define LCD_RW    PORTBbits.RB1   // 0 — запис у РКІ
#define LCD_E     PORTBbits.RB2   // строб
#define LCD_DATA  PORTD           // шина даних D0..D7

#define LCD_LINE1 0x80            // адреса DDRAM рядка 1
#define LCD_LINE2 0xC0            // адреса DDRAM рядка 2

void zapys(void);                 // строб E: 1 -> 0
void lcd_com(unsigned char com);  // передати команду
void lcd_data(unsigned char dat); // передати код символу
void lcd_init(void);              // ініціалізація 8 біт
void lcd_string(const char *s);   // вивести рядок

#endif
