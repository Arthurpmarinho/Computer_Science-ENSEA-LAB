#include <stdlib.h>   // EXIT
#include <stdio.h>    // perror
#include <unistd.h>   // STDOUT_FILENO
#include <string.h>

#define MESSAGE "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\nenseash % \n"

int main(void) {
    if (write(STDOUT_FILENO, MESSAGE, strlen(MESSAGE)) == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }
    return EXIT_SUCCESS;
}