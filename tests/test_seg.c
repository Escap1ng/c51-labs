#include <reg52.h>

/* 数码管探测：按 TX-1C 派生板假设 P2.6=段码锁存 dula、P2.7=位选锁存 wela
   前 4 秒：全低（共阳假设，全亮全选）
   后 4 秒：全高（共阴假设） */

sbit dula = P2^6;
sbit wela = P2^7;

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
        P0 = 0x00;              /* 全亮段码 */
        dula = 1; dula = 0;     /* 锁存段码 */
        P0 = 0x00;              /* 全部位选通 */
        wela = 1; wela = 0;     /* 锁存位选 */
        delay_ms(4000);

        P0 = 0xFF;              /* 共阴假设：全亮段码 */
        dula = 1; dula = 0;
        P0 = 0xFF;              /* 共阴位选全通 */
        wela = 1; wela = 0;
        delay_ms(4000);
    }
}
