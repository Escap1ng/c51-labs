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
        P0 = 0x00;              /* 前 4 秒：P0 拉低 */
        delay_ms(4000);
        P0 = 0xFF;              /* 后 4 秒：P0 拉高（悬空态） */
        delay_ms(4000);
    }
}
