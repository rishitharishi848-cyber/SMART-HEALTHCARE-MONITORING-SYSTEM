//////Main.c
#include <LPC21xx.H>
#include<stdio.h>
#include "headerp.h"
#include "max.h"
#include "spo2.h"
MAX_ST sensor;
s16 ir_filtered;
#define SPO2_LIMIT 95
u8 spo2 = 0;
unsigned int hh,mm,ss;
unsigned int day,month,year;
unsigned int hh12;
char a[100];
char* ampm;
char line[40];
float avg1;
int main(void) {
char data[100];
u16 sensor_count = 0;
u16 rtc_count =0;
/* UART */
uart0_init(9600);
/* I2C */
i2c_init();
/* max301002 */
max_init();
/* max301002 */
SpO2_Init();
rtc_init();
adc_init();
read_temp();
while(1)
{
/************ MAX30102 ************/
max_readfifo(&sensor);
SpO2_Process(sensor.red, sensor.ir);
spo2 = Get_SpO2();
sensor_count++;
rtc_count++;
/************ Every 1 Second ************/
if(sensor_count >= 100)
{
sensor_count = 0;
sprintf(data,"spo2:%d\r\n",spo2);
uart0_tx_string(data);
}
if(rtc_count>=200) {
uart0_tx_string("RTC condition entered\r\n");
rtc_count=0;
rtc_get_time(&hh,&mm,&ss);
rtc_get_date(&day,&month,&year);
ampm=(hh>=12)?"PM":"AM";
hh12=hh%12;
if(hh12==0)
hh12=12;
sprintf(line,"%02u:%02u:%02u %s %02u|%02u|
%02u",hh12,mm,ss,ampm,day,month,year%100); uart0_tx_string((unsigned char*)line);
uart0_tx_string("\r\n");
avg1=read_temp();
sprintf(a,"temperature:%.2f\r\n",avg1);
uart0_tx_string((unsigned char*)a);
}
}