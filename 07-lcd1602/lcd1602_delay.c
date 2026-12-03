#include <reg52.h>

#define LCD_DAT P0
sbit RS = P2^0;
sbit RW = P2^1;
sbit E  = P2^2;


void Delay1ms(unsigned int n)
{
    unsigned int i;
    while (n--)
        for (i = 0; i < 110; i++);
}


void LcdWriteCmd(unsigned char cmd)
{
    RS = 0;
    RW = 0;
    LCD_DAT = cmd;
    E = 1;  Delay1ms(1);
    E = 0;  Delay1ms(1);
}


void LcdWriteData(unsigned char dat)
{
    RS = 1;
    RW = 0;
    LCD_DAT = dat;
    E = 1;  Delay1ms(1);
    E = 0;  Delay1ms(1);
}


void LcdInit(void)
{
    Delay1ms(20);        
    LcdWriteCmd(0x38);
    Delay1ms(5);
    LcdWriteCmd(0x38);
    Delay1ms(1);
    LcdWriteCmd(0x38);
    LcdWriteCmd(0x0C);     
    LcdWriteCmd(0x06);    
    LcdWriteCmd(0x01);     
    Delay1ms(2);
}


void LcdShowStr(unsigned char x, unsigned char y, unsigned char *str)
{
    unsigned char addr = (y == 0) ? 0x00 : 0x40;
    LcdWriteCmd(0x80 | (addr + x));
    while (*str)
        LcdWriteData(*str++);
}

void main(void)
{
    LcdInit();

    LcdShowStr(0, 0, "I Love XiJing");  
    LcdShowStr(3, 1, "University");      

    while (1);
}
