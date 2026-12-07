// Ana Carolina Uehara and Arthur Pinheiro 

#ifndef QUESTION2_H
#define QUESTION2_H

#include <sys/types.h>  // pid_t, ssize_t
#include <sys/wait.h>   // wait
#include "question1.h"  // message_terminal
#include "question3.h"  // exit_shell

#define PROMPT "enseash % "
#define MAX_COMMAND_SIZE 128

int read_command(char *command);
void execute_command(char *command);
void run_shell(void);

#endif
