#include <stdlib.h>
#include <stdio.h>    // perror
#include <unistd.h>

#define MESSAGE "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\nenseash % \n"

int main(void) {
    if (write(STDOUT_FILENO, MESSAGE, sizeof(MESSAGE)-1) == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }
    return EXIT_SUCCESS;
}