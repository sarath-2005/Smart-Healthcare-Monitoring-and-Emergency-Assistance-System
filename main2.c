#include "header.h"
void lcd_health_display(void)
{
    lcd_cmd(0x80);

    lcd_integer(rtc_date);
    lcd_string("/");
    lcd_integer(rtc_month);
    lcd_string("/");
    lcd_integer(rtc_year % 100);

    lcd_string(" O2:");
    lcd_integer((int)spo2);
    lcd_string("% ");

    lcd_cmd(0xC0);

    lcd_integer(rtc_hour % 12 == 0 ? 12 : rtc_hour % 12);
    lcd_string(":");
    if(rtc_min < 10) lcd_string("0");
    lcd_integer(rtc_min);

    lcd_string(":");
    if(rtc_sec < 10) lcd_string("0");
    lcd_integer(rtc_sec);

    if(rtc_hour >= 12)
        lcd_string("PM");
    else
        lcd_string("AM");

    lcd_string(" ");
    lcd_integer((int)temperature_value);
    lcd_string("C");
}
int main(void)
{
    unsigned char sensor_id;
        unsigned char sensor_connected=0;


    // Initialize temperature, LCD, UART and ADC
    temperature_init();

    // Initialize I2C
    i2c_init();

    // Initialize internal RTC
    rtc_init();

    // Set RTC only when setting the clock for the first time.
    // Uncomment the next line only when you need to set the date/time.
     rtc_set();
        while(1)
    {
        rtc_display();
                temperature_read();
                if(sensor_connected==0)
                {
                sensor_id=max30102_check();
                if(sensor_id==0x15)
                {
          max30102_init();
        if(max30102_error == 0)
                {
                sensor_connected=1;
            uart0_string("MAX30102 detected\r\n");
                        }
        else
                {
            uart0_string("MAX30102 initialization failed\r\n");
    }
        }
    else
    {
        uart0_string("MAX30102 not detected\r\n");
    }
}
    if(sensor_connected==1)
    {
        max30102_get_samples();

            if(max30102_error == 0)
            {
                max30102_calculate_ac_dc();
                max30102_calculate_ratio();
                max30102_calculate_spo2();
                max30102_display();

            }
            else
            {
                uart0_string("MAX30102 sample read failed\r\n");
                                sensor_connected=0;
            }
        }
                lcd_health_display();

        delay_ms(2000);
    }
}
