#include <REG52.h>
sbit P2_2 = P2^2;
sbit P2_3 = P2^3;
sbit P2_4 = P2^4;

unsigned char code LEDGY[] = {0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,
                              0x80,0x90,0x88,0x83,0xC6,0xA1,0x86,0x8E};
unsigned char r0;

void Delay(unsigned int t)
{
    unsigned int i,j;
    for(i=t;i>0;i--)
        for(j=110;j>0;j--);
}

void main(void)
{
    IT0 = 1;
    IT1 = 1;
    EX0 = 1;
    EX1 = 1;
    EA = 1;
    r0 = 5;
    while(1)
    {
        P0 = ~LEDGY[r0];
        P2_2 = 1;
        P2_3 = 1;
        P2_4 = 1;
        Delay(1);
    }
}

void INT00() interrupt 0
{
    r0++;
    if(r0 >= 16) r0 = 0;
}

void INT01() interrupt 2
{
    r0--;
    if(r0 >= 16) r0 = 15;
}