
#include <LPC21xx.H>
#include "header.h"
volatile u8 card[13];
volatile u8 flag=0;
void uart0_isr(void)__irq{
static u8 i=0;
u8 ch;
while(U0LSR&1){
ch=U0RBR;
if(flag==0){
if(ch=='\r'||ch=='\n')
continue;
card[i++]=ch;
if(i==12){
card[i]='\0';
i=0;
flag=1;
}
}
}
VICVectAddr=0;
}

void config_vic_for_uart0(void){
VICIntSelect =0;
VICVectCntl0=(1<<5) | 6;
VICVectAddr0=(unsigned int)uart0_isr;
VICIntEnable=(1<<6);
}

void en_uart0_interrupt(void){
U0IER = 1;
}
