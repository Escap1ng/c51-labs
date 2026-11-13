#include <reg52.h>

void delay(unsigned int t) { while (t--) ; }

void main(void)
{
    unsigned char i;
    while (1) {
        for (i = 0; i < 8; i++) {
            P1 = (unsigned char)~(1 << i);
            P2 = (unsigned char)~(1 << i);
            P3 = (unsigned char)~(1 << i);
            delay(40000);
        }
        P1 = 0xFF; P2 = 0xFF; P3 = 0xFF;
        delay(40000);
    }
}
