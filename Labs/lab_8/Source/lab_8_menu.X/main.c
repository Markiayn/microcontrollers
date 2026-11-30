/*
 * Лабораторна робота №8 (методичка №7-8, тема 3).
 * Меню керування воротами на символьному РКІ.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * РКІ HD44780: RS — RB0, R/W — RB1, E — RB2, D0..D7 — RD0..RD7.
 * Кнопки (підтяжка до +5 В, натиснуто = 0):
 *   RA0 — ESC, RA1 — UP, RA2 — DOWN, RA3 — OK.
 * Двигун воріт — між RC4 і RC5 (напрям — полярністю),
 * LED-OPEN (зелений) — RC6, LED-CLOSE (червоний) — RC7.
 * Алгоритм — рис. 14: -MENU- -> вибір OPEN/CLOSE -> OPENED/CLOSED.
 */

#include <xc.h>
#include "LCD.h"

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define BTN_ESC   PORTAbits.RA0
#define BTN_UP    PORTAbits.RA1
#define BTN_DOWN  PORTAbits.RA2
#define BTN_OK    PORTAbits.RA3

#define MOTOR_A   PORTCbits.RC4
#define MOTOR_B   PORTCbits.RC5
#define LED_OPEN  PORTCbits.RC6
#define LED_CLOSE PORTCbits.RC7

#define MOTOR_TIME_MS 2000      // час руху воріт

unsigned char flag;             // 0 — OPEN, 1 — CLOSE

void init_ports(void)
{
    ADCON1 = 0x06;              // PORTA — цифрові входи
    TRISA = 0xFF;
    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;
    TRISB = 0b11111000;
    TRISC = 0x00;               // двигун і світлодіоди
    TRISD = 0x00;
}

// Очікування натискання будь-якої кнопки; повертає її номер 0..3
unsigned char wait_key(void)
{
    unsigned char k;
    while (1)
    {
        k = PORTA & 0x0F;
        if (k != 0x0F)          // якась кнопка = 0
        {
            __delay_ms(20);     // брязкіт
            k = PORTA & 0x0F;
            if (k != 0x0F)
                break;
        }
    }
    while ((PORTA & 0x0F) != 0x0F)
        ;                       // чекати відпускання
    __delay_ms(20);
    if (!(k & 0x01)) return 0;  // ESC
    if (!(k & 0x02)) return 1;  // UP
    if (!(k & 0x04)) return 2;  // DOWN
    return 3;                   // OK
}

void show(const char *l1, const char *l2)
{
    lcd_com(0x01);
    lcd_com(0x80);
    lcd_string(l1);
    lcd_com(0xC0);
    lcd_string(l2);
}

// Меню вибору з курсором «>» біля поточного пункту
void show_menu(void)
{
    if (flag == 0)
        show(">OPEN", " CLOSE");
    else
        show(" OPEN", ">CLOSE");
}

void gate(unsigned char close)
{
    LED_OPEN = 0;
    LED_CLOSE = 0;
    MOTOR_A = close ? 0 : 1;    // напрям обертання
    MOTOR_B = close ? 1 : 0;
    show(close ? "CLOSING..." : "OPENING...", "");
    __delay_ms(MOTOR_TIME_MS);
    MOTOR_A = 0;                // зупинити двигун
    MOTOR_B = 0;
    if (close)
    {
        LED_CLOSE = 1;
        show("CLOSED", "press <ESC>");
    }
    else
    {
        LED_OPEN = 1;
        show("OPENED", "press <ESC>");
    }
}

void main(void)
{
    unsigned char key;

    init_ports();
    lcd_init();
    lcd_com(0x0C);
    while (1)
    {
        show("     -MENU-", "   press <OK>");      // стартовий екран
        while (wait_key() != 3)
            ;
        flag = 0;
        show_menu();
        while (1)                                 // вибір пункту
        {
            key = wait_key();
            if (key == 0)                         // ESC — на старт
                break;
            if (key == 1) { flag = 0; show_menu(); }      // UP
            if (key == 2) { flag = 1; show_menu(); }      // DOWN
            if (key == 3)                         // OK — виконати
            {
                gate(flag);
                while (wait_key() != 0)           // чекати ESC
                    ;
                break;
            }
        }
    }
}
