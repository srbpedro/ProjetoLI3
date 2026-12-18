#include "FlightEntry.h"
#include "Datatypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct FlightEntry {
    const char * identifier; // self-owned
    DateTime *   departure;
    DateTime *   arrival;
    DateTime *   actualDeparture;
    DateTime *   actualArrival;
    void *       originAirport;
    void *       destinationAirport;
    char *       airline;
    bool         delayed;
    bool         cancelled;
};

FlightEntry * FlightEntry_new(
    const char * const identifier,
    void *             departure,
    void *             arrival,
    void *             actualDeparture,
    void *             actualArrival,
    FlightStatus       status, 
    void *             originAirport,
    void *             destinationAirport,
    void *             aircraft,
    char *             airline)
{ 
    FlightEntry * self = malloc(sizeof(FlightEntry));
    self->identifier         = strdup(identifier);
    self->departure          = departure;
    self->actualDeparture    = actualDeparture;
    self->arrival            = arrival;
    self->actualArrival      = actualArrival;
    self->originAirport      = originAirport;
    self->destinationAirport = destinationAirport;
    self->airline            = airline;
    self->delayed            = (status == FLIGHT_STATUS_DELAYED);
    self->cancelled          = (status == FLIGHT_STATUS_CANCELLED);
    return self;
}


void FlightEntry_destroy(FlightEntry * self) {
    if (!self) return;
    DateTime_destroy(self->departure);
    DateTime_destroy(self->arrival);
    DateTime_destroy(self->actualDeparture);
    DateTime_destroy(self->actualArrival);
    free(self->identifier);
    free(self);
}

const char * FlightEntry_getIdentifier(const FlightEntry * const self)      { return self->identifier; }
const void * FlightEntry_getDeparture(const FlightEntry * const self)       { return self->departure; }
const void * FlightEntry_getArrival(const FlightEntry * const self)         { return self->arrival; }
const void * FlightEntry_getActualDeparture(const FlightEntry * const self) { return self->actualDeparture; }
const void * FlightEntry_getActualArrival(const FlightEntry * const self)   { return self->actualArrival; }
const void * FlightEntry_getOrigin(const FlightEntry * const self)          { return self->originAirport; }
const void * FlightEntry_getDestination(const FlightEntry * const self)     { return self->destinationAirport; }
const char * FlightEntry_getAirline(const FlightEntry * const self)         { return self->airline; }

FlightStatus FlightEntry_getStatus(const FlightEntry * const self) {
    return (self->cancelled) ? FLIGHT_STATUS_CANCELLED
            : (self->delayed) ? FLIGHT_STATUS_DELAYED 
               :                  FLIGHT_STATUS_ON_TIME;
}

void FlightEntry_print(const FlightEntry * const self) {
    if (!self) return;
    
    char dep[32], actDep[32], arr[32], actArr[32]; 

    DateTime_toString(FlightEntry_getDeparture(self), dep, sizeof(dep));
    DateTime_toString(FlightEntry_getActualDeparture(self), actDep, sizeof(actDep));
    DateTime_toString(FlightEntry_getArrival(self), arr, sizeof(arr));
    DateTime_toString(FlightEntry_getActualArrival(self), actArr, sizeof(actArr));
    
    printf("Flight{"
        "identifier=\033[32m\"%s\"\033[0m, "
        "departure=\033[32m\"%s\"\033[0m, "
        "arrival=\033[32m\"%s\"\033[0m, "
        "acDeparture=\033[32m\"%s\"\033[0m, "
        "acArrival=\033[32m\"%s\"\033[0m, "
        "origin=\033[32m%p\033[0m, "
        "destination=\033[32m%p\033[0m, "
        "status=\033[32m\"%s\"\033[0m"
        "}",
        self->identifier,
        dep,
        arr,
        actDep,
        actArr,
        self->originAirport,
        self->destinationAirport,
        FlightStatus_toString(FlightEntry_getStatus(self)));
}

bool FlightEntry_isCancelled(const FlightEntry * const self) {
    return self->cancelled;
}

bool FlightEntry_isDelayed(const FlightEntry * const self) {
    return self->delayed;
}

int FlightEntry_getDelayMinutes(const FlightEntry * const self) {
    return (self->delayed) ?
        DateTime_diffMinutes(self->actualDeparture, self->departure) +
        DateTime_diffMinutes(self->actualArrival, self->arrival)
        : 0;
}
