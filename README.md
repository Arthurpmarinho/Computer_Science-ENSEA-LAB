# enseash - ENSEA Tiny Shell

A small Unix shell written in C for the *System Programming* lab at ENSEA.
Authors: Ana Carolina Uehara and Arthur Pinheiro.

## Build and run

```bash
gcc -Wall -Wextra main.c question1.c question2.c question3.c question4.c question5.c question6.c question7.c question8.c question9.c -o enseash
./enseash
```


## Repository organization

The code is split by lab question. Each `questionN.c` has its own header
`questionN.h`, and `main.c` only prints the welcome message and starts the shell.
Each question builds on the previous ones and was committed separately.

| Question | Files | Content |
|---|---|---|
| 1 | `question1.c/.h` | Writing messages to the screen |
| 2 | `question2.c/.h` | The shell loop: read, run, wait |
| 3 | `question3.c/.h` | Quitting the shell |
| 4 | `question4.c/.h` | Exit code / signal in the prompt |
| 5 | `question5.c/.h` | Execution time |
| 6 | `question6.c/.h` | Commands with arguments |
| 7 | `question7.c/.h` | Redirections `<` and `>` |
| 8 | `question8.c/.h` | Pipe `\|` |
| 9 | `question9.c/.h` | Background execution with `&` |

## How it works

The shell is a loop in `run_shell`. Each turn does the following:

1. Print the prompt and read a line with `read`. `exit` or Ctrl+D quits the shell.
2. Start the clock, run the line with `execute_command`, stop the clock.
3. Print the new prompt with the result: `[exit:N|Tms]` if the command ended
   normally, or `[sign:N|Tms]` if it was killed by a signal.

`execute_command` runs the line in one of two ways:

- **Simple command** (`hostname -i`, `ls > list.txt`): `fork` creates a child
  process. The child cuts the line into words (`split_command`), handles `<`
  and `>` (`redirect`), and replaces itself by the program with `execvp`.
  The parent waits with `waitpid`, and the returned status gives the exit
  code or the signal.
- **Pipe** (`ls | wc -l`): the line is split at the `|`, and the shell creates
  a `pipe` and two children, one for each command. The stdout of the first
  child and the stdin of the second child are connected to the pipe.
  The parent closes the pipe and waits for both children.

Redirections and pipes both use `dup2` before `execvp`. The file descriptors
are kept by `execvp`, so the programs read and write the file or the pipe
without knowing it.

**Background commands** (`sleep 10 &`): a simple command that ends with `&` is
started like any other, but the parent does not wait for it. It stores the
process in a table of jobs (pid, start time, command line) and prints
`[1] 3656`. While jobs are running, the prompt shows how many: `enseash [1&] %`.
After each line, `check_jobs` asks `wait4` with `WNOHANG` (a wait that does not
block) whether a job has finished. If so, it prints `[1]+ Ended: sleep 10 &`
and the prompt shows its status and its real running time.
Finished jobs are therefore reported after the next line is entered.
`&` is only handled for simple commands, not for pipes.

## Functions

| Function | File | What it does |
|---|---|---|
| `main` | `main.c` | Prints the welcome message and starts the shell |
| `message_terminal` | `question1.c` | Writes a string to the screen with `write` |
| `message_terminal_welcome` | `question1.c` | Prints the welcome message |
| `read_command` | `question2.c` | Reads a line from the keyboard; returns 0 on Ctrl+D |
| `execute_command` | `question2.c` | Runs a line (simple command or pipe) and returns its status |
| `run_shell` | `question2.c` | Main loop: prompt, read, run, show the result |
| `exit_shell` | `question3.c` | Prints `Bye bye...` and quits |
| `number_to_text` | `question4.c` | Converts a number to a string (no `printf`) |
| `message_terminal_status` | `question4.c` | Prints the prompt with the exit code or signal and the time |
| `get_start_time` | `question5.c` | Returns the current time in milliseconds (`clock_gettime`) |
| `get_end_time` | `question5.c` | Same, used after the command to get the duration |
| `split_command` | `question6.c` | Cuts a line into words and builds the `argv` array |
| `open_file` | `question7.c` | Opens a file and connects it to stdin or stdout with `dup2` |
| `redirect` | `question7.c` | Finds `<` or `>` in `argv` and applies the redirection |
| `find_pipe` | `question8.c` | Splits the line at `\|` and returns the right command |
| `execute_pipe` | `question8.c` | Creates the pipe and the two children, then waits for them |
| `exec_command` | `question8.c` | Runs one side of the pipe (internal helper) |
| `is_background_command` | `question9.c` | Looks for `&` in `argv`, removes it and returns 1 if found |
| `add_job` | `question9.c` | Stores a background process in the job table and prints `[n] pid` |
| `check_jobs` | `question9.c` | Uses `wait4` with `WNOHANG` to find finished jobs and print `Ended` |
| `message_terminal_job_prompt` | `question9.c` | Chooses the prompt: `[n&]`, with the status, or the plain one |
