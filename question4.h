// Ana Carolina Uehara and Arthur Pinheiro 
#ifndef QUESTION4_H
#define QUESTION4_H
#include "question1.h"
#include <sys/wait.h>   // WIFEXITED, WEXITSTATUS, WIFSIGNALED, WTERMSIG


#define NUMBER_BUFFER_SIZE 12

void message_terminal_status(int status);

#endif