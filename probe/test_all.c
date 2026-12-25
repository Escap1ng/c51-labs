#include <reg52.h>

void delay_ms(unsigned int ms)
{
    unsigned int i;
    while (ms--)
        for (i = 0; i < 110; i++)
            ;
}

void main(void)
{
    while (1) {
        P0 = 0x00; P1 = 0x00; P2 = 0x00; P3 = 0x00;   /* 全部拉低 */
        delay_ms(1000);
        P0 = 0xFF; P1 = 0xFF; P2 = 0xFF; P3 = 0xFF;   /* 全部拉高 */
        delay_ms(1000);
    }
}
