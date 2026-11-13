#include <reg52.h>

/* 找口测试：2s 全灭同步标记后，四个端口轮流独占拉低各 1s（拍1=P1 拍2=P2 拍3=P3 拍4=P0） */

void delay_ms(unsigned int ms)
{
    unsigned int i;
    while (ms--)
        for (i = 0; i < 110; i++)
            ;
}

void beat(unsigned char which)
{
    P0 = which == 4 ? 0x00 : 0xFF;
    P1 = which == 1 ? 0x00 : 0xFF;
    P2 = which == 2 ? 0x00 : 0xFF;
    P3 = which == 3 ? 0x00 : 0xFF;
    delay_ms(500);
    P0 = 0xFF; P1 = 0xFF; P2 = 0xFF; P3 = 0xFF;   /* 拍间隔 0.5s 全灭 */
    delay_ms(500);
}

void main(void)
{
    while (1) {
        P0 = 0xFF; P1 = 0xFF; P2 = 0xFF; P3 = 0xFF;
        delay_ms(2000);        /* 2s 全灭 = 一轮开始的记号 */
        beat(1);
        beat(2);
        beat(3);
        beat(4);
    }
}
