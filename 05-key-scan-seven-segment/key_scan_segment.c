#include <reg52.h>

unsigned char code seg_table[] = {
    0x3F,  // 0
    0x06,  // 1
    0x5B,  // 2
    0x4F,  // 3
    0x66   // 4
};

sbit K1 = P3^1;  
sbit K2 = P3^0;  
sbit K3 = P3^2;
sbit K4 = P3^3;

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for(i = ms; i > 0; i--)
        for(j = 110; j > 0; j--);
}

void main(void)
{
    P0 = 0x00;  
    while(1)
    {
        // K1
        if(K1 == 0)
        {
            delay_ms(10);      
            if(K1 == 0)
                P0 = seg_table[1];
            while(!K1);       
				}
        else if(K2 == 0)
        {
            delay_ms(10);
            if(K2 == 0)
                P0 = seg_table[2];
            while(!K2);
        }
        else if(K3 == 0)
        {
            delay_ms(10);
            if(K3 == 0)
                P0 = seg_table[3];
            while(!K3);
        }
        else if(K4 == 0)
        {
            delay_ms(10);
            if(K4 == 0)
                P0 = seg_table[4];
            while(!K4);
        }
    }
}