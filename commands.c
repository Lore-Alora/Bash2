#include <stdio.h>
#include <stdlib.h>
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
    "new",
    "del",
    "read",
    "run"
};

// descriptin for commands
char *comDesc[] = {
    "display all available commands",
    "show current directory",
    // "change directory",//future work
    "end terminal",
    "create a new file",
    "delete a file",
    "read a file",
    "run a program"
};


int numcomStr() {
    return sizeof(comStr) / sizeof(char*);
}

// creates a new file
// add check to make sure file doesnt exist first,
int new(char** args) {
    FILE *file = fopen(args[1], "r");
    if (file) {
         fclose(file);
        printf("file already exists\n");
        return 1;
    }
    file = fopen(args[1], "w");
    if (file == NULL) {
        printf("Error creating the file.\n");
        return 1;
    }
    fclose(file);
    return 1;
}

int delete(char** args) {
    //
    if (remove(args[1]) == 0) {
        printf("%s deleted successfully.\n", args[1]);
    } else {
        printf("could not delete %s\n", args[1]);
    }
}

// returns 0 to exit out of terminal
int ex(char** args) {
    return 0;
}

// reads and prints out a files contents
int red(char** args) {
    FILE *file = fopen(args[1], "r");
    if (file == NULL) {
        printf("file can not be opened");
    } else {
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            printf("%s", buffer);
        }
        printf("\n");
        fclose(file);
    }
    return 1;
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
    char command[256];
    snprintf(command, sizeof(command), "gcc %s -o bash2run", args[1]);
    // printf("%s\n", command); //test to see command structure

    int status = system(command);
    if (status == 0) {
        system("./bash2run");
        printf("\n");
    }


    return 1;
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
    &new,
    &delete,
    &red,
    &run
};