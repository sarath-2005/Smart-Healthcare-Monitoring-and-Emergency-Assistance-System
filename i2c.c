#include"header.h"
#define SI ((I2CONSET >> 3) & 1)

unsigned char i2c_error;

unsigned char i2c_wait(void)
{
    unsigned long timeout = 100000;

    while(SI == 0 && timeout > 0)
    {
        timeout--;
    }

    if(timeout == 0)
        return 0;

    return 1;
}
void i2c_init(void)
{
    // Configure P0.2 as SCL0
    PINSEL0 &= ~(3 << 4);
    PINSEL0 |=  (1 << 4);

    // Configure P0.3 as SDA0
    PINSEL0 &= ~(3 << 6);
    PINSEL0 |=  (1 << 6);

    // Disable I2C before configuration
    I2CONCLR = (1 << 6) | (1 << 5) | (1 << 3);

    // I2C clock = approximately 100 kHz
    // Assumes PCLK = 15 MHz
    I2SCLL = 75;
    I2SCLH = 75;

    // Enable I2C
    I2CONSET = (1 << 6);
}
void i2c_write(unsigned char sa,unsigned char mr,unsigned char data)
{
    i2c_error = 0;

    // START
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x08)
    {
        i2c_error = 1;
        goto exit;
    }

    I2CONCLR = (1 << 5);

    // SLA + WRITE
    I2DAT = sa & 0xFE;
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x18)
    {
        i2c_error = 2;
        goto exit;
    }

    // Register address
    I2DAT = mr;
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x28)
    {
        i2c_error = 3;
        goto exit;
    }

    // Data
    I2DAT = data;
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x28)
    {
        i2c_error = 4;
        goto exit;
    }

exit:

    I2CONSET = (1 << 4);
}
unsigned char i2c_read(unsigned char sa, unsigned char mr)
{
    unsigned char temp = 0xFF;

    i2c_error = 0;

    // START
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x08)
    {
        i2c_error = 1;
        goto exit;
    }

    I2CONCLR = (1 << 5);

    // SLA + WRITE
    I2DAT = sa & 0xFE;
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x18)
    {
        i2c_error = 2;
        goto exit;
    }

    // Register address
    I2DAT = mr;
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x28)
    {
        i2c_error = 3;
        goto exit;
    }

    // Repeated START
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x10)
    {
        i2c_error = 4;
        goto exit;
    }

    I2CONCLR = (1 << 5);

    // SLA + READ
    I2DAT = sa | 1;
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x40)
    {
        i2c_error = 5;
        goto exit;
    }

    // Receive one byte without ACK
    I2CONCLR = (1 << 2);
    I2CONCLR = (1 << 3);

    if(i2c_wait() == 0 || I2STAT != 0x58)
    {
        i2c_error = 6;
        goto exit;
    }

    temp = I2DAT;

exit:

    // STOP
    I2CONSET = (1 << 4);

    return temp;
}
void i2c_read_multi(unsigned char sa,unsigned char mr,unsigned char *data,unsigned char count)
{
    unsigned char i;
    unsigned long timeout;

    i2c_error = 0;

    if(count == 0)
        return;

    // Generate START condition
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    timeout = 100000;

    while(((I2CONSET >> 3) & 1) == 0 && timeout > 0)
        timeout--;

    if(timeout == 0)
    {
        i2c_error = 1;
        goto stop;
    }

    if((I2STAT & 0xF8) != 0x08)
    {
        i2c_error = 2;
        goto stop;
    }

    // Send slave address in write mode
    I2CONCLR = (1 << 5) | (1 << 3);
    I2DAT = sa;

    timeout = 100000;
    while(((I2CONSET >> 3) & 1) == 0 && timeout > 0)
        timeout--;

    if(timeout == 0 || (I2STAT & 0xF8) != 0x18)
    {
        i2c_error = 3;
        goto stop;
    }

    // Send register address
    I2CONCLR = (1 << 3);
    I2DAT = mr;

    timeout = 100000;
    while(((I2CONSET >> 3) & 1) == 0 && timeout > 0)
        timeout--;

    if(timeout == 0 || (I2STAT & 0xF8) != 0x28)
    {
        i2c_error = 4;
        goto stop;
    }

    // Generate repeated START
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    timeout = 100000;
    while(((I2CONSET >> 3) & 1) == 0 && timeout > 0)
        timeout--;

    if(timeout == 0 || (I2STAT & 0xF8) != 0x10)
    {
        i2c_error = 5;
        goto stop;
    }

    // Send slave address in read mode
    I2CONCLR = (1 << 5) | (1 << 3);
    I2DAT = sa | 1;

    timeout = 100000;
    while(((I2CONSET >> 3) & 1) == 0 && timeout > 0)
        timeout--;

    if(timeout == 0 || (I2STAT & 0xF8) != 0x40)
    {
        i2c_error = 6;
        goto stop;
    }

    // Receive requested bytes
    for(i = 0; i < count; i++)
    {
        if(i < count - 1)
            I2CONSET = (1 << 2);  // ACK
        else
            I2CONCLR = (1 << 2);  // NACK for last byte

        I2CONCLR = (1 << 3);

        timeout = 100000;

        while(((I2CONSET >> 3) & 1) == 0 && timeout > 0)
            timeout--;

        if(timeout == 0)
        {
            i2c_error = 7;
            goto stop;
        }

        if(i < count - 1)
        {
            if((I2STAT & 0xF8) != 0x50)
            {
                i2c_error = 8;
                goto stop;
            }
        }
        else
        {
            if((I2STAT & 0xF8) != 0x58)
            {
                i2c_error = 9;
                goto stop;
            }
        }

        data[i] = I2DAT;
    }

stop:
    // Generate STOP condition
    I2CONSET = (1 << 4);
    I2CONCLR = (1 << 3) | (1 << 2);
}
