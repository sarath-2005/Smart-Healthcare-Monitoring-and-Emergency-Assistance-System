#include "header.h"

#define DONE ((ADDR >> 31) & 1)

void adc_init(void)
{
    // Configure P0.28 as ADC channel 1
    PINSEL1 &= ~(3 << 24);
    PINSEL1 |=  (1 << 24);

    // Enable ADC, select clock and set conversion settings
    ADCR = (1 << 21) | (4 << 8);
}

unsigned int adc_read(unsigned int ch_num)
{
    unsigned int result;
    unsigned long timeout;

    // Select ADC channel
    ADCR &= ~(0xFF);
    ADCR |= (1 << ch_num);

    // Start ADC conversion
    ADCR &= ~(7 << 24);
    ADCR |= (1 << 24);

    // Wait for conversion with timeout
    timeout = 100000;

    while(DONE == 0 && timeout > 0)
    {
        timeout--;
    }

    // Stop conversion
    ADCR &= ~(7 << 24);

    if(timeout == 0)
        return 0;

    // Read 10-bit ADC result
    result = (ADDR >> 6) & 0x3FF;

    return result;
}
