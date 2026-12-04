/* 串口逆序回送：STC89C52RC，11.0592MHz，定时器1方式2自动重装产生波特率，中断收发 */
#include <reg52.h>

#define  BAUD     9600                 /* 波特率选择：1200/4800/9600/19200/57600 */

/* 波特率 = 2^SMOD/32 × (FOSC/12)/(256-TH1)，FOSC=11.0592MHz 时 FOSC/12/32 = 28800 */
#if   BAUD == 1200
    #define  SMOD_VAL   0x00
    #define  RELOAD     0xE8           /* 28800/24 */
#elif BAUD == 4800
    #define  SMOD_VAL   0x00
    #define  RELOAD     0xFA           /* 28800/6  */
#elif BAUD == 9600
    #define  SMOD_VAL   0x00
    #define  RELOAD     0xFD           /* 28800/3  */
#elif BAUD == 19200
    #define  SMOD_VAL   0x80
    #define  RELOAD     0xFD           /* 57600/3  */
#elif BAUD == 57600
    #define  SMOD_VAL   0x80
    #define  RELOAD     0xFF           /* 57600/1  */
#elif BAUD == 38400
    #define  SMOD_VAL   0x80
    #define  RELOAD     0xFE           /* 57600/2=28800，最接近38400的档位，用于验证失败 */
#else
    #error "该波特率无法由11.0592MHz+定时器1方式2整定"
#endif

#define  MAX_LEN  30                   /* 字符串最大长度 */

unsigned char  xdata  rxBuf[MAX_LEN];  /* 接收缓冲 */
volatile unsigned char  rxNum  = 0;    /* 已收到的字符个数 */
volatile unsigned char  rxOver = 0;    /* 收到完整字符串标志 */
volatile unsigned char  txLeft = 0;    /* 还须发送的字节数（含结束符） */

void  InitTimer1(void)
{
    TMOD &= 0x0F;                      /* 清定时器1控制位 */
    TMOD |=  0x20;                     /* 定时器1方式2：8位自动重装 */
    TH1 = RELOAD;
    TL1 = RELOAD;
    TR1 = 1;                           /* 启动定时器1，作波特率发生器 */
}

void  InitUart(void)
{
    PCON = (PCON & 0x7F) | SMOD_VAL;   /* SMOD=1时波特率加倍 */
    SCON = 0x50;                       /* 串口方式1，REN=1允许接收 */
    ES = 1;                            /* 开串口中断 */
    EA = 1;                            /* 开总中断 */
}

void  SendNext(void)                   /* 逆序取一个字符发送，取完后发结束符 */
{
    if (txLeft)
    {
        txLeft--;
        SBUF = txLeft ? rxBuf[txLeft - 1] : 0x20;
    }
}

void  main(void)
{
    InitTimer1();
    InitUart();
    while (1)
    {
        if (rxOver)                    /* 收到以空格结尾的完整字符串 */
        {
            EA = 0;
            rxOver = 0;
            txLeft = rxNum + 1;
            rxNum  = 0;
            EA = 1;
            SendNext();                /* 启动第一个字节，其余由中断续发 */
        }
    }
}

void  ISP_Uart(void) interrupt 4
{
    unsigned char  c;

    if (TI)
    {
        SendNext();
        TI = 0;
    }
    if (RI)
    {
        c = SBUF;
        if (c == 0x20)                 /* 空格为终止符 */
        {
            if (rxNum)
                rxOver = 1;
        }
        else if (rxNum < MAX_LEN)
            rxBuf[rxNum++] = c;
        RI = 0;
    }
}
