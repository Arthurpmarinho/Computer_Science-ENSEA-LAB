// Ana Carolina Uehara and Arthur Pinheiro 

#include "question4.h"
#include "question1.h"
#include "question5.h"

void number_to_text(int value, char *text) {
    int size = 1;

    for (int temp = value; temp >= 10; temp /= 10) {
        size++;
    }

    text[size] = '\0';

    for (int i = size - 1; i >= 0; i--) {
        text[i] = '0' + value % 10;
        value /= 10;
    }
}

void message_terminal_status(int status, long elapsed_time) {
    char number[NUMBER_BUFFER_SIZE];
    char time[NUMBER_BUFFER_SIZE];

 
    if (WIFEXITED(status)) {
        number_to_text(WEXITSTATUS(status), number);
        message_terminal("enseash [exit:");
    } else if (WIFSIGNALED(status)) {
        number_to_text(WTERMSIG(status), number);
        message_terminal("enseash [sign:");
    }

    number_to_text(elapsed_time, time);

    message_terminal(number);
    message_terminal("|");
    message_terminal(time);
    message_terminal("ms] % ");
}


