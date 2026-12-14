// Ana Carolina Uehara and Arthur Pinheiro
#ifndef QUESTION9_H
#define QUESTION9_H
#include <sys/types.h>
#include "question1.h"

int is_background_command(char *argv[]);
void add_job(pid_t pid, char *command);
int check_jobs(int *status, long *elapsed_time);
void message_terminal_job_prompt(int ran, int ended, int status, long elapsed_time);

#endif
