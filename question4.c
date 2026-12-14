// Ana Carolina Uehara and Arthur Pinheiro 

#include "question4.h"
#include "question1.h"

static void number_to_text(int value, char *text) {
    int size = 1;

    if (value >= 100) {
        size = 3;
    } else if (value >= 10) {
        size = 2;
    }
    text[size] = '\0';

    for (int i = size - 1; i >= 0; i--) {
        text[i] = '0' + value % 10;
        value /= 10;
    }
}

void message_terminal_status(int status) {
    char number[NUMBER_BUFFER_SIZE];

 
    if (WIFEXITED(status)) {
        number_to_text(WEXITSTATUS(status), number);
        message_terminal("enseash [exit:");
    } else if (WIFSIGNALED(status)) {
        number_to_text(WTERMSIG(status), number);
        message_terminal("enseash [sign:");
    }

    message_terminal(number);
    message_terminal("] % ");
}


