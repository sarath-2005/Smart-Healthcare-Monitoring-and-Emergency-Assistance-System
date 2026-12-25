#ifndef HEADER_H
#define HEADER_H

#include <lpc21xx.h>
#include <stdio.h>
#include <string.h>

// Delay functions
extern void delay_s(unsigned int sec);
extern void delay_ms(unsigned int ms);

// ADC
extern void adc_init(void);
extern unsigned int adc_read(unsigned int ch_num);

// LCD
extern void lcd_init(void);
extern void lcd_data(unsigned char data);
extern void lcd_cmd(unsigned int cmd);
extern void lcd_string(char *ptr);
extern void lcd_integer(int num);
extern void lcd_float(float f);
extern void lcd_health_display(void);

// UART
extern void uart0_init(unsigned int baud);
extern void uart0_tx(unsigned char data);
extern unsigned char uart0_rx(void);
extern void uart0_string(char *ptr);
extern void uart0_integer(int num);
extern void uart0_float(float f);

// RTC
extern void rtc_init(void);
extern void rtc_set(void);
extern void rtc_read(void);
extern void rtc_display(void);
extern unsigned int rtc_date;
extern unsigned int rtc_month;
extern unsigned int rtc_year;
extern unsigned int rtc_hour;
extern unsigned int rtc_min;
extern unsigned int rtc_sec;


// I2C
extern unsigned char i2c_error;
extern void i2c_init(void);
extern unsigned char i2c_read(unsigned char sa, unsigned char mr);
extern void i2c_write(unsigned char sa, unsigned char mr, unsigned char data);
extern void i2c_read_multi(unsigned char sa, unsigned char mr,unsigned char *data, unsigned char count);

// MAX30102
extern void max30102_init(void);
extern unsigned char max30102_check(void);
extern unsigned char max30102_available(void);
extern void max30102_read_fifo(unsigned long *red, unsigned long *ir);
extern void max30102_get_samples(void);

extern void max30102_calculate_ac_dc(void);
extern void max30102_calculate_ratio(void);
extern void max30102_calculate_spo2(void);
extern void max30102_display(void);

extern unsigned char max30102_error;
extern float spo2;

// Temperature
extern void temperature_init(void);
extern void temperature_read(void);
extern float temperature_value;
#endif
