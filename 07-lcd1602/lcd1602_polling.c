#include <reg52.h>
#include <string.h>

#define LCD     P0
sbit RS  = P2^6;
sbit RW  = P2^5;
sbit E   = P2^7;
sbit BF  = P0^7;

#define FOSC    11059200L
#define BAUD    9600

void WAIT(void)
{
    LCD = 0xFF;
    RS  = 0;
    RW  = 1;
    E   = 0;
    do { E = 1; E = 0; } while (BF);
}

void W_CMD(unsigned char cmd)
{
    WAIT();
    RS  = 0;
    RW  = 0;
    LCD = cmd;
    E   = 1; E = 0;
}

void W_DATA(unsigned char dat)
{
    WAIT();
    RS  = 1;
    RW  = 0;
    LCD = dat;
    E   = 1; E = 0;
}

void LCD_INIT(void)
{
    W_CMD(0x01);
    W_CMD(0x38);
    W_CMD(0x0C);
    W_CMD(0x06);
}

void LCD_STR(unsigned char *str)
{
    while (*str) {
        W_DATA(*str++);
    }
}

void LCD_LINE(unsigned char line)
{
    if (line == 1) W_CMD(0x80);
    else           W_CMD(0xC0);
}

void main(void)
{
    LCD_INIT();

    LCD_LINE(1);
    LCD_STR("I Love XiJing Un");

    LCD_LINE(2);
    LCD_STR("iversity          ");

    while (1);
}

#if 0

unsigned char rx_buf[32];
unsigned char rx_idx = 0;
bit  rx_ready = 0;

void UART_INIT(void)
{
    TMOD &= 0x0F;
    TMOD |= 0x20;
    TH1 = TL1 = 256 - (FOSC/12/BAUD/32);
    SCON = 0x50;
    TR1 = 1;
    ES  = 1;
    EA  = 1;
}

void UART_ISR(void) interrupt 4
{
    if (RI) {
        RI = 0;
        rx_buf[rx_idx] = SBUF;
        if (rx_buf[rx_idx] == '\r' || rx_idx >= 30) {
            rx_buf[rx_idx] = '\0';
            rx_ready = 1;
        } else {
            rx_idx++;
        }
    }
}

void main_uart(void)
{
    unsigned char i;
    LCD_INIT();
    UART_INIT();

    LCD_LINE(1);
    LCD_STR("Waiting...");

    while (1) {
        if (rx_ready) {
            rx_ready = 0;
            rx_idx   = 0;

            LCD_LINE(1);
            LCD_STR("                ");
            LCD_LINE(2);
            LCD_STR("                ");

            LCD_LINE(1);
            for (i = 0; i < 16 && rx_buf[i]; i++) W_DATA(rx_buf[i]);
            if (rx_buf[16]) {
                LCD_LINE(2);
                for (i = 16; i < 32 && rx_buf[i]; i++) W_DATA(rx_buf[i]);
            }
        }
    }
}

#endif