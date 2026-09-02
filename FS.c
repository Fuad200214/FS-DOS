#include "headers/kernel.h"
#include "headers/diskDriver.h"
#include "headers/fileSystem.h"
extern struct FS_Entry *files;
struct Header {
    char magic_number[4];
    unsigned int stecks_size;
}__attribute__((packed));
unsigned char text_buffer[65536] __attribute__((aligned(4096)));
struct Header* exe_header = (struct Header*)text_buffer;
void memory_copy(unsigned char* from, unsigned char* to, int bytes) {
    for (int i = 0;i < bytes;i++) {
        to[i] = from[i];
    }
}
void validFile(int size) {
    if (exe_header->magic_number[0] == 'F' && exe_header->magic_number[1] == 'S' && exe_header->magic_number[2] == 'D' && exe_header->magic_number[3] == 'S') {
        print("Executable format verified.\n");
        memory_copy(text_buffer + 8, (unsigned char*) 0x02000000 , size - 8);
        unsigned char* program_end = (unsigned char*)0x02000000 + (size - 8);
        for (int i = 0; i < 512; i++) {
            program_end[i] = 0x00;
        }
        void (*launch_program)();
        launch_program = (void (*)())0x02000000;
        launch_program();

    }
    else {
        print("Executable format is not valid.\n");
    }
}
void run (char name[], char ext[]) {
    for (int bit = 0; bit < 8; bit++) {
        if (my_strcmp(name, files[bit].name) == 0 && my_strcmp(ext, files[bit].ext) == 0) {
            if (files[bit].flags == 1) {
                if (files[bit].size > 65536) {
                    print("File size is too big.\n");
                    return;
                }
                int sectors_to_read = (files[bit].size + 511) / 512;
                for (int i = 0; i < sectors_to_read; i++) {
                    readSector(files[bit].start_lba + i, (unsigned char*)text_buffer + (i * 512));
                }
                validFile(files[bit].size);
                return;
            }
        }
    }
}