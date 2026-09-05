#include "headers/kernel.h"
#include "headers/diskDriver.h"
#include "headers/fileSystem.h"
#include "headers/fat16.h"
extern unsigned char inb(unsigned short port);
extern void outb(unsigned short port, unsigned char value);
unsigned char directory_buffer[512] __attribute__((aligned(4096)));
unsigned char bitmap_buffer[512] __attribute__((aligned(4096)));
char output_buffer[512] __attribute__((aligned(4096)));
char nowDirectory[512] = "FS-DOS:/>";
struct FS_Entry *files = (struct FS_Entry *)directory_buffer;
const int root = 40;
int selected_directory_LBA = root;
int LBA_index;
void bitMap(int need_sectors) {
    int count_zero = 0;
    int start_sector = -1;
    for (int sector = 48; sector < 4096; sector++) {
        int bit_index = sector / 8;
        int bite_index = sector % 8;
        if ((bitmap_buffer[bit_index] & (1 << bite_index)) == 0) {
            if (count_zero == 0) {
                start_sector = sector;
            }
            count_zero++;
        }
        else {
            start_sector = -1;
            count_zero = 0;
        }
        if (count_zero == need_sectors) {
            LBA_index = start_sector;
            for (int i = 0; i < need_sectors; i++) {
                int result_sector = start_sector + i;
                bitmap_buffer[result_sector / 8] |= (1 << (result_sector % 8));

            }
            return;
        }
    }
}


void initFileSystem() {
    readSector(root, directory_buffer);
    readSector(1001, bitmap_buffer);
}
void writeFileOrDirectory(int LBA,unsigned char buffer[]) {
    writeSector(LBA, buffer);
}

void createFile(char name[],char ext[]) {
    for (int bit = 0; bit < 8; bit++) {
        if (files[bit].flags == 0) {
            copy(name, files[bit].name, sizeof(files[bit].name));
            copy(ext, files[bit].ext, sizeof(files[bit].ext));
            files[bit].flags = 1;
            files[bit].right = 2;
            files[bit].size = 0;
            files[bit].start_lba = 0;
            writeFileOrDirectory(selected_directory_LBA, directory_buffer);
            writeFileOrDirectory(1001, bitmap_buffer);
            break;
        }
    }
}

void editFile(char name[],char ext[]) {
    for (int bit = 0; bit < 8; bit++) {
        if (my_strcmp(name, files[bit].name) == 0 && my_strcmp(ext, files[bit].ext) == 0) {
            if (files[bit].flags == 1) {
                char text_buffer[2048];
                int len = 0;
                print("Enter text for file");
                readLine(text_buffer, sizeof(text_buffer));
                for (; text_buffer[len] != '\0'; len++){};
                int need_sectors = (len + 511) / 512;
                if (files[bit].start_lba > 0) {
                    int old_saectors = (files[bit].size + 511) / 512;
                    for (int i = 0; i < old_saectors;i++) {
                        int sector = files[bit].start_lba + i;
                        int byte_Index = sector / 8;
                        int bit_Index = sector % 8;
                        bitmap_buffer[byte_Index] &= ~(1 << bit_Index);
                    }
                }
                bitMap(need_sectors);
                files[bit].start_lba = LBA_index;
                files[bit].size = len;
                for (int i = 0; i < need_sectors;i++) {
                    writeFileOrDirectory(files[bit].start_lba + i, (unsigned char*)text_buffer + (i * 512));
                }
                writeFileOrDirectory(selected_directory_LBA,directory_buffer);
            }
        }
    }
}
void readFile(char name[],char ext[]) {
    if (my_strcmp(nowDirectory, "FS-DOS:/usb>") == 0) {
        FATread(name, ext, output_buffer);
        print(output_buffer);
        print("\n");
        return;
    }
    for (int bit = 0; bit < 8; bit++) {
        if (my_strcmp(name, files[bit].name) == 0 && my_strcmp(ext, files[bit].ext) == 0) {
            if (files[bit].flags == 1) {
                char text_buffer[2048];
                int sectors_to_read = (files[bit].size + 511) / 512;
                for (int i = 0; i < sectors_to_read; i++) {
                    readSector(files[bit].start_lba + i, (unsigned char*)text_buffer + (i * 512));
                }
                text_buffer[files[bit].size] = '\0';
                print(text_buffer);
                print("\n");
                break;
            }
        }
    }
}
void deleteFile(char name[],char ext[]) {
    for (int bit = 0; bit < 8; bit++) {
        if (my_strcmp(name, files[bit].name) == 0 && my_strcmp(ext, files[bit].ext) == 0) {
            if (files[bit].flags == 1) {
                if (files[bit].start_lba > 0) {
                    int old_saectors = (files[bit].size + 511) / 512;
                    for (int i = 0; i < old_saectors;i++) {
                        int sector = files[bit].start_lba + i;
                        int byte_Index = sector / 8;
                        int bit_Index = sector % 8;
                        bitmap_buffer[byte_Index] &= ~(1 << bit_Index);
                    }
                    files[bit].flags = 0;
                }
                writeFileOrDirectory(selected_directory_LBA, directory_buffer);
                writeFileOrDirectory(1001, bitmap_buffer);
                break;
            }
        }
    }
}

void createDirectory(char name[]) {
    for (int bit = 0; bit < 8; bit++) {
        if (files[bit].flags == 0) {
            copy(name, files[bit].name, sizeof(files[bit].name));
            files[bit].flags = 2;
            files[bit].size =  0;
            files[bit].start_lba = 0;
            writeFileOrDirectory(selected_directory_LBA, directory_buffer);
            writeFileOrDirectory(1001, bitmap_buffer);
            break;
        }
    }
}

void deleteDirectory(char name[]) {
    for (int bit = 0; bit < 8; bit++) {
        if (my_strcmp(name, files[bit].name) == 0) {
            if (files[bit].flags == 2) {
                if (my_strcmp(nowDirectory,"FS-DOS:/>") != 0) {
                    files[bit].flags = 0;
                    if (files[bit].start_lba > 0) {
                        int old_sectors = (files[bit].size + 511) / 512;
                        for (int i = 0; i < old_sectors; i++) {
                            int sector = files[bit].start_lba + i;
                            int byte_Index = sector / 8;
                            int bit_Index = sector % 8;
                            bitmap_buffer[byte_Index] &= ~(1 << bit_Index);
                        }
                        files[bit].flags = 0;
                    }
                    writeFileOrDirectory(selected_directory_LBA, directory_buffer);
                    writeFileOrDirectory(1001, bitmap_buffer);
                    return;
                }
                else {
                    print("no");
                    return;
                }
            }
        }
    }
}

void changeDirectory(char name[]) {
    if (my_strcmp(name, "usb") == 0) {
        copy("FS-DOS:/usb>", nowDirectory, sizeof(nowDirectory));
        return;
    }
    for (int bit = 0; bit < 8; bit++) {
        if (my_strcmp(name, files[bit].name) == 0) {
            if (files[bit].flags == 2) {
                int LBA = files[bit].start_lba;
                readSector(LBA, directory_buffer);
                selected_directory_LBA = LBA;
                copy("FS-DOS:/d>", nowDirectory,sizeof(nowDirectory));
                return;
            }
        }
    }
}
void exitDirectory() {
    readSector(root, directory_buffer);
    selected_directory_LBA = root;
    copy("FS-DOS:/>", nowDirectory, sizeof(nowDirectory));
}

void showDirectoriesAndFiles() {
    for (int i = 0; i < 8; i++) {
        if (files[i].flags == 1) {
            print(files[i].name);
            print(".");
            print(files[i].ext);
            print("\n");
        }
        else if (files[i].flags == 2) {
            print(files[i].name);
            print("\n");
        }
    }
    if (my_strcmp(nowDirectory, "FS-DOS:/>") == 0) {
        print("usb (Flash Drive)\n");
    }
}
