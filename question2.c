// Ana Carolina Uehara and Arthur Pinheiro 

#include <stdlib.h>   // EXIT
#include <stdio.h>    // perror
#include <unistd.h>   // STDOUT_FILENO
#include <string.h>
#include "question2.h"
#include "question3.h"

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

void execute_command(char *command) {
    pid_t pid;

    pid = fork(); // new fork 

    if (pid == -1) { // -1 error
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // 0 no error
        execlp(command, command, (char *)NULL); // ”ls”, ”ls”
        perror(command);
        exit(EXIT_FAILURE);
    }
    wait(NULL);
}

void run_shell(void) {
    char command[MAX_COMMAND_SIZE];
    message_terminal(PROMPT);
    while (read_command(command)){
        if (strncmp(command, "exit", MAX_COMMAND_SIZE) == 0) {
            exit_shell();
        }
        if (command[0] != '\0') {
            execute_command(command);
        }
        message_terminal(PROMPT);
    }

    // If read_command returns 0, it means Ctrl+D was received
    message_terminal("\n");
    exit_shell();
}