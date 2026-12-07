#include <stdlib.h>   // EXIT
#include <stdio.h>    // perror
#include <unistd.h>   // STDOUT_FILENO
#include <string.h>
#include "question2.h"

int read_command(char *command) {
    ssize_t length = read(STDIN_FILENO, command, MAX_COMMAND_SIZE-1);
    if (length == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    if (length == 0) {
        return 0;
    }
    if (command[length - 1] == '\n') {
        length--;
    }
    command[length] = '\0';
    return 1;
}