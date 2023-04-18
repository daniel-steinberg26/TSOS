#ifndef CMD_H
#define CMD_H

#include "fat16.h"
#include "keyboard_driver.h"


#define SPACE ' '

#define CD	  "cd"
#define LS	  "ls"
#define TOUCH "touch"
#define MKDIR "mkdir"
#define RM	  "rm"
#define RMDIR "rmdir"
#define MV    "mv"
#define CAT   "cat"
#define ECHO  "echo"
#define CP    "cp"
#define WRITE "write"
#define EDIT  "edit"
#define CLEAR "clear"

#define ROOT "root"
#define ROOT_LEN 4
#define TWO_PATHS 2


// Initializes the CMD
void initialize_terminal();

// Moves file path
void mv(char* cmd);

// Prints file content
void cat(char* cmd);

// Prints string in the terminal and to files
void echo(char* cmd);
#endif