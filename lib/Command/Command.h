#ifndef COMMAND_H
#define COMMAND_H
#include <stdbool.h>

typedef struct command Command;

Command *
Command_new(char **args, int nargs);

void
Command_destroy(Command *self);

int
Command_getQueryId(Command *self);

int
Command_getNumArgs(Command *self);

bool
Command_getArg(Command *self,
    int idx, 
    char *buff, 
    int buffsize
);

void
Command_print(Command *self);

#endif
