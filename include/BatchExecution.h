#ifndef BATCH_EXECUTION_H
#define BATCH_EXECUTION_H

// basic: $ ./programa-principal dataset/ input.txt
// test: $ ./programa-principal dataset/ input.txt expected-results

void BatchExecution(const char * datasetDir, const char * commandsFilename, const char * const expectedResultsDir);

#endif
