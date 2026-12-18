#ifndef TOKENISER_H
#define TOKENISER_H

int Tokeniser_tokeniseCsvLine(char * line, char ** fields, int maxFields);
int Tokeniser_tokeniseCommandLine(char * line, char ** fields, int maxFields, char separator);

#endif
