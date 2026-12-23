
#include <LPC21xx.H>
#include <stdio.h>
#include <string.h>
#include "header.h"

#define led1 (1<<17)
#define Buz (1<<21)

int main()
{
unsigned char rfids[3][20] =
{
"4900C8FDDCA0",
"4900C90233B1",
"4900C8E53F5B"
};

char names[3][20] =
{
"vector",
"india",
"santhosh"
};

char time[30];
char str[256];
char id[13];

int i;
int flag2;

int count[3] = {0, 0, 0};

IODIR0 |= led1 | Buz;

IOSET0 = led1;
IOCLR0 = Buz;

uart0_init(9600);
i2c_init();

set_rtc();

config_vic_for_uart0();
en_uart0_interrupt();

delay_msec(100);


while(1)
{
if(flag == 1)
{
// Copy RFID ID

for(i = 0; i < 12; i++)
{
id[i] = card[i];
}

id[12] = '\0';

flag = 0;

// Check RFID ID

flag2 = 0;

for(i = 0; i < 3; i++)
{
if(strcmp(rfids[i], id) == 0)
{
flag2 = 1;
break;
}
}

// Read RTC

print_rtc(time);

// Send RFID ID and time

sprintf(str, "%s %s\r\n", id, time);

uart0_tx_string(str);

// Registered RFID

if(flag2 == 1)
{
if(count[i] % 2 == 0)
{
sprintf(str,
        "Received RFID Data: %s %s\r\n"
        "Employee Name: %s\r\n"
        "%s IN TIME %s\r\n"
        "#END\r\n",
        id, time,
        names[i],
        names[i], time);
}
else
{
sprintf(str,
        "Received RFID Data: %s %s\r\n"
        "Employee Name: %s\r\n"
        "%s OUT TIME %s\r\n"
        "#END\r\n",
        id, time,
        names[i],
        names[i], time);
}

uart0_tx_string(str);

count[i]++;

IOSET0 = led1;
IOCLR0 = Buz;
}

// Unregistered RFID

else
{
sprintf(str,
    "RFID ID Not Found: %s\r\n"
    "#END\r\n",
    id);

uart0_tx_string(str);

IOCLR0 = led1;
IOSET0 = Buz;

delay_msec(200);

IOCLR0 = Buz;
IOSET0 = led1;
}
flag2 = 0;
}
}
}
