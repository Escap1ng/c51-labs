#include <reg52.h>

/* 要求(1)：K1(INT0) 中断翻转全部 LED，含软件防抖；P0 低电平点亮 */

sbit K1 = P3^2;

void delay_ms(unsigned int ms)
{
    unsigned int i;
    while (ms--)
        for (i = 0; i < 110; i++)
            ;
}

void int0_isr(void) interrupt 0
{
    static unsigned char led_on = 0;

    delay_ms(15);
    if (K1 == 0) {
        IE0 = 0;
        led_on = !led_on;
        P0 = led_on ? 0x00 : 0xFF;
    }
}

void main(void)
{
    P0 = 0xFF;
    IT0 = 1;
    EX0 = 1;
    EA = 1;
    while (1)
        ;
}
