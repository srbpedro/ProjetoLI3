#include "NationalityEntry.h"
#include <glib.h>
#include <stdio.h>
#include <stdlib.h>


struct NationalityEntry {
    const char * name; // self-owned
};

NationalityEntry * NationalityEntry_new(const char * const name) {
    NationalityEntry * self = malloc(sizeof *self);
    self->name = strdup(name);
    return self;
}

void NationalityEntry_destroy(NationalityEntry * self) {
    if (self) { 
        free(self->name);
        free(self);
    }     
}

const char * NationalityEntry_getName(const NationalityEntry * const self) {
    return self->name;
}

void NationalityEntry_print(const NationalityEntry * const self) {
    if (self) printf("NationalityEntry{name=\"%s\"}", self->name);
}


