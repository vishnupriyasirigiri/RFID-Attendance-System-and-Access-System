#include <LPC21xx.H>
#include "header.h"
void uart0_init(unsigned int baud)
{
int pclk,result=0;
if(VPBDIV==0)
pclk=15000000;
else if(VPBDIV==1)
pclk=60000000;
else if(VPBDIV==2)
pclk=30000000;
result=pclk/(16*baud);
PINSEL0 |= 0x05;
U0LCR=0x83;
U0DLL=result&0xff;
U0DLM=(result>>8)&0xff;
U0LCR=0X03;
}

#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
U0THR=data;
while(THRE==0);
}

#define RDR (U0LSR&1)
unsigned char uart0_rx(void)
{
while(RDR==0);
return U0RBR;
}

void uart0_tx_string(u8 *ptr)
{
while(*ptr!=0)
{

uart0_tx(*ptr);
ptr++;
}
}
void uart0_rx_string(u8 *p,u32 max_size)
{   u32 i;
for( i=0;i<max_size;i++)
{
while(RDR==0);
p[i]=U0RBR;
if(p[i]=='\r')
{
break;
}
}
p[i]='\0';
}
