// Ana Carolina Uehara and Arthur Pinheiro

#include "question8.h"
#include "question7.h"  // redirect

char *find_pipe(char *command) {
    for (int i = 0; command[i] != '\0'; i++) {
        if (command[i] == '|') {
            command[i] = '\0';
            return &command[i+1];
        }
    }
    return NULL;
}

static void exec_command(char *command) {
    char *argv[MAX_ARGS];

    split_command(command, argv);
    redirect(argv);  
    execvp(argv[0], argv);
    perror(argv[0]);
    exit(EXIT_FAILURE);
}

int execute_pipe(char *left, char *right) {
    int pipefd[2];
    int status;
    pid_t pid_left, pid_right;

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_left = fork();
    if(pid_left == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid_left == 0) {
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]);
        close(pipefd[1]);
        exec_command(left);
    }

    pid_right = fork();
    if (pid_right == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid_right == 0) {
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        close(pipefd[1]);
        exec_command(right);
    }

    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(pid_left, NULL, 0);
    waitpid(pid_right, &status, 0);
    return status;
}