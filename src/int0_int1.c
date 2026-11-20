#include <reg52.h>

/* 要求(2)：K1(INT0) 点亮全部 LED，K2(INT1) 熄灭全部 LED；均在中断内防抖 */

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
        P0 = 0x00;
    }
}

void int1_isr(void) interrupt 2
{
    delay_ms(15);
    if (K2 == 0) {
        IE1 = 0;
        P0 = 0xFF;
    }
}

void main(void)
{
    P0 = 0xFF;
    IT0 = 1;
    IT1 = 1;
    EX0 = 1;
    EX1 = 1;
    EA = 1;
    while (1)
        ;
}
