#include <reg52.h>

/* P0 流水灯：低电平点亮（模块共阳，接 P0），P0.0 -> P0.7 依次移动，循环 */
/* 注意 P0 是开漏口，输出低电平时才有力道点亮 */

void delay_ms(unsigned int ms)
{
    unsigned int i;
    while (ms--)
        for (i = 0; i < 110; i++)
            ;
}

void main(void)
{
    unsigned char led = 0xFE;   /* 1111 1110：P0.0 先亮 */

    while (1) {
        P0 = led;
        delay_ms(180);                            /* 每步停留约 0.18s */
        led = (unsigned char)(led << 1) | 0x01;   /* 亮位左移一格，空位补 1（灭） */
        if (led == 0xFF)                          /* 全 1 会悬空恢复不动，走完一圈从头再来 */
            led = 0xFE;
    }
}
