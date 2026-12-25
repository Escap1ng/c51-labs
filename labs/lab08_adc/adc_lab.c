/* ADC0809 模数转换：STC89C52RC，11.0592MHz，CH7 采集电位器分压，串口回传 */
#include <reg52.h>
volatile unsigned char xdata adc_ch _at_ 0x7FFF;  /* P2.7=0片选，低3位111=CH7 */
volatile unsigned char adcDone = 0;                /* 转换结束标志 */
void  InitTimer1(void)                 /* 定时器1方式2：波特率发生器 */
{
    TMOD &= 0x0F;
    TMOD |= 0x20;
    TH1 = 0xFD;                        /* 9600bps @11.0592MHz */
    TL1 = 0xFD;
    TR1 = 1;
}
void  InitUart(void)
{
    PCON &= 0x7F;                      /* SMOD=0 */
    SCON = 0x50;                       /* 方式1，允许接收 */
}
void  InitInt0(void)
{
    IT0 = 1;                           /* 下降沿触发（EOC反相后接INT0） */
    EX0 = 1;
    EA  = 1;
}
void  SendChar(unsigned char c)
{
    SBUF = c;
    while (!TI);
    TI = 0;
}
void  SendStr(char code *s)
{
    while (*s)
        SendChar(*s++);
}
void  DelayMs(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 114; j++);
}
void  INT0_ISR(void) interrupt 0       /* EOC变高→INT0下降沿：转换结束 */
{
    adcDone = 1;
}
void  main(void)
{
    unsigned char  adcVal;
    unsigned int   vol;                /* 单位：0.01V */
    InitTimer1();
    InitUart();
    InitInt0();
    while (1)
    {
        adcDone = 0;
        adc_ch = 0;                    /* 写0x7FFF：启动CH7转换 */
        while (!adcDone);              /* 等INT0通知转换结束 */
        adcVal = adc_ch;               /* 读转换结果 */
        vol = (unsigned long)adcVal * 500 / 255;   /* 255对应5.00V */
        SendStr("VOL: ");
        SendChar('0' + vol / 100);
        SendChar('.');
        SendChar('0' + vol / 10 % 10);
        SendChar('0' + vol % 10);
        SendStr(" V\r\n");
        DelayMs(200);                  /* 约200ms刷新一次 */
    }
}
