/*
 * ds18b20.c — функції протоколу 1-Wire для DS18B20.
 * Часові параметри за документацією DS18B20 (Maxim):
 *   скидання — «0» 480 мкс, очікування імпульсу присутності;
 *   слот запису — 60..120 мкс; «0» — низький рівень увесь слот,
 *   «1» — низький рівень 1..15 мкс (тут 5 мкс);
 *   слот читання — низький рівень ≥ 1 мкс, вибірка до 15 мкс
 *   від початку слоту (тут ≈ 10 мкс).
 */
#define DQ_BIT 5                // DQ — RB5 (ЛР13)
#include "ds18b20.h"

// Імпульс скидання і перевірка імпульсу присутності
unsigned char ds18b20_init(void)
{
    unsigned char presence;

    DQ_LOW();
    __delay_us(480);            // скидання ≥ 480 мкс
    DQ_HIGH();
    __delay_us(70);             // давач тримає «0» 60..240 мкс
    presence = !DQ_READ();      // «0» — давач є на лінії
    __delay_us(410);            // завершення слоту присутності
    return presence;
}

void zap0(void)                 // запис «0»
{
    DQ_LOW();
    __delay_us(60);
    DQ_HIGH();
    __delay_us(2);              // відновлення між слотами
}

void zap1(void)                 // запис «1»
{
    DQ_LOW();
    __delay_us(5);
    DQ_HIGH();
    __delay_us(57);
}

// Передача байта молодшим бітом уперед
void com(unsigned char byte)
{
    for (unsigned char i = 0; i < 8; i++)
    {
        if (byte & 0x01)
            zap1();
        else
            zap0();
        byte >>= 1;
    }
}

unsigned char read_bit(void)
{
    unsigned char b;

    DQ_LOW();
    __delay_us(2);              // старт слоту читання
    DQ_HIGH();
    __delay_us(6);              // вибірка ≈ через 10 мкс від початку
    b = DQ_READ();
    __delay_us(55);
    return b;
}

// Прийом байта (молодший біт приходить першим)
unsigned char recieve(void)
{
    unsigned char byte = 0;

    for (unsigned char i = 0; i < 8; i++)
    {
        byte >>= 1;
        if (read_bit())
            byte |= 0x80;
    }
    return byte;
}

// Запис TH, TL і регістра конфігурації в SRAM (scratchpad)
void ds18b20_write_scratch(unsigned char th, unsigned char tl,
                           unsigned char cfg)
{
    ds18b20_init();
    com(DS_SKIP_ROM);           // один давач — без адресації ROM
    com(DS_WRITE_SCR);          // 4Eh: запис у байти 2, 3, 4
    com(th);
    com(tl);
    com(cfg);
}

// Перетворення і читання температури (1 LSB = 1/16 °C)
int ds18b20_read_temp(void)
{
    unsigned char lsb, msb;

    ds18b20_init();
    com(DS_SKIP_ROM);
    com(DS_CONVERT_T);          // 44h: почати перетворення
    __delay_ms(750);            // 12 біт — до 750 мс
    ds18b20_init();
    com(DS_SKIP_ROM);
    com(DS_READ_SCR);           // BEh: читання scratchpad
    lsb = recieve();            // байт 0 — молодший
    msb = recieve();            // байт 1 — старший
    return (int)(((unsigned int)msb << 8) | lsb);
}
