#include "Command.h"
#include "StringVector.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

static const int STRINGVECTOR_SIZE = 128;
static const int MAX_ARGS = 5;

struct command {
    int queryId;
    StringVector *args;
};

static bool
_strToInt(const char *in_str, int *out_value) {
    
    char *end;
    const long v = strtol(in_str, &end, 10);
    
    if (end == in_str      // not decimal number
    ||  '\0' != *end       // extra chars at end of input
    ||  LONG_MIN == v     // out of bounds
    ||  LONG_MAX == v
    ||  v > INT_MAX 
    ||  v < INT_MIN
    ) return false;

    *out_value = (int)v;
    return true;
}

Command *
Command_new(char ** args, int nargs) {
    if ((!args) || nargs<=0 || nargs>5) {
        return NULL;
    }    
    
    int queryId;
    if (!_strToInt(args[0], &queryId)) {
        return NULL;
    }

    Command *self = malloc(sizeof(Command));
    self->queryId = queryId;
    self->args = StringVector_new(STRINGVECTOR_SIZE, MAX_ARGS);
    
    for (int i=1; i<nargs; i++) {
        StringVector_insert(self->args, args[i]);
    }

    return self;
}

void
Command_destroy(Command *self) {
    if (!self) return;
    StringVector_destroy(self->args);
    free(self);
    self=NULL;
}

int
Command_getQueryId(Command *self) {
    return (!self) ? -1 : self->queryId;
}

int
Command_getNumArgs(Command *self) {
    return (!self) ? -1 : StringVector_getNumStrings(self->args);
}

bool
Command_getArg(Command *self, int idx, char *buff, int buffsize) {
    if (!self || !buff) return false;
    return StringVector_getString(self->args, idx, buff, buffsize);
}

void
Command_print(Command *self) {
    if (!self) return;
    printf("Command{ queryId=\033[31m%d\033[0m, args=", self->queryId);
    int nargs = Command_getNumArgs(self);
    StringVector_printStrings(self->args);
    printf(" }");    
}
