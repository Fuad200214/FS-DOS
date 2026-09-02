#include "headers/kernel.h"
#include "headers/diskDriver.h"
#include "headers/fat16.h"
struct FAT16_BPB {
    unsigned char skip[11];
    unsigned short bytes_per_sector;
    unsigned char sectors_per_cluster;
    unsigned short reserved_sectors;
    unsigned char fat_count;
    unsigned short root_entry_count;
    unsigned char skip2[2];
    unsigned short sectors_per_fat;
} __attribute__((packed));

struct FAT16_Dir {
    char name[8];
    char ext[3];
    unsigned char skip[15];
    unsigned short start_cluster;
    unsigned int file_size;
} __attribute__((packed));
unsigned char fat_buffer[512];
struct FAT16_BPB* bpb = (struct FAT16_BPB*)fat_buffer;
struct FAT16_Dir* fat_files = (struct FAT16_Dir*)fat_buffer;
void FATread(char name[], char ext[], char output_buffer[]) {
    readSector(0,fat_buffer);
    int sectors_per_cluster = bpb -> sectors_per_cluster;
    int root_LBA = bpb -> reserved_sectors + (bpb -> fat_count * bpb -> sectors_per_fat);
    int root_sector = (bpb -> root_entry_count * 32) / 512;
    int data_LBA = root_LBA + root_sector;

    for (int i = 0; i < root_sector; i++) {
        readSector(root_LBA + i, fat_buffer);
        for (int j = 0; j < 16; j++) {
            if (my_strcmp(name, fat_files[j].name) == 0 && my_strcmp(ext, fat_files[j].ext) == 0) {
                int claster = fat_files[j].start_cluster;
                int claster_LBA = data_LBA + ((claster - 2) * sectors_per_cluster);
                int offset = 0;

                for (int sector = 0; sector < sectors_per_cluster; sector++) {
                    readSector(claster_LBA + sector, (unsigned char*)output_buffer + offset);
                    offset += 512;
                }
            }
        }
    }
}

