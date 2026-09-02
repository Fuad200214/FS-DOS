#include "headers/kernel.h"
#include "headers/internet.h"
extern void clear_screen();
extern char nowDirectory[250];
extern unsigned char inb(unsigned short port);
extern void outb(unsigned short port, unsigned char data);
extern void draw_boot_logo();
void __main() {}
int cursor_x = 0;
int cursor_y = 0;
void update_cursor(int x, int y) {
    unsigned short position = (y * 80) + x;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(position & 0xFF));

    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((position >> 8) & 0xFF));
}
void copy(char FromStr[], char ToStr[], int max) {
    int eos = 0;
    for (int i = 0; i < max; i++) {
        if (eos == 0) {
            ToStr[i] = FromStr[i];
            if (FromStr[i] == '\0') {
                eos = 1;
            }
        } else {
            ToStr[i] = '\0';
        }
    }
}

int main() {
    print("Welcome in FS - DOS 0.6\n");
    interpretator();
    return 0;
}


int my_strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

void print_char(unsigned char c) {
    unsigned short* video_memory = (unsigned short*)0xB8000;

    if (c == '\n') {
        cursor_y++;
        cursor_x = 0;
    } else {
        int index = cursor_y * 80 + cursor_x;
        video_memory[index] = 0x0F00 | (unsigned char)c;
        cursor_x++;
    }

    if (cursor_x >= 80) {
        cursor_x = 0;
        cursor_y++;
    }
    if (cursor_y >= 25) {
        cursor_y = 0;
        clear();
    }
    update_cursor(cursor_x, cursor_y);
}

void print(const char* comand) {
    for (int i = 0; comand[i] != '\0'; i++) {
        print_char(comand[i]);
    }
}

void readLine(char* command, int max_len){
    int count = 0;
    const char letter[] = {
        0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
      '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
        0,  'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',  0,
       '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',   0,  '*',  0,
       ' '  // Скан-код 0x39 (57) — это ПРОБЕЛ!
    };
    int letter_size = sizeof(letter);
    while (1) {
        int status = inb(0x64);
        if ((status & 1) == 0) {
            continue;
        }
        unsigned char scancode = inb(0x60);
        if (scancode & 0x80) {
            continue;
        }
        if (scancode >= letter_size) {
            continue;
        }
        char ascii = letter[scancode];
        if (ascii == 0) {
            continue;
        }
        if (ascii == '\n') {
            command[count] = '\0';
            print_char('\n');
            break;
        }
        else if (ascii == '\b') {
            if (count > 0) {
                count--;
                if (cursor_x > 0) {
                    cursor_x--;
                    unsigned short* video_memory = (unsigned short*)0xB8000;
                    int index = cursor_y * 80 + cursor_x;
                    video_memory[index] = 0x0000 | ' ';
                    update_cursor(cursor_x, cursor_y);
                }
            }
        }
        else {
            if (count < max_len) {
                command[count] = ascii;
                count++;
                print_char(ascii);
            }
        }
    }
}

void clear() {
    clear_screen();
    cursor_x = 0;
    cursor_y = 0;
}

