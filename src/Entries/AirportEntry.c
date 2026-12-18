#include "AirportEntry.h"
#include "Datatypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct AirportEntry {
    const char * code;    // self-owned
    const char * name;    // self-owned
    const char * city;    
    const char * country; 
    AirportType  type;
    int          arrivalCount;  
    int          departureCount;
};

AirportEntry * AirportEntry_new(const char * const code, const char * const name, const char * const city, const char * const country, AirportType type) {
    AirportEntry * self  = malloc(sizeof(*self));
    self->code           = strdup(code);
    self->name           = strdup(name);
    self->city           = city;
    self->country        = country;
    self->type           = type;
    self->arrivalCount   = 0;
    self->departureCount = 0;
    return self;
}

void AirportEntry_destroy(AirportEntry *self) {
    if (!self) return;
    free(self->code);
    free(self->name);
    free(self);
}

const char * AirportEntry_getCode(           const AirportEntry * const self) { return self->code; }
const char * AirportEntry_getName(           const AirportEntry * const self) { return self->name; }
const char * AirportEntry_getCity(           const AirportEntry * const self) { return self->city; }
const char * AirportEntry_getCountry(        const AirportEntry * const self) { return self->country; }
AirportType  AirportEntry_getType(           const AirportEntry * const self) { return self->type; }
int          AirportEntry_getArrivalCount(   const AirportEntry * const self) { return self->arrivalCount; }
int          AirportEntry_getDepartureCount( const AirportEntry * const self) { return self->departureCount; }

void AirportEntry_incrementArrivalCount(   AirportEntry * const self) { if (self) self->arrivalCount++; }
void AirportEntry_incrementDepartureCount( AirportEntry * const self) { if (self) self->departureCount++; }

int AirportEntry_compareLowestCode(const void * self, const void * other) {
    const AirportEntry * s = *((const AirportEntry * const *)self);
    const AirportEntry * o = *((const AirportEntry * const *)other);
    return (memcmp(s->code, o->code, 3));    
}

int AirportEntry_compareHighestDepartureCount(const void * self, const void * other) {
    const AirportEntry * const s = *((const AirportEntry * const *)self);
    const AirportEntry * const o = *((const AirportEntry * const *)other);
    int comp = (s->departureCount)-(o->departureCount); 

    return (comp != 0) ?
        -comp : memcmp(s->code, o->code, 3);
}

void AirportEntry_print(const AirportEntry * const self) {
    if (!self) return;

    printf("Airport{"
        "code=\033[32m\"%s\"\033[0m, "
        "country=\033[32m\"%s\"\033[0m, "
        "arrvs/depts=\033[32m%d\033[0m/\033[32m%d\033[0m, "
        "type=\033[32m\"%s\"\033[0m, "
        "city=\033[32m\"%s\"\033[0m, "
        "name=\033[32m\"%s\"\033[0m"
        "}",
        self->code,
        self->country,
        self->arrivalCount, self->departureCount,
        AirportType_toString(self->type),
        self->city,
        self->name
    );
}
