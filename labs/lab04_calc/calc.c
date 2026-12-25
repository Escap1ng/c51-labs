#include <reg52.h>

#define DATA_PORT P0
#define KEY_PORT  P1

unsigned char code DUAN_MA[] =
{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e};
// 共阳极数码管段码 0123456789abcdef

unsigned char code WEI_MA[] = {0x01,0x02,0x04,0x08,0x10,0x20};
// 位码：0x01~0x20 依次对应第 1~6 位数码管

sbit LATCH_WEI  = P2^4;   // 位锁存器锁存控制端口
sbit LATCH_DATA = P2^5;   // 段锁存器锁存控制端口

/* F-09 矩阵键盘键位表：行 = P1.0~P1.3（上→下），列 = P1.4~P1.7（左→右）
 *   1  2  3  A(+)      4  5  6  B(-)
 *   7  8  9  C(=)      *  0  #  D(清除)      * / # 未用
 */
unsigned char code KEYMAP[16] = {
    '1','2','3','+',
    '4','5','6','-',
    '7','8','9','=',
     0 ,'0', 0 ,'C'
};

unsigned char seg_buf[6];   // 6 位数码管的段码缓冲
bit key_locked;             // 已响应过，等按键松开

int acc;                    // 已累计的结果
unsigned int entry;         // 当前正在输入的数
unsigned char op;           // 待运算的运算符：0 / '+' / '-'
bit fresh;                  // 1 = 下一个数字键开始新数

void delay_ms(unsigned int ms)
{
    unsigned int i;
    while (ms--)
        for (i = 0; i < 110; i++)
            ;
}

/* 把整数 v 转成 6 位段码，右对齐，负数加负号 */
void show_int(int v)
{
    unsigned char i;
    unsigned int u;
    bit neg = 0;

    for (i = 0; i < 6; i++)
        seg_buf[i] = 0xFF;              // 全灭

    if (v < 0) {
        neg = 1;
        u = (unsigned int)0 - (unsigned int)v;
    } else {
        u = (unsigned int)v;
    }

    i = 6;
    do {
        i--;
        seg_buf[i] = DUAN_MA[u % 10];
        u /= 10;
    } while (u != 0 && i != 0);

    if (neg && i > 0)
        seg_buf[i - 1] = 0xBF;          // 负号：只亮 g 段
}

/* 动态扫描刷一帧，约 12ms */
void refresh(void)
{
    unsigned char i;

    for (i = 0; i < 6; i++) {
        DATA_PORT = 0xFF;               // 消隐
        LATCH_DATA = 1;  LATCH_DATA = 0;
        DATA_PORT = WEI_MA[i];          // 选第 i 位
        LATCH_WEI = 1;   LATCH_WEI = 0;
        DATA_PORT = seg_buf[i];         // 送段码
        LATCH_DATA = 1;  LATCH_DATA = 0;
        delay_ms(2);
    }
}

/* 扫一次矩阵键盘，返回键字符；无新按键返回 0
 * 行线 P1.0~P1.3 逐行拉低，列线 P1.4~P1.7 上拉输入 */
unsigned char key_scan(void)
{
    unsigned char r, c, v, key;

    KEY_PORT = 0xF0;                    // 行全低，列上拉
    if ((KEY_PORT & 0xF0) == 0xF0) {    // 无键按下
        key_locked = 0;
        return 0;
    }
    if (key_locked)                     // 已响应，等松手
        return 0;

    delay_ms(10);                       // 消抖
    KEY_PORT = 0xF0;
    if ((KEY_PORT & 0xF0) == 0xF0)
        return 0;

    key = 0;
    for (r = 0; r < 4 && key == 0; r++) {
        KEY_PORT = (unsigned char)(0xF0 | ~(1 << r));
        v = KEY_PORT & 0xF0;
        switch (v) {
        case 0xE0: c = 0; break;
        case 0xD0: c = 1; break;
        case 0xB0: c = 2; break;
        case 0x70: c = 3; break;
        default:   continue;
        }
        key = KEYMAP[r * 4 + c];
    }
    KEY_PORT = 0xF0;

    if (key != 0)
        key_locked = 1;
    return key;
}

void handle_key(unsigned char key)
{
    unsigned char d;

    if (key >= '0' && key <= '9') {
        d = key - '0';
        if (fresh) {
            entry = d;
            fresh = 0;
        } else if (entry < 3276 || (entry == 3276 && d <= 7)) {
            entry = entry * 10 + d;     // 超过 int 上限 32767 的数字忽略
        }
        show_int((int)entry);
    } else if (key == '+' || key == '-') {
        if (!fresh) {                   // 有未结算的输入，先算进 acc
            if (op == '+')      acc = acc + (int)entry;
            else if (op == '-') acc = acc - (int)entry;
            else                acc = (int)entry;
        }
        op = key;
        fresh = 1;
        show_int(acc);
    } else if (key == '=') {
        if (op == '+')      acc = acc + (int)entry;
        else if (op == '-') acc = acc - (int)entry;
        else if (!fresh)    acc = (int)entry;
        op = 0;
        fresh = 1;
        show_int(acc);
    } else if (key == 'C') {
        acc = 0;
        entry = 0;
        op = 0;
        fresh = 1;
        show_int(0);
    }
}

void main(void)
{
    unsigned char key;

    acc = 0;
    entry = 0;
    op = 0;
    fresh = 1;
    key_locked = 0;
    show_int(0);                        // 开机显示 "0"

    while (1) {
        refresh();
        key = key_scan();
        if (key != 0)
            handle_key(key);
    }
}
