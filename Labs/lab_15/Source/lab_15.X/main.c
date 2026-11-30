/*
 * Лабораторна робота №15. Робота з EEPROM за протоколом I2C.
 * Обмін PIC16F877A з EEPROM 24C16.
 * PIC16F877A, Fosc = 4 МГц, MPLAB X, XC8.
 *
 * Схема (рис. 1 методички): SCL — RC3, SDA — RC4 (підтяжки 10 кОм),
 * WP 24C16 — GND; кнопка «наступний байт» — RA0 (підтяжка 10 кОм,
 * натиснуто = 0); 8 світлодіодів — RD0..RD7 (SSPBUF -> PORTD).
 * Записуються байти 14h, 05h, A5h за адресами 00h..02h,
 * потім по натисканню RA0 читаються по черзі.
 */

#include <xc.h>

#pragma config FOSC = XT, WDTE = OFF, PWRTE = ON, BOREN = ON
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define _XTAL_FREQ 4000000

#define EE_WRITE  0xA0          // 1010 000 0: 24C16, блок 0, запис
#define EE_READ   0xA1          // 1010 000 1: читання
#define BUTTON    PORTAbits.RA0

const unsigned char DATA[3] = {0x14, 0x05, 0xA5};

void init_mk(void)
{
    INTCONbits.GIE = 0;         // переривання заборонено
    ADCON1 = 0x06;              // PORTA — цифровий
    TRISA = 0xFF;               // RA0 — кнопка
    TRISCbits.TRISC3 = 1;       // SCL — вхід (керує MSSP)
    TRISCbits.TRISC4 = 1;       // SDA — вхід (керує MSSP)
    TRISD = 0x00;               // світлодіоди
    PORTD = 0x00;
}

// Ініціалізація MSSP: ведучий I2C, 100 кГц
void I2C_Init(void)
{
    SSPADD = 9;                 // Fscl = 4 МГц / (4 * (9 + 1)) = 100 кГц
    SSPSTAT = 0x80;             // SMP = 1 (стандартна швидкість), CKE = 0
    SSPCON = 0x28;              // SSPEN = 1, SSPM = 1000 — I2C Master
    SSPCON2 = 0x00;
}

void I2C_Idle(void)             // чекати завершення попередньої дії
{
    while ((SSPCON2 & 0x1F) || SSPSTATbits.R_nW)
        ;
}

void I2C_Start(void)
{
    I2C_Idle();
    SSPCON2bits.SEN = 1;        // старт: SDA 1->0 при SCL = 1
    while (SSPCON2bits.SEN)
        ;
}

void I2C_Restart(void)
{
    I2C_Idle();
    SSPCON2bits.RSEN = 1;       // повторний старт
    while (SSPCON2bits.RSEN)
        ;
}

void I2C_Stop(void)
{
    I2C_Idle();
    SSPCON2bits.PEN = 1;        // стоп: SDA 0->1 при SCL = 1
    while (SSPCON2bits.PEN)
        ;
}

// Передача байта; повертає ACK від веденого (1 — підтверджено)
unsigned char I2C_Trans(unsigned char data)
{
    I2C_Idle();
    SSPBUF = data;
    while (SSPSTATbits.BF)      // буфер передається
        ;
    I2C_Idle();
    return !SSPCON2bits.ACKSTAT;
}

static unsigned char I2C_Read(void)
{
    I2C_Idle();
    SSPCON2bits.RCEN = 1;       // прийом байта
    while (!SSPSTATbits.BF)
        ;
    return SSPBUF;
}

unsigned char RECIEVE_ACK(void)  // прийом з підтвердженням
{
    unsigned char d = I2C_Read();
    SSPCON2bits.ACKDT = 0;
    SSPCON2bits.ACKEN = 1;
    while (SSPCON2bits.ACKEN)
        ;
    return d;
}

unsigned char RECIEVE_NACK(void) // прийом останнього байта
{
    unsigned char d = I2C_Read();
    SSPCON2bits.ACKDT = 1;
    SSPCON2bits.ACKEN = 1;
    while (SSPCON2bits.ACKEN)
        ;
    return d;
}

// Запис одного байта (рис. 3а): S, A0, адреса, дані, P
void EE_WriteByte(unsigned char addr, unsigned char data)
{
    I2C_Start();
    I2C_Trans(EE_WRITE);
    I2C_Trans(addr);
    I2C_Trans(data);
    I2C_Stop();
    __delay_ms(10);             // внутрішній цикл запису EEPROM ≤ 5 мс
}

// Читання одного байта (рис. 3б): S, A0, адреса, P, S, A1, дані+NACK, P
unsigned char EE_ReadByte(unsigned char addr)
{
    unsigned char d;
    I2C_Start();
    I2C_Trans(EE_WRITE);        // фіктивний запис — встановлення адреси
    I2C_Trans(addr);
    I2C_Stop();
    I2C_Start();
    I2C_Trans(EE_READ);
    d = RECIEVE_NACK();
    I2C_Stop();
    return d;
}

void main(void)
{
    unsigned char addr = 0;

    init_mk();
    I2C_Init();

    for (unsigned char i = 0; i < 3; i++)       // запис
        EE_WriteByte(i, DATA[i]);

    while (1)
    {
        PORTD = EE_ReadByte(addr);              // SSPBUF -> PORTD
        while (BUTTON)                          // чекати натискання
            ;
        __delay_ms(20);
        while (!BUTTON)                         // чекати відпускання
            ;
        __delay_ms(20);
        addr = (addr + 1) % 3;                  // наступний байт
    }
}
