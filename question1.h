// Ana Carolina Uehara and Arthur Pinheiro 

#ifndef QUESTION1_H
#define QUESTION1_H

#include <stdlib.h>   // EXIT
#include <stdio.h>    // perror
#include <unistd.h>   // STDOUT_FILENO
#include <string.h>

#define MESSAGE "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit. \n"

void message_terminal(char *message);
void message_terminal_welcome(void);

#endif
