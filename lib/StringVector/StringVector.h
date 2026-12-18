#ifndef STRING_VECTOR_H
#define STRING_VECTOR_H
#include <stdbool.h>

typedef struct stringVector StringVector;

StringVector *
StringVector_new(int size, int maxStrings);

bool
StringVector_insert(StringVector *self, char *str);

bool
StringVector_insertN(StringVector *self, char **strs, int n);

void
StringVector_destroy(StringVector *self);

bool
StringVector_getString(StringVector *self,
    int idx, 
    char *buff, 
    int buffsize
);

int
StringVector_getNumStrings(StringVector *self);

void
StringVector_printStrings(StringVector *self);

#endif
