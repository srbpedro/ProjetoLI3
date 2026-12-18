#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

typedef struct commandParser CommandParser;







CommandParser *
CommandParser_new(const char* filename,int initialStorageSize);

void
CommandParser_destroy(CommandParser *parser);

char **
CommandParser_getNextLine(CommandParser *parser);

int
CommandParser_getNumTokens(CommandParser *parser);

#endif
