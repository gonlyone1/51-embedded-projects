#include <reg51.h>

sbit P2_2 = P2^2;
sbit P2_3 = P2^3;
sbit P2_4 = P2^4;

void Delay(void)
{
    unsigned char r1;
    for(r1 = 0; r1 <= 0x00; r1++)
    {
        unsigned char r0 = 0x06;
        while(r0--);
    }
}

void main(void)
{
    while(1)
    {
        P0 = 0x06;
        P2_2 = 1;
        P2_3 = 1;
        P2_4 = 1;
        Delay();

        P0 = 0x5B;
        P2_2 = 0;
        P2_3 = 1;
        P2_4 = 1;
        Delay();

        P0 = 0x4F;
        P2_2 = 1;
        P2_3 = 0;
        P2_4 = 1;
        Delay();

        P0 = 0x66;
        P2_2 = 0;
        P2_3 = 0;
        P2_4 = 1;
        Delay();

        P0 = 0x6D;
        P2_2 = 1;
        P2_3 = 1;
        P2_4 = 0;
        Delay();

        P0 = 0x7D;
        P2_2 = 0;
        P2_3 = 1;
        P2_4 = 0;
        Delay();

        P0 = 0x07;
        P2_2 = 1;
        P2_3 = 0;
        P2_4 = 0;
        Delay();

        P0 = 0x7F;
        P2_2 = 0;
        P2_3 = 0;
        P2_4 = 0;
        Delay();
    }
}