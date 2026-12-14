// Ana Carolina Uehara and Arthur Pinheiro
#ifndef QUESTION7_H
#define QUESTION7_H
#include "question1.h"
#include <fcntl.h>      // open
#include <stdio.h>      // perror
#include <stdlib.h>     // exit
#include <string.h>     // strncmp
#include <unistd.h>     // dup2, close

void open_file(char *file, int flags, int target); 
void redirect(char *argv[]);


#endif
