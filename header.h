#include <LPC21xx.H>
typedef unsigned int u32;
typedef unsigned char u8;
extern volatile u8 card[13];
extern volatile u8 flag;

void config_vic_for_uart0(void);
void en_uart0_interrupt(void);

extern volatile unsigned char uart0_rfid_buf[13];
extern volatile unsigned int uart0_rfid_ready;
extern volatile unsigned int uart0_rfid_overflow;
///////// RTC /////////

typedef struct RTC
{
    unsigned char sec;
    unsigned char min;
    unsigned char hr;
    unsigned char day;
    unsigned char date;
    unsigned char month;
    unsigned char year;
} RTC;

extern void set_rtc(void);
extern void read_rtc(void);
extern void print_rtc(u8 *rtc_str);
extern void print_RTC(u8 *ptr, u8 *rtc_str);

extern void delay_sec(unsigned int sec);
extern void delay_msec(unsigned int msec);
extern void delay_ms_can(unsigned int ms);
     
extern unsigned char uart0_rx(void);
extern void uart0_tx(unsigned char data);  
extern void uart0_init(unsigned int baud);
extern void uart0_tx_string(u8 *ptr) ;
extern void uart0_rx_string(u8 *p,u32 max_size);

///////// INTERRUPT /////////
extern void config_vic_for_uart0(void);
extern void en_uart0_interrupt(void);

/////////  I2C /////////
extern void i2c_init(void);
extern void i2c_write(u8 sa,u8 mr,u8 data);
extern u8 i2c_read(u8 sa,u8 mr);
