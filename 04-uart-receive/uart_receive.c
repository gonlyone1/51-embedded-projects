#include <REG52.h>
void main()
{
    TMOD=0x20;
    TL1=0xE8;
    TH1=0xE8;
    TR1=1;
    PCON=0x00;
    SCON=0x50;
    while(1)
    {
        while(!RI)
        {
            ;
        }
        RI=0;
        P2=SBUF;
    }
}