#include "header.h"
//#define PCLK 15000000UL
unsigned int rtc_sec;
unsigned int rtc_min;
unsigned int rtc_hour;
unsigned int rtc_date;
unsigned int rtc_month;
unsigned int rtc_year;


void rtc_init(void)
{
    // Stop RTC
    CCR = 0x00;

    // Configure prescaler for 15 MHz PCLK
    PREINT = 456;
    PREFRAC = 25024;

    // Enable RTC
    CCR = 0x01;
}


void rtc_set(void)
{
    // Stop RTC before setting time
    CCR = 0x00 ;

    SEC = 0;
    MIN = 30;
    HOUR = 3;

    DOM = 18;
    MONTH = 12;
    YEAR = 2026;

    // Start RTC
    CCR = 0x01;
}


void rtc_read(void)
{
    rtc_sec   = SEC;
    rtc_min   = MIN;
    rtc_hour  = HOUR;
    rtc_date  = DOM;
    rtc_month = MONTH;
    rtc_year  = YEAR;
}


void rtc_display(void)
{
    unsigned int display_hour;

    rtc_read();

    // Display date
    if(rtc_date < 10)
        uart0_tx('0');

    uart0_integer(rtc_date);
    uart0_tx('/');

    if(rtc_month < 10)
        uart0_tx('0');

    uart0_integer(rtc_month);
    uart0_tx('/');

    uart0_integer(rtc_year);

    uart0_string("  ");

    // Convert 24-hour format to 12-hour format
    display_hour = rtc_hour;

    if(display_hour >= 12)
    {
        if(display_hour > 12)
            display_hour = display_hour - 12;
    }
    else
    {
        if(display_hour == 0)
            display_hour = 12;
    }

    if(display_hour < 10)
        uart0_tx('0');

    uart0_integer(display_hour);
    uart0_tx(':');

    if(rtc_min < 10)
        uart0_tx('0');

    uart0_integer(rtc_min);
    uart0_tx(':');

    if(rtc_sec < 10)
        uart0_tx('0');

    uart0_integer(rtc_sec);

    if(rtc_hour >= 12)
        uart0_string(" PM\r\n");
    else
        uart0_string(" AM\r\n");
}
