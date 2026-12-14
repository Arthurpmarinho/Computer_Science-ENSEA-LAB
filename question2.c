// Ana Carolina Uehara and Arthur Pinheiro 

#include <stdlib.h>   // EXIT
#include <stdio.h>    // perror
#include <unistd.h>   // STDOUT_FILENO
#include <string.h>
#include <sys/wait.h>   // WIFEXITED, WEXITSTATUS, WIFSIGNALED, WTERMSIG

#include "question2.h"
#include "question3.h"  // exit_shell
#include "question4.h" // message_terminal_status
#include "question5.h" // get_start_time, get_end_time
#include "question6.h" // split_command
#include "question7.h" // redirect
#include "question8.h" // find_pipe, execute_pipe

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

int execute_command(char *command) {
    pid_t pid;

    int status;
    int options = 0; // No options for now

    char *right = find_pipe(command);
    if (right != NULL) {                       // there is a '|' in the command
        return execute_pipe(command, right);
    }

    pid = fork(); // new fork 

    if (pid == -1) { // -1 error
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // 0 no error
        char *argv[MAX_ARGS];
        split_command(command, argv); 
        redirect(argv);
        if (argv[0] == NULL) {
            exit(EXIT_SUCCESS);
        }
        execvp(argv[0], argv);
        perror(argv[0]);
        exit(EXIT_FAILURE);
    }
    waitpid(pid, &status, options);
    return status;
}

void run_shell(void) {
    char command[MAX_COMMAND_SIZE];
    int status;

    message_terminal(PROMPT);
    
    while (read_command(command)){
        if (strncmp(command, "exit", MAX_COMMAND_SIZE) == 0) {
            exit_shell();
        }
        if (command[0] != '\0') {
            long start_time = get_start_time();
            status =execute_command(command);
            long end_time = get_end_time();
            long elapsed_time = end_time - start_time;
            message_terminal_status(status, elapsed_time);
        } else {
            message_terminal(PROMPT);
        }
        
    }

    // If read_command returns 0, it means Ctrl+D was received
    message_terminal("\n");
    exit_shell();
}