#include "AircraftEntry.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct AircraftEntry {
    const char * identifier;   // self-owned
    const char * manufacturer; 
    const char * model;        
    int          flightCount;
};

void AircraftEntry_destroy(AircraftEntry *self) {
    if (!self) return;
    free(self->identifier);
    free(self);
}

AircraftEntry * AircraftEntry_new(const char * const identifier, const char * const manufacturer, const char * const model, int year, int capacity) {
    AircraftEntry * self = malloc(sizeof(AircraftEntry));
    self->identifier   = strdup(identifier);
    self->manufacturer = manufacturer;
    self->model        = model;
    self->flightCount  = 0;
    return self;
}

const char * AircraftEntry_getIdentifier(   const AircraftEntry * const self) { return (self) ? self->identifier : NULL; }
const char * AircraftEntry_getManufacturer( const AircraftEntry * const self) { return (self) ? self->manufacturer : NULL; }
const char * AircraftEntry_getModel(        const AircraftEntry * const self) { return (self) ? self->model : NULL; }
int          AircraftEntry_getFlightCount(  const AircraftEntry * const self) { return self->flightCount; }

void AircraftEntry_incrementFlightCount(AircraftEntry * const self) { if (self) self->flightCount++; }

void AircraftEntry_print(const AircraftEntry * const self) {
    if (!self) return;

    printf("Aircraft{"
        "identifier=\033[32m\"%s\"\033[0m, "
        "manufacturer=\033[32m\"%s\"\033[0m, "
        "model=\033[32m\"%s\"\033[0m, "
        "flightCount=\033[32m%d\033[0m"
        "}",
        self->identifier,
        self->manufacturer,
        self->model,
        self->flightCount);
}


int AircraftEntry_compareHighestFlightCount(const void * self, const void * other) {
    // Compare by highest flightCount and tie-break by lowest identifier
    
    const AircraftEntry * s = *((const AircraftEntry **)self);
    const AircraftEntry * o = *((const AircraftEntry **)other);
    
    int comp = s->flightCount - o->flightCount;
    
    return (comp != 0) ? 
            -comp : strcmp(s->identifier, o->identifier);
}
