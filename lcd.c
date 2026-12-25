#include"header.h"
void lcd_data(unsigned char data)
{
IOCLR1=0XFE0000;
IOSET1=(data &0XF0)<<16;
IOSET1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
IOCLR1=0XFE0000;
IOSET1=(data &0X0F)<<20;
IOSET1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
}
void lcd_cmd(unsigned int cmd)
{
IOCLR1=0XFE0000;
IOSET1=(cmd &0XF0)<<16;
IOCLR1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
IOCLR1=0XFE0000;
IOSET1=(cmd&0X0F)<<20;
IOCLR1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
}
void lcd_init(void)
{
IODIR1=0XFE0000;
PINSEL2|=0X00;

lcd_cmd(0X02);
lcd_cmd(0X0e);
lcd_cmd(0X28);
lcd_cmd(0x01);
}

void lcd_string(char *ptr)
{
while(*ptr!='\0')
{
lcd_data(*ptr);
ptr++;
}
}
void lcd_integer(int num)
{
int a[10],i;
if(num==0)
{
lcd_data('0');
}
if(num<0)
{
num=-num;
lcd_data('-');
}
i=0;
while(num>0)
{
a[i]=(num%10+48);
num=num/10;
i++;
}
for(i=i-1;i>=0;i--)
{
lcd_data(a[i]);
}
}
void lcd_float(float f)
{
int num;
if(f<0)
{
lcd_data('_');
f=-f;
}
if(f==0)
{
lcd_string("0.0");
return;
}
num=(int)f;
lcd_integer(num);
lcd_data('.');
num=(int)((f-(int)f)*100);
lcd_integer (num);
}
