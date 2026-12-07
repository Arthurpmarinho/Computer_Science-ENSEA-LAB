// Ana Carolina Uehara and Arthur Pinheiro 

#include "question1.h"

void message_terminal(char *message) {
    if (write(STDOUT_FILENO, message, strlen(message)) == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }
}

void message_terminal_welcome(void) {
    message_terminal(MESSAGE);
}
