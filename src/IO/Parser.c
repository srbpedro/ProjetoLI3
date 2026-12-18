#include "Parser.h"
#include "Tokeniser.h"
#include "FileUtilities.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 15

static int parseCsvLine(char *line, char **fields, int maxFields) {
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

static int parseCommandLine(char *line, char **fields, int maxFields, char separator) {
    char * src = line;

    // 1. skip until position with significant character.
    // 2. save position as current field's start.
    // 3. skip until position with field delimiter (separator or string-terminator).
    // 4. if delimiter isn't a string-terminator, terminate the field and handle the rest in another iteration.

    int numFields = 0;

    while (*src && numFields < maxFields) {
        
        // 1
        while (*src!='\0' && *src==separator) {
            src++;
        }
        
        if (*src=='\0') {
            break;
        }
        
        // 2
        fields[numFields++] = src;
        
        // 3
        while (*src!='\0' && *src!=separator) {
            src++;
        }
        
        // 4
        if (*src!='\0') {
            *src++ = '\0';
        }
    }

    return numFields;
}

int Parser_loadData(Parser_ValidationFn validFn, FILE * srcStream, FILE * errStream) {
    
    // 1. allocate a getline buffer (in which the field delimiting will take place)
    // 2. allocate a errStream buffer (to which the getline output will be copied before delimiting)
    // 3. write header to errStream 
    // 4. read srcStream line by line

    // 1
    char * lineBuff = NULL;
    size_t lineBuffSize = 0;
    
    // 2
    char errBuff[2048];
    
    // 3
    getline(&lineBuff, &lineBuffSize, srcStream);
    fputs(lineBuff, errStream);
    
    // 4
    int numLines = 0;
    while (getline(&lineBuff, &lineBuffSize, srcStream) != EOF) {
        
        // swap \n for \0 at the end of the buffer
        lineBuff[strlen(lineBuff)-1] = '\0';
        
        // preserve original line before breaking into fields
        strncpy(errBuff, lineBuff, sizeof(errBuff));

        // get separate fields
        char ** fields = malloc(MAX_FIELDS * sizeof(char *));
        int numFields = parseCsvLine(lineBuff, fields, MAX_FIELDS);
        
        // debug print ///////////////////////////////////////
        // for (int i=0; i<numFields; i++) {
        //     printf("\'\033[31m%s\033[0m\'", fields[i]);
        // }
        // puts("");
        //////////////////////////////////////////////////////

        if (validFn(fields)) {
            numLines++;
        } else {
            fprintf(errStream, "%s\n", errBuff);
        }
        
        free(fields);
    }

    free(lineBuff);
    return numLines;
}

int Parser_loadCommands(Parser_InterpreterFn interpretFn, void * interpretFnState, FILE * srcStream, const char * outDir) {
    char * lineBuff = NULL;
    size_t lineBuffSize = 0;

    char * fieldsBuff[2] = {0};
    char   filenameBuff[128];
    
    int numLines = 1;
    while (getline(&lineBuff, &lineBuffSize, srcStream) != EOF) {
        
        // swap \n for \0 at the end of the buffer
        lineBuff[strlen(lineBuff)-1] = '\0';
        
        // detach queryIdStr and argsStr into two separate tokens
        int numFields = Tokeniser_tokeniseCommandLine(lineBuff, fieldsBuff, 2, ' ');
        
        // // debug print ///////////////////////////////////////
        // printf("\ncommand #%d: ", numLines);
        // for (int i=0; i<numFields; i++) {
        //     printf("\'\033[31m%s\033[0m\'", fieldsBuff[i]);
        // }
        // //////////////////////////////////////////////////////
        
        // get command result
        char * result = interpretFn(interpretFnState, numFields, fieldsBuff);
        
        // create filestream and write result to it
        sprintf(filenameBuff, "command%d_output.txt", numLines);
        
        // // debug print ///////////////////////////////////////
        // printf(" -> [%s]", filenameBuff);
        // printf("\n\033[36m%s\033[0m", result);
        // //////////////////////////////////////////////////////
        
        FILE * outStream = FileUtilities_Write_createFile(outDir, filenameBuff);
        if (outStream) {
            fprintf(outStream, "%s", result);
            fclose(outStream);
        }
        
        free(result);
        numLines++;
    }
    
    free(lineBuff);
    return numLines;
}
