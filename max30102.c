#include "header.h"

#define MAX30102_ADDR  0xAE
#define SAMPLE_COUNT   20

extern unsigned char i2c_error;

unsigned long red_buffer[SAMPLE_COUNT];
unsigned long ir_buffer[SAMPLE_COUNT];

unsigned char max30102_error = 0;
float red_dc, ir_dc;
float red_ac, ir_ac;
float red_ratio, ir_ratio;
float ratio;
float spo2;


void max30102_init(void)
{
    i2c_error = 0;
        max30102_error=0;

    // Reset sensor
    i2c_write(MAX30102_ADDR, 0x09, 0x40);
    delay_ms(100);

    // FIFO configuration
    i2c_write(MAX30102_ADDR, 0x08, 0x50);

    // SpO2 mode: RED + IR
    i2c_write(MAX30102_ADDR, 0x09, 0x03);

    // SpO2 configuration
    i2c_write(MAX30102_ADDR, 0x0A, 0x27);

    // RED LED current
    i2c_write(MAX30102_ADDR, 0x0C, 0x24);

    // IR LED current
    i2c_write(MAX30102_ADDR, 0x0D, 0x24);

    // Reset FIFO pointers
    i2c_write(MAX30102_ADDR, 0x04, 0x00);
    i2c_write(MAX30102_ADDR, 0x05, 0x00);
    i2c_write(MAX30102_ADDR, 0x06, 0x00);

    if(i2c_error != 0)
        max30102_error = 1;
}


unsigned char max30102_check(void)
{
    unsigned char id;

    i2c_error = 0;

    id = i2c_read(MAX30102_ADDR, 0xFF);

    if(i2c_error != 0)
        return 0x00;

    return id;
}


unsigned char max30102_available(void)
{
    unsigned char wr_ptr;
    unsigned char rd_ptr;

    i2c_error = 0;
    wr_ptr = i2c_read(MAX30102_ADDR, 0x04);

    if(i2c_error != 0)
        return 0;

    rd_ptr = i2c_read(MAX30102_ADDR, 0x06);

    if(i2c_error != 0)
        return 0;

    return (wr_ptr - rd_ptr) & 0x1F;
}


void max30102_read_fifo(unsigned long *red,unsigned long *ir)
{
    unsigned char data[6];

    i2c_error = 0;

    i2c_read_multi(MAX30102_ADDR, 0x07, data, 6);

    if(i2c_error != 0)
    {
        max30102_error = 1;
        *red = 0;
        *ir = 0;
        return;
    }

    *red = ((unsigned long)data[0] << 16) |((unsigned long)data[1] << 8)  |data[2];

    *ir = ((unsigned long)data[3] << 16) |((unsigned long)data[4] << 8)  |data[5];

    // MAX30102 uses 18-bit sample values
    *red = *red & 0x3FFFF;
    *ir = *ir & 0x3FFFF;
}


void max30102_get_samples(void)
{
    unsigned int i;
    unsigned long timeout;

    max30102_error = 0;

    for(i = 0; i < SAMPLE_COUNT; i++)
    {
        // Wait for a FIFO sample
        timeout = 1000000;

        while(max30102_available() == 0 && timeout > 0)
        {
            if(i2c_error != 0)
                break;

            timeout--;
        }

        if(timeout == 0 || i2c_error != 0)
        {
            max30102_error = 1;
            return;
        }

        // Read RED and IR samples
        max30102_read_fifo(&red_buffer[i], &ir_buffer[i]);

        if(max30102_error != 0)
            return;
    }
}
void max30102_display(void)
{
    //lcd_cmd(0xC0);
    //lcd_string("SpO2:");

    //lcd_cmd(0xC6);
    //lcd_float(spo2);
    //lcd_string("%   ");
        uart0_string("\r\nspo2:");
        uart0_float(spo2);
        uart0_string("%\r\n");
}
void max30102_calculate_ac_dc(void)
{
    unsigned int i;
    unsigned long red_sum = 0;
    unsigned long ir_sum = 0;

    unsigned long red_min = 0xFFFFFFFF;
    unsigned long red_max = 0;

    unsigned long ir_min = 0xFFFFFFFF;
    unsigned long ir_max = 0;

    for(i = 0; i < SAMPLE_COUNT; i++)
    {
        red_sum += red_buffer[i];
        ir_sum += ir_buffer[i];

        if(red_buffer[i] < red_min)
            red_min = red_buffer[i];

        if(red_buffer[i] > red_max)
            red_max = red_buffer[i];

        if(ir_buffer[i] < ir_min)
            ir_min = ir_buffer[i];

        if(ir_buffer[i] > ir_max)
            ir_max = ir_buffer[i];
    }

    red_dc = (float)red_sum / SAMPLE_COUNT;
    ir_dc = (float)ir_sum / SAMPLE_COUNT;

    red_ac = (float)(red_max - red_min) / 2.0;
    ir_ac = (float)(ir_max - ir_min) / 2.0;
}
void max30102_calculate_ratio(void)
{
    if(red_dc == 0 || ir_dc == 0 || ir_ac == 0)
    {
        ratio = 0;
        return;
    }

    red_ratio = red_ac / red_dc;
    ir_ratio = ir_ac / ir_dc;

    ratio = red_ratio / ir_ratio;
}
void max30102_calculate_spo2(void)
{
    spo2 = 110.0 - (25.0 * ratio);

    if(spo2 > 100)
        spo2 = 100;

    if(spo2 < 0)
        spo2 = 0;
     if(spo2 < 85)
    {
        uart0_string("\r\nDANGER! LOW SPO2\r\n");
    }
    else
    {
        uart0_string("\r\nSPO2 NORMAL\r\n");
    }
}
