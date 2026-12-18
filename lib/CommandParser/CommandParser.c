#include "CommandParser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int MAX_TOKENS = 8;

struct commandParser {
    
    int nTokens;
    int currentLineNr;

    size_t bufferSize;
    size_t arenaSize;

    FILE* fileStream;
    char *buffer;

    // The parser stores the cells of the last row it read.
    // They're all stored within a single allocation - memory arena - for cache locality.
    // Because of this, we keep an array of pointers showing where each cell starts.
    char **tokenPointers;
    char *arena;
};


void 
CommandParser_destroy(CommandParser *parser) {
    if (parser) {
        if (parser->fileStream) fclose(parser->fileStream);
        if (parser->buffer) free(parser->buffer);
        if (parser->arena) free(parser->arena);
        if (parser->tokenPointers) free(parser->tokenPointers);
        free(parser);
    }
}

CommandParser *
CommandParser_new(const char* filename, int initialStorageSize) {
    if (!filename || initialStorageSize < 1) return NULL;

    CommandParser *parser = calloc(1, sizeof(CommandParser));
    if (!parser) return NULL;

    parser->currentLineNr=1;
    parser->fileStream = fopen(filename, "r");
    parser->arena = malloc(initialStorageSize * sizeof(char));
    parser->tokenPointers = malloc(MAX_TOKENS * sizeof(char *));
    
    if(!parser->fileStream 
    || !parser->arena 
    || !parser->tokenPointers
    ) { CommandParser_destroy(parser); return NULL; }

    parser->arenaSize = initialStorageSize;
    return parser;
}


static int 
parse_line_into_tokens(CommandParser *parser, const char *row) {
    const char* currChar = row;
    char* currArenaAddress = parser->arena;
    int currToken = 0;
    
    while(*currChar && currToken < MAX_TOKENS) {
        
        // skip leading whitespace & empty lines altogether
        while(*currChar==' ') currChar++;
        if (*currChar=='\0') break;

        parser->tokenPointers[currToken] = currArenaAddress;
        
        while (*currChar && *currChar!=' ') {
            *currArenaAddress++ = *currChar++;
        }    
        
        // null-terminate token in arena
        *currArenaAddress++ = '\0';

        // next token
        if (*currChar == ' ') currChar++;
        currToken++;
    }

    return currToken;
}

char **
CommandParser_getNextLine(CommandParser *parser) {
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

    parser->currentLineNr++;
    
    // Ensure the arena is at least double the row's length, for safety.
    int lineLength = strlen(parser->buffer);
    if ((unsigned long)lineLength * 2 > parser->arenaSize) {
        
        size_t newArenaSize = lineLength * 2;
        char *newArena = realloc(parser->arena, newArenaSize);
        if (!newArena) return NULL;

        parser->arena = newArena;
        parser->arenaSize = newArenaSize;
    }

    parser->nTokens = parse_line_into_tokens(parser, parser->buffer);

    return parser->tokenPointers;
}


int
CommandParser_getNumTokens(CommandParser *parser) {
    return parser ? parser->nTokens : 0;
}
