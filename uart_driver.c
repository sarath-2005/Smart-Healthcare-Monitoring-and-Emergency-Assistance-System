#include "header.h"

#define PCLK 15000000UL

void uart0_init(unsigned int baud)
{
    unsigned int result;

    // Configure P0.0 as TXD0 and P0.1 as RXD0
    PINSEL0 &= ~(0x0F);
    PINSEL0 |= 0x05;

    // Calculate baud-rate divisor
    result = (PCLK + (8 * baud)) / (16 * baud);

    // Enable DLAB
    U0LCR = 0x83;

    // Set baud rate
    U0DLL = result & 0xFF;
    U0DLM = (result >> 8) & 0xFF;

    // Disable DLAB and configure 8-bit data
    U0LCR = 0x03;

    // Enable and reset UART FIFO
    U0FCR = 0x07;
}

void uart0_tx(unsigned char data)
{
    // Wait until transmitter is ready
    while(((U0LSR >> 5) & 1) == 0);

    U0THR = data;
}

#define RDR (U0LSR & 1)

unsigned char uart0_rx(void)
{
    while(RDR == 0);

    return U0RBR;
}

void uart0_string(char *ptr)
{
    while(*ptr)
    {
        uart0_tx(*ptr);
        ptr++;
    }
}

void uart0_integer(int num)
{
    int a[10];
    int i;

    if(num == 0)
    {
        uart0_tx('0');
        return;
    }

    if(num < 0)
    {
        num = -num;
        uart0_tx('-');
    }

    i = 0;

    while(num > 0)
    {
        a[i] = num % 10 + 48;
        num = num / 10;
        i++;
    }

    for(i = i - 1; i >= 0; i--)
    {
        uart0_tx(a[i]);
    }
}

void uart0_float(float f)
{
    int integer_part;
    int decimal_part;

    if(f < 0)
    {
        uart0_tx('-');
        f = -f;
    }

    integer_part = (int)f;

    decimal_part = (int)((f - integer_part) * 100);

    uart0_integer(integer_part);

    uart0_tx('.');

    if(decimal_part < 10)
        uart0_tx('0');

    uart0_integer(decimal_part);
}
