#include "headers/diskDriver.h"
extern unsigned char inb(unsigned short port);
extern void outb(unsigned short port, unsigned char value);
extern unsigned short inw(unsigned short port);
extern void outw(unsigned short port, unsigned short value);

void writeSector(int lba,unsigned char buffer[]) {
    outb(0x1F2,1);
    outb(0x1F3,lba);
    outb(0x1F4,lba >> 8);
    outb(0x1F5,lba >> 16);
    outb(0x1F6,lba >> 24 | 0xE0);
    outb(0x1F7,0x30);
    while (inb(0x1F7) & 0x80);
    while ((inb(0x1F7) & 0x08) == 0);
    unsigned short *buf16 = (unsigned short *)buffer; // Шагаем по 2 байта сразу!
    for (int i = 0; i < 256; i++) {
        outw(0x1F0, buf16[i]);
    }


    while (inb(0x1F7) & 0x80);
}
void readSector(int lba,unsigned char buffer[]) {
    while (inb(0x1F7) & 0x80);
    outb(0x1F2,1);
    outb(0x1F3,lba);
    outb(0x1F4,lba >> 8);
    outb(0x1F5,lba >> 16);
    outb(0x1F6,lba >> 24 | 0xE0);
    outb(0x1F7,0x20);
    while (inb(0x1F7) & 0x80);
    while ((inb(0x1F7) & 0x08) == 0);
    unsigned short *buf16 = (unsigned short *)buffer;
    for (int i = 0; i < 256; i++) {
        buf16[i] = inw(0x1F0);
    }

}
