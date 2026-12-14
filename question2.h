// Ana Carolina Uehara and Arthur Pinheiro 

#ifndef QUESTION2_H
#define QUESTION2_H

#include <sys/types.h>  // pid_t, ssize_t
#include <sys/wait.h>   // wait
#include "question1.h"  // message_terminal
#include "question3.h"  // exit_shell
#include "question4.h" // message_terminal_status
#include "question5.h" // get_start_time, get_end_time
#include "question6.h" // split_command

#define PROMPT "enseash % "
#define MAX_COMMAND_SIZE 128

int read_command(char *command);
int execute_command(char *command);
void run_shell(void);

#endif
