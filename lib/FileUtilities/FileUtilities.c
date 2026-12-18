#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "FileUtilities.h"

FILE *
FileUtilities_Write_createFile(char *relativeDir, char *name) {
    if (!name || strlen(name) == 0) {
        fprintf(stderr, "Error: Invalid name provided\n");
        return NULL;
    }

    char fullPath[64];
    if (relativeDir && strlen(relativeDir) > 0) {
        snprintf(fullPath, sizeof(fullPath), "%s/%s", relativeDir, name);
    } else {
        strncpy(fullPath, name, sizeof(fullPath));
    }
    fullPath[sizeof(fullPath) - 1] = '\0';

    remove(fullPath);
    FILE *stream = fopen(fullPath, "w");
    if (!stream) {
        fprintf(stderr, "%s() Error: Could not create file '%s'\n", __func__,  fullPath);
        return NULL;
    }

    return stream;
}

FILE * FileUtilities_Write_createFileFormatted(const char * nameFormat, ...) {
    if (!nameFormat || strlen(nameFormat) == 0) {
        fprintf(stderr, "Error: Invalid format provided\n");
        return NULL;
    }

    char fullPath[64];
    
    va_list args;
    va_start(args, nameFormat);
    int result = vsnprintf(fullPath, sizeof(fullPath), nameFormat, args);
    va_end(args);
    
    if (result < 0) {
        fprintf(stderr, "Error: Formatting failed for '%s'\n", nameFormat);
        return NULL;
    }
    
    if (result >= (int)sizeof(fullPath)) {
        fprintf(stderr, "Error: Path too long (max %zu chars)\n", sizeof(fullPath) - 1);
        return NULL;
    }

    remove(fullPath);
    FILE *stream = fopen(fullPath, "w");
    if (!stream) {
        fprintf(stderr, "%s() Error: Could not create file '%s'\n", __func__, fullPath);
        return NULL;
    }

    return stream;
}

FILE * FileUtilities_Read_openFile(char *relativeDir, char *name) {
    if (!name || strlen(name) == 0) {
        fprintf(stderr, "%s() Error: Invalid name provided: \n", __func__);
        exit(-1);
        return NULL;
    }

    char fullPath[256];
    if (relativeDir && strlen(relativeDir) > 0) {
        snprintf(fullPath, sizeof(fullPath), "%s/%s", relativeDir, name);
    } else {
        strncpy(fullPath, name, sizeof(fullPath));
    }
    fullPath[sizeof(fullPath) - 1] = '\0';

    FILE *stream = fopen(fullPath, "r");
    if (!stream) {
        fprintf(stderr, "%s() Error: Could not open file '%s'\n", __func__, fullPath);
        exit(-1);
        return NULL;
    }

    return stream;
}

unsigned int FileUtilities_countLines(FILE *file) {
    if (!file) {
        fprintf(stderr, "%s() Error: Could not open filestream to count lines\n", __func__);
        exit(-1);
        return 0;
    }

    long originalPos = ftell(file);

    char buff[UINT16_MAX];
    unsigned int count = 0;

    while (true) {
        size_t res = fread(buff, sizeof(char), sizeof(buff), file);
        
        if (ferror(file)) {
            fprintf(stderr, "%s() Error: failed during line counting\n", __func__);
            exit(-1);
            return 0;
        }

        
        for (uint i=0; i<res; i++) if (buff[i] == '\n') count++;
        if (feof(file)) break;
    }

    fseek(file, originalPos, SEEK_SET);
    
    return count;
}

#define GREEN "\033[32m"
#define RED   "\033[31m"
#define RESET "\033[0m"

#define COLOR_A GREEN
#define COLOR_B RED

bool FileUtilities_diff(FILE * const fileA, FILE * const fileB, int * const out_diffLine, int * const out_diffCol) {
    
    if (out_diffLine) *out_diffLine = 1;
    if (out_diffCol) *out_diffCol = 1;
    
    // save current positions to restore them after comparison
    long posA = ftell(fileA);
    long posB = ftell(fileB);
    
    rewind(fileA);
    rewind(fileB);
    
    char * lineA = NULL;
    char * lineB = NULL;
    ulong lenA = 0;
    ulong lenB = 0;
    long readA;
    long readB;
    int line = 1;
    bool differ = false;
    
    while (true) {
        readA = getline(&lineA, &lenA, fileA);
        readB = getline(&lineB, &lenB, fileB);
        
        // check for end-of-file conditions
        if (readA == EOF || readB == EOF) {
            
            // one ended before the other
            if ((readA == EOF && readB != EOF) || (readA != EOF && readB == EOF)) {
                differ = true;
                
                // print the non-empty line if it exists
                if (readA != EOF) {
                    printf("File A (line %d): "
                           COLOR_A "%s" RESET,
                           line, lineA);
                
                } else if (readB != EOF) {
                    printf("File B (line %d): "
                           COLOR_B "%s" RESET,
                           line, lineB
                    );
                }
            

            // both ended at the same time    
            } else if (readA == EOF && readB == EOF) { 
                differ = false;
            }
            break;
        }
        
        if (strcmp(lineA, lineB) != 0) {
            differ = true;
            
            // find the first differing column (position within line)
            if (out_diffCol) {

                int col = 1;
                ulong minLen = (ulong)(readA < readB ? readA : readB);
                for (ulong i = 0; i < minLen; i++) {
                    if (lineA[i] != lineB[i]) {
                        *out_diffCol = col;
                        break;
                    }
                    col++;
                }
                
                // if all compared characters match but lines have different lengths,
                // the difference starts at the next column
                if (*out_diffCol == 1 && col > 1) {
                    *out_diffCol = col;
                }
            }
            
            printf(COLOR_A "File A (line %d): %s" RESET, line, lineA);
            printf(COLOR_B "File B (line %d): %s" RESET, line, lineB);
            
            break;
        }
        
        line++;
    }
    
    if (differ && out_diffLine) {
        *out_diffLine = line;
    }
    
    free(lineA);
    free(lineB);
    
    // restore original file positions
    fseek(fileA, posA, SEEK_SET);
    fseek(fileB, posB, SEEK_SET);
    
    return differ;
}
