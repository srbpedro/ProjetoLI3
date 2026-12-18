#ifndef FILE_UTILITIES_H
#define FILE_UTILITIES_H
#include <stdbool.h>
#include <stdio.h>

FILE *       FileUtilities_Write_createFile(char *relativeDir, char *name);
FILE *       FileUtilities_Write_createFileFormatted(const char * nameFormat, ...);
FILE *       FileUtilities_Read_openFile(char *relativeDir, char *name);
unsigned int FileUtilities_countLines(FILE *file);
bool         FileUtilities_diff(FILE * const fileA, FILE * const fileB, int * const out_diffLine, int * const out_diffCol);

#endif
