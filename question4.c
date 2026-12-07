// Ana Carolina Uehara and Arthur Pinheiro 

#include "question4.h"
#include "question1.h"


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


