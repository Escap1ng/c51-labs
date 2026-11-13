#include <reg52.h>

#define DATA_PORT P0

unsigned char code DUAN_MA[] =
{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e};
// 共阳极数码管段码 0123456789abcdef

unsigned char code WEI_MA[] = {0x01,0x02,0x04,0x08,0x10,0x20};
// 位码：0x01~0x20 依次对应第 1~6 位数码管

sbit LATCH_WEI  = P2^4;   // 位锁存器锁存控制端口
sbit LATCH_DATA = P2^5;   // 段锁存器锁存控制端口

/* 学号（示例占位 2024000000），10 位，6 位屏滑动窗口显示 */
unsigned char code XH[] = {2,0,2,4,0,0,0,0,0,0};

void delay_ms(unsigned int ms)
{
    unsigned int i;
    while (ms--)
        for (i = 0; i < 110; i++)
            ;
}

/* 把 XH 从 offset 开始的 6 个数字刷一帧 */
void show_window(unsigned char offset)
{
    unsigned char i, d;

    for (i = 0; i < 6; i++) {
        d = XH[offset + i];
        DATA_PORT = 0xFF;                    // 消隐
        LATCH_DATA = 1;  LATCH_DATA = 0;
        DATA_PORT = WEI_MA[i];               // 左起第 i 位显示 XH[offset+i]
        LATCH_WEI = 1;  LATCH_WEI = 0;
        DATA_PORT = DUAN_MA[d];
        LATCH_DATA = 1;  LATCH_DATA = 0;
        delay_ms(2);
    }
}

/* 全灭 gap，标志一轮循环 */
void blank_all(void)
{
    DATA_PORT = 0xFF;
    LATCH_DATA = 1;  LATCH_DATA = 0;
    DATA_PORT = 0x00;                        // 位码全 0：一位都不选
    LATCH_WEI = 1;  LATCH_WEI = 0;
}

void main(void)
{
    unsigned char offset, t;

    while (1) {
        /* 窗口从第 1 位滑到第 5 位：250010 500102 001024 010241 102414 */
        for (offset = 0; offset <= 4; offset++) {
            for (t = 0; t < 100; t++)         // 100 帧 x 12ms ≈ 1.2s
                show_window(offset);
        }
        blank_all();
        delay_ms(800);                        // 循环分隔停顿
    }
}
