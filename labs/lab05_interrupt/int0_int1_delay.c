#include <reg52.h>

/* 要求(3)：INT0 中断内先点亮全部 LED 再延时约 10 s，INT1 熄灭全部 LED；
   初始化时配置 INT0/INT1 优先级，四种情况只改 IP 一行 */

sbit K1 = P3^2;
sbit K2 = P3^3;

void delay_ms(unsigned int ms)
{
    unsigned int i;
    while (ms--)
        for (i = 0; i < 110; i++)
            ;
}

void int0_isr(void) interrupt 0
{
    delay_ms(15);
    if (K1 == 0) {
        IE0 = 0;
        P0 = 0x00;              /* 先点亮全部 LED */
        delay_ms(10000);        /* 再执行约 10 s 长延时 */
    }
}

void int1_isr(void) interrupt 2
{
    delay_ms(15);
    if (K2 == 0) {
        IE1 = 0;
        P0 = 0xFF;              /* 全部熄灭 */
    }
}

void main(void)
{
    P0 = 0xFF;
    IT0 = 1;
    IT1 = 1;

    /* INT0/INT1 优先级四种配置，烧录时只改下面这一行：
       IP = 0x00;   INT0 低 / INT1 低
       IP = 0x04;   INT0 低 / INT1 高
       IP = 0x01;   INT0 高 / INT1 低
       IP = 0x05;   INT0 高 / INT1 高 */
    IP = 0x00;

    EX0 = 1;
    EX1 = 1;
    EA = 1;
    while (1)
        ;
}
