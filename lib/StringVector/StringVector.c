#include "StringVector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct stringVector {
    int size;
    int offset;
    int nStrings;
    int maxStrings;
    char *arena;
    int *offsets;
};

StringVector *
StringVector_new(int size, int maxStrings) {
    if (size <= 0) return NULL;

    StringVector *sv = malloc(sizeof(StringVector));
    
    sv->size = size;
    sv->offset = 0;
    sv->nStrings = 0;
    sv->maxStrings = maxStrings;
    
    sv->arena = malloc(size * sizeof(char));
    sv->offsets = malloc(maxStrings * sizeof(int));  // Now storing offsets, not pointers

    return sv;
}

void
StringVector_destroy(StringVector *self) {
    if (!self) return;
    free(self->arena);
    free(self->offsets);  // Changed from strings to offsets
    free(self);
}

bool
StringVector_insert(StringVector *self, char *str) {
    if (!self || !str || self->nStrings == self->maxStrings) 
        return false;
    
    int len = strlen(str) + 1;
    if (self->offset + len > self->size)
        return false;
    
    // Store the offset instead of a pointer
    self->offsets[self->nStrings] = self->offset;
    strcpy(self->arena + self->offset, str);
    self->offset += len;
    self->nStrings++;
    
    return true;
}

bool
StringVector_insertN(StringVector *self, char **strs, int n) {
    if (!self || !strs || n <= 0) 
        return false;
    
    // check if enough string slots    
    if (self->nStrings + n > self->maxStrings)
        return false;
    
    int totalSpace = 0;
    for (int i = 0; i < n; i++) {
        if (!strs[i]) return false;
        totalSpace += strlen(strs[i]) + 1;
    }
    
    // check if enough arena space
    if (self->offset + totalSpace > self->size)
        return false;
    
    for (int i = 0; i < n; i++) {
        int len = strlen(strs[i]) + 1;
        self->offsets[self->nStrings] = self->offset;  // Store offset
        strcpy(self->arena + self->offset, strs[i]);
        self->offset += len;
        self->nStrings++;
    }
    
    return true;
}

bool
StringVector_getString(StringVector *self, int idx, char *buff, int buffsize) {
    if (!self 
    ||  !buff 
    ||  buffsize <= 0 
    ||  idx < 0 
    ||  idx >= self->nStrings
    ) return false;

    // Calculate pointer from offset
    char *str = self->arena + self->offsets[idx];
    
    if (strlen(str) + 1 > (size_t)buffsize)
        return false;

    strcpy(buff, str);
    
    return true;
}

int
StringVector_getNumStrings(StringVector *self) {
    return (!self) ? -1 : self->nStrings;
}

void
StringVector_printStrings(StringVector *self) {
    if (!self) return;
    printf("StringVector{ ");
    for (int i = 0; i < self->nStrings; i++) {
        char *str = self->arena + self->offsets[i];
        printf("\'\033[31m%s\033[0m\'", str);
        if (i < self->nStrings - 1) printf(", ");
    }
    printf(" }");
}

StringVector *
StringVector_clone(StringVector *self) {
    if (!self) return NULL;
    
    StringVector *clone = StringVector_new(self->size, self->maxStrings);
    if (!clone) return NULL;
    
    // copy the metadata
    clone->offset = self->offset;
    clone->nStrings = self->nStrings;
    
    // copy the arena data
    memcpy(clone->arena, self->arena, self->offset);
    
    // copy the offsets (these are relative, so they remain valid)
    memcpy(clone->offsets, self->offsets, self->nStrings * sizeof(int));
    
    return clone;
}
