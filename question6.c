// Ana Carolina and Arthur 

#include "question6.h"

void split_command(char *command, char **argv) {
    int count = 0;
    int in_word = 0; 

    for(int i = 0; command[i] != '\0'; i++) {
        if (command[i] == ' ') {
            command[i] = '\0';
            in_word = 0;
        } else if (in_word == 0 && count < MAX_ARGS - 1) {
            argv[count] = &command[i];
            count++;
            in_word = 1;
        }
    }
    argv[count] = NULL;
}