// Ana Carolina Uehara and Arthur Pinheiro

#ifndef QUESTION8_H
#define QUESTION8_H

#include <stdio.h>      // perror
#include <stdlib.h>     // exit
#include <unistd.h>     // pipe, dup2, close, fork
#include <sys/wait.h>   // waitpid
#include "question6.h"  // split_command, MAX_ARGS

char *find_pipe(char *command);
int execute_pipe(char *left, char *right);

#endif