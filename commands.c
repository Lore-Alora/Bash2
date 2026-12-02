#include <stdio.h>
#include "commands.h"

#ifdef _WIN32
    #include <direct.h>
    #define getcwd _getcwd // Windows uses _getcwd
#else
    #include <unistd.h>    // Linux/macOS use getcwd
#endif

// lists all commands
char *comStr[] = {
    "help",
    "pwd",
    // "cd",//future work
    "exit",
    "new" //,
    // "read",
    // "run"
};

// descriptin for commands
char *comDesc[] = {
    "display all available commands",
    "show current directory",
    // "change directory",//future work
    "end terminal",
    "create a new file"//,
    // "read a file",
    // "run a program"
};


int numcomStr() {
    return sizeof(comStr) / sizeof(char*);
}

// creates a new file
// add check to make sure file doesnt exist first,
//  if it does ask user if they want to overwride it
int new(char** args) {
    FILE *fptr;
    fptr = fopen(args[1], "w");
    if (fptr == NULL) {
        printf("Error creating the file.\n");
        return 1;
    }
    fclose(fptr);
    return 1;
}

// returns 0 to exit out of terminal
int ex(char** args) {
    return 0;
}

// reads and prints out a files contents
int red(char** args) {
    return 0;
}

// potentially save previous commands into a txt file
// future work
// int save_commands(char* command) {
//     return 0;
// }

// changes current directory
// future work
// int cd(char** args) {
//     return 0;
// }

// runs a file
int run(char** args) {
    return 0;
}

// prints current directory
int pwd(char** args) {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("directory: %s\n", cwd);
    return 1;
}

//prints out all commands that can be used
int help(char** args) {
    printf("Welcome to Bash_2!\n");
    printf("Following commands are built in:\n");
    for (int i = 0; i < numcomStr(); i++) {
        // create and add command descriptions after this
        printf("%s -- %s\n", comStr[i], comDesc[i]);
    }
    return 1;
}

int (*comFun[]) (char**) = {
    &help,
    &pwd,
    // &cd,//future work
    &ex,
    &new//,
    // &red,
    // &run
};