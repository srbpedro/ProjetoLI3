#include "CsvParser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct csvParser {
    
    int nColumns;
    int currentRowNr;

    size_t bufferSize;
    size_t cellArenaSize;

    FILE* fileStream;
    char *buffer;

    // The parser stores the cells of the last row it read.
    // They're all stored within a single allocation - memory arena - for cache locality.
    // Because of this, we keep an array of pointers showing where each cell starts.
    char **cellPointers;
    char *cellArena;
};

CsvParser *
CsvParser_new(const char* filename, int initialStorageSize) {
    if (!filename || initialStorageSize < 1) return NULL;

    CsvParser *parser = malloc(sizeof(CsvParser));
    if (!parser) return NULL;

    parser->fileStream = fopen(filename, "r");
    if (!parser->fileStream) {
        free(parser);
        return NULL;
    }
    
    parser->currentRowNr = 0;
    parser->bufferSize = 0;
    parser->buffer = NULL;

    parser->cellArenaSize = initialStorageSize;
    parser->cellArena = malloc(initialStorageSize);
    if (!parser->cellArena) {
        fclose(parser->fileStream);
        free(parser);
        return NULL;
    }
    
    // Temporarily set nColumns to 0 - will be determined from header
    parser->nColumns = 0;
    parser->cellPointers = NULL;

    return parser;
}

void 
CsvParser_destroy(CsvParser *parser) {
    if (parser) {
        if (parser->fileStream) fclose(parser->fileStream);
        if (parser->buffer) free(parser->buffer);
        if (parser->cellArena) free(parser->cellArena);
        if (parser->cellPointers) free(parser->cellPointers);
        free(parser);
    }
}

// Helper function to count columns in a CSV row
static int 
count_columns(const char *row) {
    if (!row || !*row) return 0;
    
    int count = 1; // At least one column
    int in_quotes = 0;
    int in_brackets = 0;
    const char *p = row;
    
    while (*p) {
        
        if (*p == '"' && !in_brackets) {
            in_quotes = !in_quotes;
        
        } else if (*p == '[' && !in_quotes) {
            in_brackets++;
        
        } else if (*p == ']' && !in_quotes) {
            if (in_brackets > 0) in_brackets--;
        
        } else if (*p == ',' && !in_quotes && !in_brackets) {
            count++;
        }
        
        p++;
    }
    
    return count;
}

static int 
parse_row_into_cells(CsvParser *parser, const char *row) {
    const char* sourceChar = row;
    char* arenaOffset = parser->cellArena;
    int cellIndex = 0;
    int in_brackets = 0;

    while(cellIndex < parser->nColumns && *sourceChar) {
        
        // skip leading whitespace & empty lines altogether
        while(*sourceChar==' ') sourceChar++;
        if (*sourceChar=='\0') break;

        parser->cellPointers[cellIndex] = arenaOffset;

        // handle quoted cells (string literals)
        if (*sourceChar == '"') {
        
            sourceChar++;
            while (*sourceChar && (*sourceChar != '"' || in_brackets)) {
                if (*sourceChar == '[' && *(sourceChar-1) != '\\') {
                    in_brackets++;
                } else if (*sourceChar == ']' && *(sourceChar-1) != '\\') {
                    if (in_brackets > 0) in_brackets--;
                }
                
                if (*sourceChar=='"' && *(sourceChar+1)=='"' && !in_brackets) {
                    *arenaOffset++ = '"';
                    sourceChar+=2;
                } else {
                    *arenaOffset++ = *sourceChar++;
                }    
            }
            if (*sourceChar=='"') sourceChar++;
        
        } 
        // handle bracket-delimited lists
        else if (*sourceChar == '[') {
            
            sourceChar++;
            in_brackets = 1;
            
            while (*sourceChar && in_brackets > 0) {
                if (*sourceChar == '[' && *(sourceChar-1) != '\\') {
                    in_brackets++;
                } else if (*sourceChar == ']' && *(sourceChar-1) != '\\') {
                    in_brackets--;
                    if (in_brackets == 0) {
                        sourceChar++; // consume the closing bracket
                        break;
                    }
                }
                *arenaOffset++ = *sourceChar++;
            }
            
            // If we reached end of string without closing all brackets,
            // just copy remaining characters
            while (*sourceChar && *sourceChar != ',') {
                *arenaOffset++ = *sourceChar++;
            }
        
        } 
        // handle regular cells
        else {
            while (*sourceChar && (*sourceChar != ',' || in_brackets)) {
                if (*sourceChar == '[' && *(sourceChar-1) != '\\') {
                    in_brackets++;
                } else if (*sourceChar == ']' && *(sourceChar-1) != '\\') {
                    if (in_brackets > 0) in_brackets--;
                }
                *arenaOffset++ = *sourceChar++;
            }    
        }

        // null-terminate cell
        *arenaOffset++ = '\0';

        // next cell
        if (*sourceChar == ',') sourceChar++;
        cellIndex++;
        in_brackets = 0; // Reset bracket state for next cell
    }

    return cellIndex;
}

char **
CsvParser_getNextRow(CsvParser *parser) {
    if (!parser || !parser->fileStream) return NULL;

    ssize_t nCharsFound = getline(
        &parser->buffer,
        &parser->bufferSize,
        parser->fileStream
    );
    if (nCharsFound == -1) return NULL;

    // If last char found is a newline, make it a string terminator.
    if (nCharsFound > 0 && parser->buffer[nCharsFound-1] == '\n') {
        parser->buffer[nCharsFound-1] = '\0';
        nCharsFound--;
    }

    // Repeat in case of Windows-style \r\n newlines. 
    if (nCharsFound > 0 && parser->buffer[nCharsFound-1] == '\r') {
        parser->buffer[nCharsFound-1] = '\0';
        nCharsFound--;
    }

    parser->currentRowNr++;

    // If this is the first row (header), determine column count
    if (parser->currentRowNr == 1) {
        parser->nColumns = count_columns(parser->buffer);
        if (parser->nColumns < 1) return NULL;
        
        parser->cellPointers = malloc(parser->nColumns * sizeof(char *));
        if (!parser->cellPointers) return NULL;
    }

    // Ensure the arena is at least double the row's length, for safety.
    size_t rowLength = strlen(parser->buffer);
    if (rowLength * 2 > parser->cellArenaSize) {
        size_t newArenaSize = rowLength * 2;
        char *newArena = realloc(parser->cellArena, newArenaSize);
        if (!newArena) return NULL;

        parser->cellArena = newArena;
        parser->cellArenaSize = newArenaSize;
    }

    int cellsParsed = parse_row_into_cells(parser, parser->buffer);
    
    // Ensure we parsed the expected number of columns (same as header's)
    if (cellsParsed != parser->nColumns) return NULL;

    return parser->cellPointers;
}


int
CsvParser_getNumColumns(CsvParser *parser) {
    return parser ? parser->nColumns : 0;
}

const char *
CsvParser_getUnparsedRow(CsvParser *parser) {
    if (!parser || !parser->buffer) {
        return NULL;
    }
    
    return parser->buffer;
}
