#include "headers/internet.h"
extern unsigned int bar0;
extern void outl(unsigned short port, unsigned int value);
extern void outb(unsigned short port, unsigned char value);
extern void outw(unsigned short port, unsigned short value);
extern unsigned int inb(unsigned short port);
unsigned char rx_buffer[8192 + 16] __attribute__ ((aligned (4)));

void init() {
    outb(bar0 + 0x52, 0x00);
    outb(bar0 + 0x37, 0x10);
    while (inb(bar0 + 0x37) & 0x10) {}
    outl(bar0 + 0x30, (unsigned int)rx_buffer);
    outw(bar0 + 0x3C, 0x0005);
    outb(bar0 + 0x37, 0x0C);
}