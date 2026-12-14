// Ana Carolina Uehara and Arthur Pinheiro
#include "question1.h"
#include <fcntl.h>      // open
#include <stdio.h>      // perror
#include <stdlib.h>     // exit
#include <string.h>     // strncmp
#include <unistd.h>     // dup2, close


#define FILE_MODE 0644
#define OUTPUT_FLAGS (O_WRONLY | O_CREAT | O_TRUNC)
#define INPUT_FLAGS  O_RDONLY

void open_file(char *file, int flags, int target) {
    int fd = open(file, flags, FILE_MODE);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }
    dup2(fd, target);
    close(fd);
}


void redirect(char *argv[]) {
    for (int i = 0; argv[i] != NULL; i++) {
        if (strncmp(argv[i], ">", 2) == 0) {
            open_file(argv[i + 1], OUTPUT_FLAGS, STDOUT_FILENO);
            argv[i] = NULL;
            return;
        }
        else if (strncmp(argv[i], "<", 2) == 0) {
            open_file(argv[i + 1], INPUT_FLAGS, STDIN_FILENO);
            argv[i] = NULL;
            return;
        }
    }
}





