// Ana Carolina Uehara and Arthur Pinheiro 
#ifndef QUESTION4_H
#define QUESTION4_H
#include "question1.h"
#include <sys/wait.h>   // WIFEXITED, WEXITSTATUS, WIFSIGNALED, WTERMSIG


#define NUMBER_BUFFER_SIZE 12
void number_to_text(int value, char *text);
void message_terminal_status(int status, long int elapsed_time);

#endif