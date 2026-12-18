#include "Tokeniser.h"
#include <stdbool.h>

int Tokeniser_tokeniseCsvLine(char *line, char **fields, int maxFields) {
    bool   quoted = false;
    char * src    = line;

    // 0. skip leading whitespace
    // 1. a quotemark transitions the parsing into a quoted (literal) state, then the eventual next quotemark ends it.  
    // 2. a comma is only a delimiter if outside quoted state.
    // 3. to avoid copying quotemarks in string fields:
    //    -- lquote skipped
    //    -- rquote nullified
    // 4. once completed (delimited), a field has its start stored in the array. 
    // 5. next field's start is right after the completed field's delimiter.

    // 0
    while (*src && *src==' ') { 
        src++;
    }    

    int    numFields  = 0;
    char * fieldStart = line;

    for (; (*src) && numFields<maxFields; src++) {
        
        // 1    
        if (*src == '"') { 
            quoted = !quoted;
        
        // 2    
        } else if (*src == ',' && !quoted) {  
            *src = '\0';
            
            // 3    
            if (*fieldStart=='"' && *(src-1)=='"') { 
                fieldStart++; *(src-1) = '\0';
            }
            
            // 4,5             
            fields[numFields++] = fieldStart;
            fieldStart = src+1;
        }
    }

    // last field //

    if (fieldStart<src && numFields<maxFields) {
        
        // 3
        if (*fieldStart=='"' && *(src-1)=='"'){ 
            fieldStart++; *(src-1)='\0';
        }

        // 4
        fields[numFields++] = fieldStart;
    }

    return numFields;
}

int Tokeniser_tokeniseCommandLine(char *line, char **fields, int maxFields, char separator) {
    char * src = line;
    int numFields = 0;
    
    // Handle edge case
    if (maxFields <= 0) {
        return 0;
    }
    
    // Skip leading separators
    while (*src == separator) {
        src++;
    }
    
    if (*src == '\0') {
        return 0;
    }
    
    fields[numFields++] = src;
    
    // If maxFields == 1, we want the entire remaining string
    if (maxFields == 1) {
        return 1;
    }
    
    // Find the end of first field
    while (*src != '\0' && *src != separator) {
        src++;
    }
    
    // If we found separator, terminate first field
    if (*src == separator) {
        *src++ = '\0';
        
        // Skip any additional separators
        while (*src == separator) {
            src++;
        }
        
        // If there's more content and we want more fields
        if (*src != '\0') {
            // Save the rest as second field
            fields[numFields++] = src;
        }
    }
    
    return numFields;
}
