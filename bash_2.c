/*
Lore(Alore) B-M
FALL 2026
CS 370, Instructor: Pallavi Deogade
Midterm Project: Bash 2
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "commands.h"

// uncomment to use
// #include "commands.h"
// #include <windows.h>

// #ifdef _WIN32
//     #include <direct.h>
//     #define getcwd _getcwd // Windows uses _getcwd
// #else
//     #include <unistd.h>    // Linux/macOS use getcwd
// #endif

#define MAX_COM 10
#define MAX_CHAR 100
#define SPLIT " \'\""

int launch(char **args) {
  pid_t pid;
  int status;
  pid = fork();

  if (pid == 0) {
    // Child process
    if (execvp(args[0], args) == -1) {
      perror("lsh");
    }
    exit(EXIT_FAILURE);
  } else if (pid < 0) {
    // Error forking
    perror("lsh");
  } else {
    // Parent process
    do {
      waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
  }

  return 1;
}

int execute(char** args) {
    if (args == NULL) {
        return 1;
    }
    for (int i = 0; i < numcomStr(); i++) {
        if (strcmp(args[0], comStr[i]) == 0) {
            return (*comFun[i])(args);
        }
    }
    return launch(args);
}

// splits the command into its seperate parts
// starting with max 10 commands per line
char** split(char* line) {
    int index = 0;
    char** args = malloc(MAX_COM * sizeof(char *));
    char* temp;
    // maybe change to strstep
    temp = strtok(line, SPLIT);
    while (temp != NULL) {
        args[index] = temp;
        // printf("%s\n", args[index]);
        temp = strtok(NULL, SPLIT);
        index++;
    }
    args[index] = NULL;
    return args;
}

// gets command from user 
// starts with small amount of memory but realocates as needed
#define BUFSIZE 1024
char* getCommand() {
    int bufsize = BUFSIZE;
    int index = 0;
    char *line = malloc(sizeof(char) * bufsize);
    int c;

    // will continue looping indefinetly until error or return
    while (1) {
        // Read one character at a time from terminal
        c = getchar();

        // when hitting EOF put a null character at end of line and return.
        if (c == EOF || c == '\n') {
            line[index] = '\0';
            return line;
        } else {
            line[index] = c;
        }
        index++;

        // reallocate memory
        if (index >= bufsize) {
            bufsize += BUFSIZE;
            line = realloc(line, bufsize);
            if (!line) {
                fprintf(stderr, "allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

// runs the terminal loop
void bash_loop() {
    char *line;
    char **args;
    int status;
    //runs program at least once before checking condition
    // loops while condition is true
    do {
        printf("shell > ");
            // input command line
        line = getCommand();
            // split command line
        args = split(line);
        // run commands
        status = execute(args);
        free(line);
        free(args);
    } while (status);
    
}

int main(int argc, char **argv) {
        // config files if i implement that
    // pwd();
        // run program
    bash_loop();

        // shutdown/cleanup
    return 0;
}