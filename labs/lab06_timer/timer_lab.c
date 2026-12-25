#include <reg52.h>

/* 实验：定时/计数器
   T0 定时中断(10ms) 置时间片标志，主循环让 LED1~LED4 分别按
   500ms / 1s / 2s / 5s 的周期闪烁（亮灭各半）；
   T1 计数中断统计 P3.5(K4) 按键次数，次数对 4 取余，在 LED5~LED8
   上点亮对应个数。晶振 11.0592MHz；P0 低电平点亮，LED1~LED8 对应 P0.0~P0.7 */

unsigned char cnt_250  = 0;      /* 10ms 节拍计数器 */
unsigned char cnt_500  = 0;
unsigned char cnt_1000 = 0;
unsigned char cnt_2500 = 0;
unsigned char flag1 = 0;         /* 时间片标志，主循环查询 */
unsigned char flag2 = 0;
unsigned char flag3 = 0;
unsigned char flag4 = 0;

unsigned int  press_cnt = 0;     /* 按键总次数 */
unsigned char lock = 0;          /* 防抖：锁定剩余节拍数，20ms 内不重复计数 */
unsigned char led_state = 0xFF;  /* LED1~LED4 状态，bit=1 灭 */

code unsigned char led_hi[4] = {0xF0, 0xE0, 0xC0, 0x80};  /* 0/1/2/3 个灯亮 */

void isp_timer0(void) interrupt 1
{
    TH0 = 0xDC;                  /* 10ms 重装：65536 - 9216 */
    TL0 = 0x00;

    if (++cnt_250  >= 25)  { cnt_250  = 0; flag1 = 1; }  /* 250ms 翻转 → 周期 500ms */
    if (++cnt_500  >= 50)  { cnt_500  = 0; flag2 = 1; }  /* 500ms 翻转 → 周期 1s */
    if (++cnt_1000 >= 100) { cnt_1000 = 0; flag3 = 1; }  /* 1s 翻转 → 周期 2s */
    if (++cnt_2500 >= 250) { cnt_2500 = 0; flag4 = 1; }  /* 2.5s 翻转 → 周期 5s */

    if (lock)
        lock--;
}

void isp_timer1(void) interrupt 3
{
    if (lock == 0) {             /* 抖动产生的后续边沿落在 20ms 窗口内，被忽略 */
        press_cnt++;
        lock = 2;
    }
}

void main(void)
{
    TMOD = 0x61;                 /* T0：定时 方式1；T1：计数 方式2（8 位自动重装） */
    TH0 = 0xDC;
    TL0 = 0x00;
    TH1 = 0xFF;                  /* 计满 1 个脉冲即溢出 → 每个下降沿中断 1 次 */
    TL1 = 0xFF;

    P0 = 0xFF;                   /* 全部熄灭 */
    ET0 = 1;
    ET1 = 1;
    TR0 = 1;
    TR1 = 1;
    EA  = 1;

    while (1) {
        if (flag1) { flag1 = 0; led_state ^= 0x01; }
        if (flag2) { flag2 = 0; led_state ^= 0x02; }
        if (flag3) { flag3 = 0; led_state ^= 0x04; }
        if (flag4) { flag4 = 0; led_state ^= 0x08; }

        P0 = (led_state & 0x0F) | led_hi[press_cnt & 0x03];
    }
}
