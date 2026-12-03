#include <REG52.h>

sbit LED = P2 ^ 0;

void main()
{
    IT0 = 1;
    EX0 = 1;
    EA = 1;
    LED = 1;

    while (1)
    {
    }
}

void liangmie() interrupt 0
{
    LED = !LED;
}