#include <stdlib.h>   // EXIT
#include <stdio.h>    // perror
#include <unistd.h>   // STDOUT_FILENO
#include <string.h>

#define MESSAGE "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\nenseash % \n"

static void message_terminal(char *message) {
    if (write(STDOUT_FILENO, message, strlen(message)) == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }
}

