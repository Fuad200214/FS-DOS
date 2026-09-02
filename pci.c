#include "headers/kernel.h"
#include "headers/internet.h"
extern void outl(unsigned short port, unsigned int value);
extern unsigned int inl(unsigned short port);
unsigned int bar0 = 0;
unsigned int bar00 = 0;
unsigned int vga_lfb_address = 0;
int find_card() {
    for (int bus = 0; bus < 256; bus++) {
        for (int device = 0; device < 32; device++) {
            for (int function = 0; function < 8; function++) {
                unsigned int address = 0x80000000 | (bus << 16) | (device << 11) | (function << 8);
                outl(0xCF8, address);
                unsigned int value = inl(0xCFC);
                if (value != 0xFFFFFFFF && value != 0x00000000) {
                    if ((value & 0xFFFF) == 0x10EC) {
                        unsigned int bar0_adress = address | 0x10;
                        outl(0xCF8, bar0_adress);
                        unsigned int bar0_raw = inl(0xCFC);
                        bar0 = bar0_raw & 0xFFFFFFFC;
                        return bar0;
                    }
                }
            }
        }
    }
    return 0;
}


int find_vga_card() {
    for (int bus = 0; bus < 256; bus++) {
        for (int device = 0; device < 32; device++) {
            for (int function = 0; function < 8; function++) {
                unsigned int address = 0x80000000 | (bus << 16) | (device << 11) | (function << 8);
                outl(0xCF8, address);
                unsigned int value = inl(0xCFC);
                if (value != 0xFFFFFFFF && value != 0x00000000) {
                    if ((value & 0xFFFF) == 0x1234) {
                        unsigned int bar00_address = address | 0x14;
                        outl(0xCF8, bar00_address);
                        unsigned int bar00_raw = inl(0xCFC);
                        vga_lfb_address = bar00_raw & 0xFFFFFFF0;
                        return vga_lfb_address;
                    }
                }
            }
        }
    }
    vga_lfb_address = 0xFD000000;
    return 0xFD000000;
}
