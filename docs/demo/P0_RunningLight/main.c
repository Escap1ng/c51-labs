#include <reg52.h>

/* P0 流水灯：LED 模块接 P0，低电平点亮，P0.0 -> P0.7 逐颗循环 */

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
        delay_ms(180);
        led = (unsigned char)((led << 1) | 0x01);   /* 亮位左移，空位补 1 */
        if (led == 0xFF)
            led = 0xFE;                             /* 走完一圈，从头再来 */
    }
}
