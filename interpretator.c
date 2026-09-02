#include "headers/kernel.h"
#include "headers/fileSystem.h"
#include "headers/ahci.h"
extern char nowDirectory[250];
void dos() {
    print("\nFS-DOS 0.0.1\n");
}

void help() {
    print("List the comands:\n");
    print("dos        - Displaying the FS-DOS version\n");
    print("help       - вывод доступных команд\n");
    print("corp       - Displaying company, created FS-DOS\n");
    print("dev        - Displaying a name developer\n");
    print("echo       - Displaying messege\n");
    print("clear      - Clear a screen\n");
    print("list       - List the files and directores\n");
    print("createdir  - Create directory\n");
    print("createfile - Create file\n");
    print("removefile - Delete file\n");
    print("removedir  - Delete directory\n");
    print("cd         - Change diretory\n");
    print("edit       - Edit file\n");
    print("esc        - Escape from directory\n");
    print("read       - Read file\n");
    print("run        - Run a exetuble file(*.fs)\n");
    print("shutdown         - Shutdown a computer\n");
    print("reload     - Reload a computer\n");
}


void corp() {
    print("Filesoft\n");
}

void dev() {
    print("Tagiev Fuad\n");
}

void echo(char mess[]) {
    if (mess[0] != '\0') {
        print(mess);
    }
    print("\n");
}

void clear_cmd() {
    clear();
}
int findDot(char cmd_arg[],char name[],char ext[]) {
    int name_index = 0;
    int ext_index = 0;
    int found_dot = 0;
    for (int idx = 0; cmd_arg[idx] != '\0'; idx++) {
        if (cmd_arg[idx] == '.') {
            found_dot = 1;
            continue;
        }
        if (found_dot == 0) {
            if (name_index < 20) {
                name[name_index] = cmd_arg[idx];
                name_index++;
            }
        }
        else {
            if (ext_index < 6) {
                ext[ext_index] = cmd_arg[idx];
                ext_index++;
            }
        }
    }
    name[name_index] = '\0';
    ext[ext_index] = '\0';
    return found_dot;
}
void interpretator() {
        char comand[128];
        const char *comands[] = {"dos", "help", "corp", "dev", "echo", "clear", "list", "createdir", "createfile", "removefile","removedir", "cd","edit","esc","read", "run","shutdown","reload"};

        char cmd_name[30];
        char cmd_arg[98];


        initFileSystem();

        while (1) {
            int found = 0;
            cmd_name[0] = '\0';
            cmd_arg[0] = '\0';
            comand[0] = '\0';
            print(nowDirectory);
            readLine(comand, sizeof(comand));

            int name_idx = 0;
            int arg_idx = 0;
            int found_space = 0;

            for (int idx = 0; comand[idx] != '\0'; idx++) {
                if (comand[idx] == ' ' && found_space == 0) {
                    while (comand[idx] == ' ') {
                        idx++;
                    }
                    if (name_idx > 0) {
                        found_space = 1;
                    }
                    idx--;
                    continue;
                }

                if (found_space == 0) {
                    if (name_idx < 29) {
                        cmd_name[name_idx] = comand[idx];
                        name_idx++;
                    }
                } else {
                    if (arg_idx < 97) {
                        cmd_arg[arg_idx] = comand[idx];
                        arg_idx++;
                    }
                }
            }
            cmd_name[name_idx] = '\0';
            cmd_arg[arg_idx] = '\0';
            if (cmd_name[0] == '\0') {
                continue;
            }

            for (int i = 0; i <= 17; i++) {
                if (my_strcmp(cmd_name, comands[i]) == 0) {
                    if (i == 0) {
                        dos();
                        found = 1;
                    }
                    else if (i == 1) {
                        help();
                        found = 1;
                    }
                    else if (i == 2) {
                        corp();
                        found = 1;
                    }
                    else if (i == 3) {
                        dev();
                        found = 1;
                    }
                    else if (i == 4) {
                        echo(cmd_arg);
                        found = 1;
                    }
                    else if (i == 5) {
                        clear_cmd();
                        found = 1;
                    }
                    else if (i == 6) {
                        showDirectoriesAndFiles();
                        found = 1;
                    }
                    else if (i == 7) {
                        createDirectory(cmd_arg);
                        found = 1;
                    }
                    else if (i == 8) {
                        char name[21] = {0};
                        char ext[7] = {0};

                        findDot(cmd_arg,name,ext);
                        createFile(name,ext);
                        found = 1;
                    }
                    else if (i == 9) {
                        char name[21] = {0};
                        char ext[7] = {0};
                        findDot(cmd_arg,name,ext);
                        deleteFile(name,ext);
                        found = 1;
                    }
                    else if (i == 10) {
                        deleteDirectory(cmd_arg);
                        found = 1;
                    }
                    else if (i == 11) {
                        changeDirectory(cmd_arg);
                        found = 1;
                    }
                    else if (i == 12) {
                        char name[21] = {0};
                        char ext[7] = {0};
                        findDot(cmd_arg,name,ext);
                        editFile(name,ext);
                        found = 1;
                    }
                    else if (i == 13) {
                        exitDirectory();
                        found = 1;
                    }
                    else if (i == 14) {
                        char name[21] = {0};
                        char ext[7] = {0};
                        findDot(cmd_arg,name,ext);
                        readFile(name,ext);
                        found = 1;
                    }
                    else if (i == 15) {
                        char name[21] = {0};
                        char ext[7] = {0};
                        findDot(cmd_arg,name,ext);

                        run(name,ext);
                        found = 1;
                    }
                    else if (i == 16) {
                        shutdown();
                        found = 1;
                    }
                    else if (i == 17) {
                        reload();
                        found = 1;
                    }
                }
            }

            if (found == 0) {
                print(cmd_name);
                print(" - unknown comand\n");
            }
        }
    }
