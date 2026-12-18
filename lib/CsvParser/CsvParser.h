#ifndef CSV_PARSER_H
#define CSV_PARSER_H

typedef struct csvParser CsvParser;







CsvParser *
CsvParser_new(const char* filename,int initialStorageSize);

void
CsvParser_destroy(CsvParser *parser);

char **
CsvParser_getNextRow(CsvParser *parser);

const char *
CsvParser_getUnparsedRow(CsvParser *parser);

int
CsvParser_getNumColumns(CsvParser *parser);

#endif
