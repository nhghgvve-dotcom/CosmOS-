#include <stdint.h>
#define R(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define GPIO 0x3F200000u
#define UART 0x3F201000u
static void delay(volatile unsigned n){while(n--)__asm__ volatile("nop");}
static void uart_init(void){
 uint32_t f=R(GPIO+4); f&=~((7u<<12)|(7u<<15)); f|=(4u<<12)|(4u<<15); R(GPIO+4)=f;
 R(GPIO+0x94)=0; delay(150); R(GPIO+0x98)=(1u<<14)|(1u<<15); delay(150); R(GPIO+0x98)=0;
 R(UART+0x30)=0; R(UART+0x44)=0x7ff; R(UART+0x24)=1; R(UART+0x28)=40;
 R(UART+0x2c)=(3u<<5)|(1u<<4); R(UART+0x38)=0; R(UART+0x30)=(1u<<9)|(1u<<8)|1u;
}
static void putc_uart(char c){while(R(UART+0x18)&(1u<<5)){} R(UART)=c;}
static void puts_uart(const char*s){while(*s){if(*s=='\n')putc_uart('\r');putc_uart(*s++);}}
void kernel_main(void){
 uart_init();
 puts_uart("\n\nCosmOS ARM64 - Raspberry Pi 3 bring-up\n");
 puts_uart("Booted from microSD in AArch64 mode.\n");
 puts_uart("PL011 UART0 ready at 115200 baud.\n");
 puts_uart("Hardware bring-up milestone; graphical desktop port is next.\n");
 for(;;)__asm__ volatile("wfe");
}
