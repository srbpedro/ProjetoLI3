/**
 * @file Parser.h
 * @brief CSV and command line parsing utilities
 * 
 * This module provides functionality to parse CSV files and command lines,
 * including support for quoted fields and custom delimiters.
 */

#ifndef PARSER_H
#define PARSER_H
#include <stdbool.h>
#include <stdio.h>


/**
 * @brief CSV field validation function pointer type
 * 
 * Function type for validating parsed CSV fields. Called for each line of CSV data.
 * 
 * @param fields Array of string pointers representing parsed CSV fields
 * @return true if the line is valid and should be processed, false if it should be logged as an error
 */
typedef bool (*Parser_ValidationFn)  (char **);


/**
 * @brief Command interpreter function pointer type
 * 
 * Function type for interpreting parsed command lines. Called for each command.
 * 
 * @param state User-provided state/context for the interpreter
 * @param argc Number of command arguments (fields)
 * @param argv Array of command argument strings
 * @return Dynamically allocated string containing command result (caller must free)
 */
typedef char * (*Parser_InterpreterFn) (void * state, int argc, char * argv[]);


/**
 * @brief Loads and validates data from a CSV file stream
 * 
 * Parses a CSV file line by line, validates each line using the provided validation function,
 * and writes invalid lines to an error stream. Handles quoted fields and CSV formatting.
 * 
 * @param validFn Validation function to call for each parsed line
 * @param srcStream Input stream containing CSV data (file must include header)
 * @param errStream Output stream where invalid lines are written
 * @return Number of successfully validated/processed lines
 * 
 * @note The first line of srcStream is assumed to be a header and is copied to errStream
 * @note Supports quoted fields (using double quotes)
 * @note Maximum of 15 fields per line (MAX_FIELDS constant)
 * @note Lines are considered invalid if validFn returns false
 * @note Invalid lines are written to errStream in their original format
 */
int Parser_loadData(
    Parser_ValidationFn validFn,
    FILE *              srcStream,
    FILE *              errStream
);

/**
 * @brief Loads and executes commands from a command file stream
 * 
 * Parses a command file line by line, interprets each command using the provided interpreter function,
 * and writes the results to separate output files in the specified directory.
 * 
 * @param interpretFn Interpreter function to call for each command
 * @param interpretFnState User-provided state/context passed to the interpreter
 * @param srcStream Input stream containing commands (one per line)
 * @param outDir Directory where output files will be created
 * @return Number of commands processed
 * 
 * @note Command lines are tokenized using space as separator
 * @note Each command's output is written to a separate file named "commandN_output.txt" where N is the command number
 * @note The interpreter function must return a dynamically allocated string that will be freed by this function
 * @note Only supports up to 2 tokens per command line (command ID and unbroken string with rest of arguments)
 * @note Output directory must exist and be writable
 */
int Parser_loadCommands(
    Parser_InterpreterFn interpretFn,
    void *               interpretFnState,
    FILE *               srcStream,
    const char *         outDir
);

#endif
