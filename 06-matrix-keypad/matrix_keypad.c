#include <reg52.h>

unsigned char code seg_table[] = {
    0x3F, 0x06, 0x5B, 0x4F, 
    0x66, 0x6D, 0x7D, 0x07,  
    0x7F, 0x6F, 0x77, 0x7C,  
    0x39, 0x5E, 0x79, 0x71   
};

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for(i = ms; i > 0; i--)
        for(j = 110; j > 0; j--);
}

unsigned char key_scan(void)
{
    unsigned char row, col;
    
    P2 = 0xF0;         
    if((P2 & 0xF0) != 0xF0)  
    {
        delay_ms(10);  
        if((P2 & 0xF0) != 0xF0)
        {
            switch(P2 & 0xF0)
            {
                case 0xE0: row = 0; break;
                case 0xD0: row = 1; break;
                case 0xB0: row = 2; break;
                case 0x70: row = 3; break;
                default: return 16;
            }
            
            P2 = 0x0F;   
            switch(P2 & 0x0F)
            {
                case 0x0E: col = 0; break;
                case 0x0D: col = 1; break;
                case 0x0B: col = 2; break;
                case 0x07: col = 3; break;
                default: return 16;
            }
            
            while((P2 & 0x0F) != 0x0F); 
            delay_ms(10);                
            return row * 4 + col;        
        }
    }
    return 16; 
}

void main(void)
{
    unsigned char key_val;
    P0 = 0x00;
    
    while(1)
    {
        key_val = key_scan();
        if(key_val < 15)      
        {
            P0 = seg_table[key_val + 1];
        }
        else if(key_val == 15)
        {
            P0 = seg_table[0];
        }
    }
}