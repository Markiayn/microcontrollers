/*
 * Практична робота №10. Ініціалізація модуля графічного LCD,
 * функції графічних примітивів, виведення текстової інформації.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Підключення (рис. 1): RESET — RC2, CLK — RC3/SCK, DATA — RC5/SDO,
 * CS — RC6. Драйвер дисплея вибирається проєктом:
 *   pr_10.X     — Nokia 6610 (PCF8833, 9-бітні посилки);
 *   pr_10_ili.X — ILI9341 (моделювання в SimulIDE).
 * Демонстрація: заливка екрана (BOX_DRW), прямокутники, піксель,
 * відрізки з різними знаками нахилу, коло, текст шрифтом 8x8.
 */

#include <xc.h>
#include "lcd_drv.h"
#include "gfx.h"

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

void main(void)
{
    PORTC = 0x00;
    lcd_init();                                 // ініціалізація LCD

    BOX_DRW(0, 0, LCD_W - 1, LCD_H - 1, C_NAVY);       // фон
    BOX_DRW(4, 4, LCD_W - 5, 19, C_YELLOW);           // смуга заголовка
    STRING_XY(10, 8, "KOBYLETSKYI", C_NAVY, C_YELLOW);

    BOX_DRW(8, 28, 39, 47, C_RED);              // кольорові прямокутники
    BOX_DRW(48, 28, 79, 47, C_GREEN);
    BOX_DRW(88, 28, 119, 47, C_BLUE);

    // відрізки: Y = +aX + c, Y = -aX + c, горизонталь, вертикаль
    LINE_XY(8, 120, 60, 56, C_WHITE);
    LINE_XY(8, 56, 60, 120, C_CYAN);
    LINE_XY(8, 88, 60, 88, C_ORANGE);
    LINE_XY(34, 56, 34, 120, C_ORANGE);

    CIRCLE(96, 88, 24, C_YELLOW);               // коло R = 24
    CIRCLE(96, 88, 12, C_RED);
    CURSOR_XY(96, 88);                          // піксель у центрі
    COLOR_XY(C_WHITE);

    STRING_XY(10, 122, "KN-42  PR10", C_WHITE, C_NAVY);

    while (1)
        ;
}
