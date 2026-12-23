
#include <LPC21xx.H>
#include<stdio.h>
#include "header.h"

RTC t1;
void set_rtc(void)
{
i2c_write(0xd0,0x00,0x22);//sec
i2c_write(0xd0,0x01,0x35);//min
i2c_write(0xd0,0x02,0x14);//hr
i2c_write(0xd0,0x04,0x15);//date
i2c_write(0xd0,0x05,0x12);//month
i2c_write(0xd0,0x06,0x26);//year
}
void read_rtc(void)
{
t1.sec=i2c_read(0xD1,0x00);
t1.min=i2c_read(0xD1,0x01);
t1.hr=i2c_read(0xD1,0x02);
t1.day=i2c_read(0xD1,0x03);
t1.date=i2c_read(0xD1,0x04);
t1.month=i2c_read(0xD1,0x05);
t1.year=i2c_read(0xD1,0x06);
}
void print_RTC(u8 *ptr, u8 *rtc_str)
{
unsigned char sec;
unsigned char min;
unsigned char hr;
unsigned char date;
unsigned char month;
unsigned char year;

sec=ptr[0];
min=ptr[1];
hr=ptr[2];
date=ptr[4];
month=ptr[5];
year=ptr[6];
sprintf(rtc_str,"%02X/%02X/20%02X %02X:%02X:%02X",
date, month, year, hr, min, sec);
}
void print_rtc(u8 *rtc_str)
{
u8 rt[8];
read_rtc();
rt[0]=t1.sec;
rt[1]=t1.min;
rt[2]=t1.hr;
rt[3]=t1.day;
rt[4]=t1.date;
rt[5]=t1.month;
rt[6]=t1.year;
print_RTC(rt, rtc_str);
}
