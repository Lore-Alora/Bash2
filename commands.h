#ifndef commands_H
#define commands_H
#include <stdio.h>

extern char *comStr[];

//gets number of commands
int numcomStr();

// creates a new file
// add check to make sure file doesnt exist first,
int new();

// deletes a chosen file
int delete(char** args);

// exits program
int ex();

// reads and prints out a files contents
int red();

// potentially save previous commands into a txt file
// future work
// int save_commands(char* command);

// changes current directory
// potential future work
// int cd();

// runs a file
int run();

// prints current directory
int pwd();

//prints out all commands that can be used
int help();

extern int (*comFun[]) (char**);
#endif