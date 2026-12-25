#include "header.h"
#define LED (1<<26)
#define BUZ (1<<25)
#define threshold_val 38.0
float temperature_value;

void temperature_init(void)
{
    IODIR0 = (1<<26 | 1<<25);

    IOSET0 = LED;
    IOCLR0 = BUZ;

    uart0_init(9600);
    lcd_init();
    adc_init();

    uart0_string("serial monitor on\r\n");
}
void temperature_read(void)
{
    int i;
    int adc_val;
    float vout;
    float temparature;
    float total;
    float avg;

    total = 0;

    for(i = 0; i < 20; i++)
    {
        adc_val = adc_read(1);

        vout = ((float)adc_val * 3.3) / 1023.0;

        temparature = (vout) / 0.1;

        total += temparature;

        delay_ms(50);
    }

    avg = total / 20;
    temperature_value=avg;

    //lcd_cmd(0x80);
//lcd_string("Temp:");

//lcd_cmd(0x85);
//lcd_float(avg);
//lcd_string(" C   ");

    //uart0_string("Total temparature:");
    //uart0_float(total);

    uart0_string("\r\nAverage temparature :");
    uart0_float(avg);

    if(avg > threshold_val)
    {
        IOCLR0 = LED;
        IOSET0 = BUZ;

        uart0_string("\r\nLED IS ON");
        uart0_string("\r\nBUZZER IS ON");
        uart0_string("\r\nTEMPARATURE IS HIGH\r\n");
        uart0_string("\r\n PATIENT IS IN DANGER");
    }
    else
    {
        IOSET0 = LED;
        IOCLR0 = BUZ;

        uart0_string("\r\nLED IS OFF");
        uart0_string("\r\nBUZZER IS OFF");
        uart0_string("\r\nTEMPARATURE IS NORMAL");
        uart0_string("\r\nPATIENT IS SAFE\r\n");
    }
}
