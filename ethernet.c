extern unsigned int inb(unsigned short port);
extern unsigned int bar0;
struct  ethernet_header {
    unsigned char from_mac[6];
    unsigned char to_mac[6];
    unsigned short type;
} __attribute__((packed));

unsigned char main_mac[6] = {0x00,0x00,0x00,0x00,0x00,0x00};

int checkMac(unsigned char mac[]) {
    for (int i = 0; i < 6; i++) {
        if (main_mac[i] != mac[i] && mac[i] != 0xFF) {
            return 0;
        }
    }
    return 1;
}
void read_hardware_mac() {
    for (int i = 0; i < 6; i++) {
        main_mac[i] = inb(bar0 + i);
    }
}