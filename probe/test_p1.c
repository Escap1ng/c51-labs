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
        P1 = 0x00;              /* 前 4 秒：拉低 */
        delay_ms(4000);
        P1 = 0xFF;              /* 后 4 秒：拉高 */
        delay_ms(4000);
    }
}
