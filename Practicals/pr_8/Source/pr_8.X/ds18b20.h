/*
 * ds18b20.h — протокол 1-Wire і давач температури DS18B20.
 * Лінія DQ — вивід порту B з підтяжкою 4,7 кОм до +5 В.
 * «0» — вивід на вихід з латчем 0; «1» — вивід на вхід (лінію
 * підтягує резистор). Fosc = 4 МГц.
 */
#ifndef DS18B20_H
#define DS18B20_H

#include <xc.h>

#ifndef _XTAL_FREQ
#define _XTAL_FREQ 4000000
#endif

#ifndef DQ_BIT                    // номер біта порту B (ПР8 — RB7)
#define DQ_BIT 7
#endif

#define DQ_MASK   (1u << DQ_BIT)
#define DQ_LOW()  do { PORTB &= (unsigned char)~DQ_MASK; \
                       TRISB &= (unsigned char)~DQ_MASK; } while (0)
#define DQ_HIGH() (TRISB |= DQ_MASK)       // відпустити лінію
#define DQ_READ() ((PORTB & DQ_MASK) != 0)

#define DS_SKIP_ROM     0xCC
#define DS_CONVERT_T    0x44
#define DS_READ_SCR     0xBE
#define DS_WRITE_SCR    0x4E

unsigned char ds18b20_init(void);          // 1 — давач відповів
void zap0(void);                           // слот запису «0»
void zap1(void);                           // слот запису «1»
void com(unsigned char byte);              // передати байт (LSB першим)
unsigned char read_bit(void);              // слот читання
unsigned char recieve(void);               // прийняти байт
void ds18b20_write_scratch(unsigned char th, unsigned char tl,
                           unsigned char cfg);
int ds18b20_read_temp(void);               // температура * 16

#endif
