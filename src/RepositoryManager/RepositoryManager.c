#include "RepositoryManager.h"
#include "AircraftEntry.h"
#include "AircraftRepository.h"
#include "AirlineEntry.h"
#include "AirlineRepository.h"
#include "AirportEntry.h"
#include "AirportRepository.h"
#include "Datatypes.h"
#include "FlightEntry.h"
#include "FlightRepository.h"
#include "NationalityEntry.h"
#include "NationalityRepository.h"
#include "PassengerEntry.h"
#include "PassengerRepository.h"
#include "ReservationRepository.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct repositoryManager {
    void * airportRepository;
    void * aircraftRepository;
    void * flightRepository;
    void * passengerRepository;
    void * reservationRepository;
    void * airlineRepository;
    void * nationalityRepository;
};

RepositoryManager * RepositoryManager_new() {
    RepositoryManager * self = malloc(sizeof(RepositoryManager));
    self->airportRepository      = AirportRepository_new(0);
    self->aircraftRepository     = AircraftRepository_new(0);
    self->flightRepository       = FlightRepository_new(0);
    self->passengerRepository    = PassengerRepository_new(0);
    self->reservationRepository  = ReservationRepository_new(0);
    self->airlineRepository      = AirlineRepository_new(0);
    self->nationalityRepository  = NationalityRepository_new(0);
    return self;
}

void RepositoryManager_destroy(RepositoryManager * self) {
    if (!self) return;
    if (self->airportRepository)      AirportRepository_destroy(self->airportRepository);
    if (self->aircraftRepository)     AircraftRepository_destroy(self->aircraftRepository);
    if (self->flightRepository)       FlightRepository_destroy(self->flightRepository);
    if (self->passengerRepository)    PassengerRepository_destroy(self->passengerRepository);
    if (self->reservationRepository)  ReservationRepository_destroy(self->reservationRepository);
    if (self->airlineRepository)      AirlineRepository_destroy(self->airlineRepository);
    if (self->nationalityRepository)  NationalityRepository_destroy(self->nationalityRepository);
    free(self);
}



















void RepositoryManager_setMaxAirports(RepositoryManager * const self, unsigned int size) {
    if (self==NULL || self->airportRepository != NULL) return;
    self->airportRepository = AirportRepository_new(size); 
}

void RepositoryManager_setMaxAircrafts(RepositoryManager * const self, unsigned int size) {
    if (self==NULL || self->aircraftRepository != NULL) return;
    self->aircraftRepository = AircraftRepository_new(size); 
}

void RepositoryManager_setMaxFlights(RepositoryManager * const self, unsigned int size) {
    if (self==NULL || self->flightRepository != NULL) return;
    self->flightRepository = FlightRepository_new(size);
    self->airlineRepository = AirlineRepository_new(); 
}

void RepositoryManager_setMaxPassengers(RepositoryManager * const self, unsigned int size) {
    if (self==NULL || self->passengerRepository != NULL) return;
    self->passengerRepository = PassengerRepository_new(size); 
    self->nationalityRepository = NationalityRepository_new();
}

void RepositoryManager_setMaxReservations(RepositoryManager * const self, unsigned int size) {
    if (self==NULL || self->reservationRepository != NULL) return;
    self->reservationRepository = ReservationRepository_new(size); 
}



















const void * RepositoryManager_getAirportRepository(const RepositoryManager * const self) {
    return self->airportRepository; 
}

const void * RepositoryManager_getAircraftRepository(const RepositoryManager * const self) {
    return self->aircraftRepository; 
}

const void * RepositoryManager_getFlightRepository(const RepositoryManager * const self) {
    return self->flightRepository; 
}

const void * RepositoryManager_getPassengerRepository(const RepositoryManager * const self) {
    return self->passengerRepository; 
}

const void * RepositoryManager_getReservationRepository(const RepositoryManager * const self) {
    return self->reservationRepository; 
}

const void * RepositoryManager_getAirlineRepository(const RepositoryManager * const self) {
    return self->airlineRepository; 
}

const void * RepositoryManager_getNationalityRepository(const RepositoryManager * const self) {
    return self->nationalityRepository; 
}













void RepositoryManager_preprocessAirports(const RepositoryManager * const self) {
    return; // no extra analysis needed
}

void RepositoryManager_preprocessAircrafts(const RepositoryManager * const self) {
    AircraftRepository_preprocess(self->aircraftRepository);
}

void RepositoryManager_preprocessFlights(const RepositoryManager * const self) {
    FlightRepository_preprocess(self->flightRepository);
    AirlineRepository_preprocess(self->airlineRepository);
}

void RepositoryManager_preprocessPassengers(const RepositoryManager * const self) {
    NationalityRepository_preprocess(self->nationalityRepository);
}

void RepositoryManager_preprocessReservations(const RepositoryManager * const self) {
    
}



void RepositoryManager_preprocess(const RepositoryManager * const self) {

    FlightRepository_preprocess(self->flightRepository);
    AircraftRepository_preprocess(self->aircraftRepository);
    AirlineRepository_preprocess(self->airlineRepository);
    ReservationRepository_preprocess(self->reservationRepository);
    NationalityRepository_preprocess(self->nationalityRepository);
}























bool RepositoryManager_insertAirport(const RepositoryManager * self,
                                     const char * const        code, 
                                     const char * const        name,
                                     const char * const        city,
                                     const char * const        country,
                                     AirportType               type) {

    return false;
}


bool RepositoryManager_insertAircraft(const RepositoryManager * self,
                                      const char * const        identifier,
                                      const char * const        manufacturerName,
                                      const char * const        model,
                                      int                       year,
                                      int                       capacity) {

    // return AircraftRepository_insertAircraft(
    //     self->aircraftRepository,
    //     identifier,
    //     manufacturer,
    //     model,
    //     year,
    //     capacity);
    return false;
}



bool RepositoryManager_insertFlight(const RepositoryManager * self,
                                    const char * const        identifier,
                                    void * const              departure,
                                    void * const              actualDeparture,
                                    void * const              arrival,  
                                    void * const              actualArrival,
                                    FlightStatus              status,
                                    void * const              origin,
                                    void * const              destination,
                                    void * const              aircraft,
                                    const char * const        airline) {

    const int delay = (status == FLIGHT_STATUS_DELAYED) ?
        DateTime_diffMinutes(actualDeparture, departure)
        : 0;
    
    if (status != FLIGHT_STATUS_CANCELLED) {
        AirlineRepository_addDelay(self->airlineRepository, airline, delay);
        AircraftEntry_incrementFlightCount(aircraft);                                    
        AirportEntry_incrementDepartureCount(origin);
        AirportEntry_incrementArrivalCount(destination);
    }


    return FlightRepository_insertFlight(self->flightRepository,
        identifier,
        departure,
        actualDeparture,
        arrival,
        actualArrival,
        status,
        origin,
        destination,
        aircraft,
        airline);
}

bool RepositoryManager_insertPassenger(const RepositoryManager * self,
                                       int                       documentNumber,
                                       const char * const        firstName,
                                       const char * const        lastName,
                                       const void * const        dateOfBirth,
                                       const char * const        nationalityName) {

    const NationalityEntry * nationality = NationalityRepository_insertNationality(self->nationalityRepository, nationalityName);

    return PassengerRepository_insertPassenger(self->passengerRepository,
        documentNumber,
        firstName,
        lastName,
        dateOfBirth,
        nationality
    );
}

bool RepositoryManager_insertReservation(const RepositoryManager * self,
                                         int                       identifier,
                                         const void * const        flightA,
                                         const void * const        flightB,
                                         const void *              passenger,
                                         float                     price) {

    const NationalityEntry * nationality = PassengerEntry_getNationality(passenger);

    const AirportEntry * destA = FlightEntry_getDestination(flightA);
    NationalityRepository_addDestination(self->nationalityRepository, nationality, destA);
    
    if (flightB) {
        const AirportEntry * destB = FlightEntry_getDestination(flightB); 
        NationalityRepository_addDestination(self->nationalityRepository, nationality, destB);
    }

    return ReservationRepository_insertReservation(
        self->reservationRepository,
        identifier,
        flightA,
        flightB,
        passenger,
        price
    );
}



















char * RepositoryManager_query1(const RepositoryManager * const self, char separator, const char * const airportCode) {
    const AirportEntry * a = AirportRepository_getAirport(self->airportRepository, airportCode);
    if (!a) return strdup("\n");
    
    const ulong buffsize = 2048; 
    char * buff = malloc(buffsize);
    snprintf(buff, buffsize-1,
        "%s" "%c"
        "%s" "%c"
        "%s" "%c"
        "%s" "%c"
        "%s" "%c"
        "%d" "%c"
        "%d" "\n",
        AirportEntry_getCode(a),
        separator,
        AirportEntry_getName(a), 
        separator,
        AirportEntry_getCity(a),
        separator,
        AirportEntry_getCountry(a),
        separator,
        AirportType_toString(AirportEntry_getType(a)),
        separator,
        AirportEntry_getArrivalCount(a),
        separator,
        AirportEntry_getDepartureCount(a)
    );
    return buff;
}



char * RepositoryManager_query2(
    const RepositoryManager * const self,
    char                            separator,
    unsigned int                    maxN,
    const char * const              manufacturerName
) {

    // uint N = 0;
    // const AircraftEntry ** aircrafts = (typeof(aircrafts))AircraftRepository_mostFrequent(self->aircraftRepository, maxN, manufacturerName, &N);
    uint N = maxN;
    const AircraftEntry ** aircrafts = (typeof(aircrafts))AircraftRepository_mostFrequent(self->aircraftRepository, manufacturerName, &N);
    if (!aircrafts) { return strdup("\n"); }

    char * outBuff = NULL;
    size_t outBuffsize = 0;
    FILE * outStream = open_memstream(&outBuff, &outBuffsize);

    if (!outStream) {
        free(aircrafts);
        return strdup("Failed to create memory stream");
    }

    for (uint i = 0; i < N; i++) {
    
        fprintf(outStream,
            "%s" "%c"
            "%s" "%c"
            "%s" "%c"
            "%d" "\n",
            AircraftEntry_getIdentifier(aircrafts[i]),
            separator,
            AircraftEntry_getManufacturer(aircrafts[i]),
            separator,
            AircraftEntry_getModel(aircrafts[i]),
            separator,
            AircraftEntry_getFlightCount(aircrafts[i])
        );
    }

    fclose(outStream);
    free(aircrafts);

    return (outBuff) ? outBuff : strdup("\n");
}

char * RepositoryManager_query3(const RepositoryManager * const self, char separator, int minDate, int maxDate) {
    
    int frequency = 0;
    const AirportEntry * const a = FlightRepository_mostFrequentOrigin(self->flightRepository, minDate, maxDate, &frequency);
    if (!a) return strdup("\n");

    const ulong buffsize = 2048; 
    char * buff = malloc(buffsize);
    snprintf(buff, buffsize-1,
        "%s" "%c"
        "%s" "%c"
        "%s" "%c"
        "%s" "%c"
        "%d" "\n",
        AirportEntry_getCode(a),
        separator,
        AirportEntry_getName(a), 
        separator,
        AirportEntry_getCity(a),
        separator,
        AirportEntry_getCountry(a),
        separator,
        frequency
    );
    
    return buff;
}

char * RepositoryManager_query4(const RepositoryManager * const self, char separator, bool ranged, int minWeek, int maxWeek) {
    const PassengerEntry * p = NULL;
    int frequency = 0;
    p = (ranged) ? ReservationRepository_mostFrequentMajorSpender(self->reservationRepository, minWeek, maxWeek, &frequency)
                 : ReservationRepository_mostFrequentMajorSpenderGlobal(self->reservationRepository, &frequency);
    if (!p) return strdup("\n");

    int dobY,dobM,dobD;
    PassengerEntry_getDateOfBirth(p, &dobY, &dobM, &dobD);

    const ulong buffsize = 2048; 
    char * buff = malloc(buffsize);
    snprintf(buff, buffsize-1,
        "%09d"         "%c"  // docNr
        "%s"           "%c"  // firstName
        "%s"           "%c"  // lastName
        "%d-%02d-%02d" "%c"  // dateOfBirth
        "%s"           "%c"  // nationality
        "%d"           "\n", // frequency
        PassengerEntry_getDocumentNumber(p),
        separator,
        PassengerEntry_getFirstName(p),
        separator,
        PassengerEntry_getLastName(p),
        separator,
        dobY,dobM,dobD,
        separator,
        NationalityEntry_getName(PassengerEntry_getNationality(p)),
        separator,
        frequency
    );

    return buff;    
}


char * RepositoryManager_query5(const RepositoryManager * const self, char separator, int maxN) {
    uint N = maxN;
    const AirlineEntry ** airlines = AirlineRepository_mostDelayed(self->airlineRepository, &N);
    if (!airlines) return strdup("\n");

    char * outBuff = NULL;
    size_t outBuffsize = 0;
    FILE * outStream = open_memstream(&outBuff, &outBuffsize);

    if (!outStream) {
        free(airlines);
        return strdup("Failed to create memory stream");
    }

    for (uint i = 0; i < N; i++) {
        fprintf(outStream,
            "%s"    "%c"  // name
            "%d"    "%c"  // delayedFlightsCount
            "%.3f"  "\n", // averageDelay 
            AirlineEntry_getName(airlines[i]),
            separator,
            AirlineEntry_getDelayCount(airlines[i]),
            separator,
            AirlineEntry_getAvgDelay(airlines[i])
        );
    }

    fclose(outStream);
    free(airlines);
    
    return (outBuff) ? outBuff : strdup("\n");
}

char * RepositoryManager_query6(const RepositoryManager * const self, char separator, const char * const nationalityName) {

    const NationalityEntry * const n = NationalityRepository_getNationality(self->nationalityRepository, nationalityName);
    if (!n) return strdup("");    
    
    int frequency = 0;
    const AirportEntry * const a = NationalityRepository_getTopDestination(self->nationalityRepository, n, &frequency);
    if (!a) return strdup("\n");

    const ulong buffsize = 2048; 
    char * buff = malloc(buffsize);
    snprintf(buff, buffsize-1,
        "%s" "%c"
        "%d" "\n",
        AirportEntry_getCode(a),
        separator,
        frequency
    );

    return buff;
}

