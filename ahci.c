extern void outb(unsigned short port, unsigned char value);
extern void outw(unsigned short port, unsigned short value);
#include "headers/ahci.h"
void shutdown() {
    outw(0x604, 0x2000);
};

void reload() {
    outb(0xCF9, 0x06);
}