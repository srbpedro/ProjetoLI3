#ifndef QUERIER_H
#define QUERIER_H

typedef struct Querier Querier;

Querier * Querier_new(const void * const repositoryManager);
void      Querier_destroy(Querier * self);
char *    Querier_interpretCommand(const Querier * const self, int argc, char * argv[]);
void      Querier_printStats(const Querier * const self);

#endif
