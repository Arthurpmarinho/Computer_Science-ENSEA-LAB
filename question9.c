// Ana Carolina Uehara and Arthur Pinheiro
#include <string.h>
#include <sys/wait.h>

#include "question2.h"
#include "question9.h"

#define MAX_JOBS 16

struct job {
    pid_t pid;
    long start_time;
    char command[MAX_COMMAND_SIZE];
};

static struct job jobs[MAX_JOBS];

int is_background_command(char *argv[]) {
    for (int i = 0; argv[i] != NULL; i++) {
        if (strncmp(argv[i], "&", 2) == 0) {
            argv[i] = NULL;
            return 1;
        }
    }
    return 0;
}

static void message_terminal_number(int value) {
    char number[NUMBER_BUFFER_SIZE];

    number_to_text(value, number);
    message_terminal(number);
}

static void message_terminal_job(int job_number) {
    message_terminal("[");
    message_terminal_number(job_number);
    message_terminal("]");
}

static int count_jobs(void) {
    int count = 0;

    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid != 0) {
            count++;
        }
    }
    return count;
}

void add_job(pid_t pid, char *command) {
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid == 0) {
            jobs[i].pid = pid;
            jobs[i].start_time = get_start_time();
            strncpy(jobs[i].command, command, MAX_COMMAND_SIZE);

            message_terminal_job(i + 1);
            message_terminal(" ");
            message_terminal_number(pid);
            message_terminal("\n");
            return;
        }
    }
}

int check_jobs(int *status, long *elapsed_time) {
    int ended = 0;

    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid != 0 && wait4(jobs[i].pid, status, WNOHANG, NULL) > 0) {
            *elapsed_time = get_end_time() - jobs[i].start_time;

            message_terminal_job(i + 1);
            message_terminal("+ Ended: ");
            message_terminal(jobs[i].command);
            message_terminal("\n");

            jobs[i].pid = 0;
            ended = 1;
        }
    }
    return ended;
}

void message_terminal_job_prompt(int ran, int ended, int status, long elapsed_time) {
    int running = count_jobs();

    if (running > 0 && ended == 0) {
        message_terminal("enseash [");
        message_terminal_number(running);
        message_terminal("&] % ");
    } else if (ran || ended) {
        message_terminal_status(status, elapsed_time);
    } else {
        message_terminal(PROMPT);
    }
}
