#ifndef VALIDATION_H
#define VALIDATION_H
#include <stdbool.h>

typedef struct repositoryManager RepositoryManager;

void Validation_init(RepositoryManager * rm);
void Validation_end(void);
bool Validation_validAirport(char ** fields);
bool Validation_validAircraft(char ** fields);
bool Validation_validFlight(char ** fields);
bool Validation_validPassenger(char ** fields);
bool Validation_validReservation(char ** fields);

#endif
