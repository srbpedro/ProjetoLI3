#include "Validation.h"
#include "Datatypes.h"
#include "FlightEntry.h"
#include "RepositoryManager.h"

#include "AirportRepository.h"
#include "AircraftRepository.h"
#include "FlightRepository.h"
#include "PassengerRepository.h"
#include "ReservationRepository.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "DataFieldIndices.h"

#define LITERAL_strlen(str) sizeof(str)-1
#define SILENT_ERRORS       true

static DateTime * today = NULL;

static const AirportRepository *     airportRepository     = NULL;
static const AircraftRepository *    aircraftRepository    = NULL; 
static const FlightRepository *      flightRepository      = NULL; 
static const PassengerRepository *   passengerRepository   = NULL;
static const ReservationRepository * reservationRepository = NULL;


static RepositoryManager * manager = NULL;

void Validation_init(RepositoryManager * repositoryManager) {
    manager               = repositoryManager;
    airportRepository     = RepositoryManager_getAirportRepository(repositoryManager);
    aircraftRepository    = RepositoryManager_getAircraftRepository(repositoryManager);
    flightRepository      = RepositoryManager_getFlightRepository(repositoryManager);
    passengerRepository   = RepositoryManager_getPassengerRepository(repositoryManager);
    reservationRepository = RepositoryManager_getReservationRepository(repositoryManager);
    today                 = DateTime_fromValues(2025, 9, 30, 23, 59);
}

void Validation_end(void) {
    manager               = NULL;
    airportRepository     = NULL;
    aircraftRepository    = NULL;
    flightRepository      = NULL;
    passengerRepository   = NULL;
    reservationRepository = NULL;
    if (today) DateTime_destroy(today);
}



























typedef enum {
    VALID_AIRPORT_OK,
    VALID_AIRPORT_ERR_CODE,
    VALID_AIRPORT_ERR_COORDS,
    VALID_AIRPORT_ERR_TYPE
} ValidationFlag_Airport;

const char * validationErrorMessages_Airport[] = {
    [VALID_AIRPORT_ERR_CODE]   = "[BAD AIRPORT: CODE]",
    [VALID_AIRPORT_ERR_COORDS] = "[BAD AIRPORT: COORDS]",
    [VALID_AIRPORT_ERR_TYPE]   = "[BAD AIRPORT: TYPE]"
};

static bool validAirportCode(char *field) {
    return field != NULL
    &&     strlen(field) == LITERAL_strlen("AAA")
    &&     isupper(field[0])
    &&     isupper(field[1])
    &&     isupper(field[2]); 
}

static bool validCoordinate(char * field, double maxAbsValue) {
    if (!field || strlen(field) > LITERAL_strlen("-DD.DDDDDDDDD"))
        return false;

    char *endptr;
    double value = strtod(field, &endptr);
    
    if(endptr == field
    || *endptr != '\0' 
    || value < -maxAbsValue 
    || value > maxAbsValue) {
        return false;
    }
        
    char *dot = strchr(field, '.');
        
    // ensure no more than 8 digits after dot 
    return (dot==NULL) 
    ||     (strlen(dot+1) <= 8);
}

bool Validation_validAirport(char ** fields) {
    AirportType type;
    ValidationFlag_Airport flag = VALID_AIRPORT_OK;

    // 1. Code must follow AAA format and be unique.
    // 2. Latitude in [-90..90], longitude in [-180..180], no more than 8 fraction digits.
    // 3. Airport type must be recognised value string.


    // 1
    if ((!validAirportCode(fields[AIRPORT_CODE]))
    ||  (AirportRepository_getAirport(airportRepository, fields[AIRPORT_CODE]) != NULL)) {
        flag = VALID_AIRPORT_ERR_CODE;
        goto error;
    }

    // 2
    if (!validCoordinate(fields[AIRPORT_LATITUDE], 90.0)
    ||  !validCoordinate(fields[AIRPORT_LONGITUDE], 180.0)) {
        flag = VALID_AIRPORT_ERR_COORDS;
        goto error;
    }

    // 3
    if (!AirportType_fromString(fields[AIRPORT_TYPE], &type)) {
        flag = VALID_AIRPORT_ERR_TYPE;
        goto error;
    }

    return AirportRepository_insertAirport(
        airportRepository,
        fields[AIRPORT_CODE],
        fields[AIRPORT_NAME],
        fields[AIRPORT_CITY],
        fields[AIRPORT_COUNTRY],
        type);

error:
    if (!SILENT_ERRORS) {
        printf("%s ", validationErrorMessages_Airport[flag]);
        printf("code='%s', "
            "name='%s', "
            "city='%s', "
            "country='%s', "
            "latitude='%s', "
            "longitude='%s', "
            "type='%s'\n",
            fields[AIRPORT_CODE],
            fields[AIRPORT_NAME],
            fields[AIRPORT_CITY], 
            fields[AIRPORT_COUNTRY],
            fields[AIRPORT_LATITUDE],
            fields[AIRPORT_LONGITUDE], 
            fields[AIRPORT_TYPE]);
    }

    return false;
}
























static bool validYear(char * field, int * out_value) {
    bool success = UnsignedInt_fromString(field, out_value);
    return success && *out_value<10000 && *out_value>999;
}

typedef enum {
    VALID_AIRCRAFT_OK,
    VALID_AIRCRAFT_ERR_YEAR,
    VALID_AIRCRAFT_ERR_CAPACITY,
    VALID_AIRCRAFT_ERR_IDENTIFIER
} ValidationFlag_Aircraft;

const char * validationErrorMessages_Aircraft[] = {
    [VALID_AIRCRAFT_ERR_YEAR]     = "[BAD AIRCRAFT: YEAR]",
    [VALID_AIRCRAFT_ERR_CAPACITY] = "[BAD AIRCRAFT: CAPACITY]",
    [VALID_AIRCRAFT_ERR_IDENTIFIER] = "[BAD AIRCRAFT: IDENTIFIER]"
};

bool Validation_validAircraft(char ** fields) {
    int year;
    int capacity;

    ValidationFlag_Aircraft flag = VALID_AIRCRAFT_OK;

    // 1. Year must be four digits.
    // 2. Capacity must be integer.
    // 3. Identifier must be unique.

    // 1
    if (!validYear(fields[AIRCRAFT_YEAR], &year)) {
        flag = VALID_AIRCRAFT_ERR_YEAR;
        goto error;
    }

    // 2
    if (!UnsignedInt_fromString(fields[AIRCRAFT_CAPACITY], &capacity)) {
        flag = VALID_AIRCRAFT_ERR_CAPACITY;
        goto error;        
    }

    // 3
    if (AircraftRepository_getAircraft(aircraftRepository, fields[AIRCRAFT_IDENTIFIER]) != NULL) {
        flag = VALID_AIRCRAFT_ERR_IDENTIFIER;
        goto error;
    }
    
    return AircraftRepository_insertAircraft(
        aircraftRepository,
        fields[AIRCRAFT_IDENTIFIER],
        fields[AIRCRAFT_MANUFACTURER],
        fields[AIRCRAFT_MODEL],
        year,
        capacity);

error:
    if (!SILENT_ERRORS) {
        printf("%s ", validationErrorMessages_Aircraft[flag]);    
        printf("identifier='%s', "
            "manufacturer='%s', "
            "model='%s', "
            "year='%s', "
            "capacity='%s'\n",
            fields[AIRCRAFT_IDENTIFIER],
            fields[AIRCRAFT_MANUFACTURER],
            fields[AIRCRAFT_MODEL],
            fields[AIRCRAFT_YEAR],
            fields[AIRCRAFT_CAPACITY]);
    }

    return false;
}


























static bool validFlightId(char * field) {
    if (!field) return false;
    
    static const uint minLen = LITERAL_strlen("AADDDDD");
    static const uint maxLen = minLen+1; 
    const uint len = strlen(field);
    
    return (len == minLen || len == maxLen) 
    &&     isupper(field[0])
    &&     isupper(field[1])  
    &&     isdigit(field[2])
    &&     isdigit(field[3])
    &&     isdigit(field[4])
    &&     isdigit(field[5])
    &&     isdigit(field[6])
    &&     ((len == maxLen) ? isdigit(field[6]) : true)
    ;
}

typedef enum {
    VALID_FLIGHT_OK,
    VALID_FLIGHT_ERR_ID,
    VALID_FLIGHT_ERR_STATUS,
    VALID_FLIGHT_ERR_AIRPORTS,
    VALID_FLIGHT_ERR_AIRPORTS_SAME,
    VALID_FLIGHT_ERR_AIRCRAFT,
    VALID_FLIGHT_ERR_SCHEDTIME,
    VALID_FLIGHT_ERR_SCHEDTIME_ORDER,
    VALID_FLIGHT_ERR_ACTUALTIME,
    VALID_FLIGHT_ERR_ACTUALTIME_ORDER,
    VALID_FLIGHT_ERR_CANCELLED_ACTUALTIME,
    VALID_FLIGHT_ERR_DELAYED_TIME_ORDER,
} ValidationFlag_Flight;

const char * validationErrorMessages_Flight[] = {
    [VALID_FLIGHT_ERR_ID]                   = "[BAD FLIGHT: ID]",
    [VALID_FLIGHT_ERR_STATUS]               = "[BAD FLIGHT: STATUS]",
    [VALID_FLIGHT_ERR_AIRPORTS]             = "[BAD FLIGHT: AIRPORTS]",
    [VALID_FLIGHT_ERR_AIRPORTS_SAME]        = "[BAD FLIGHT: AIRPORTS SAME]",
    [VALID_FLIGHT_ERR_AIRCRAFT]             = "[BAD FLIGHT: AIRCRAFT]",
    [VALID_FLIGHT_ERR_SCHEDTIME]            = "[BAD FLIGHT: SCHEDTIME]",
    [VALID_FLIGHT_ERR_SCHEDTIME_ORDER]      = "[BAD FLIGHT: SCHEDTIME ORDER]",
    [VALID_FLIGHT_ERR_ACTUALTIME]           = "[BAD FLIGHT: ACTUALTIME]",
    [VALID_FLIGHT_ERR_ACTUALTIME_ORDER]     = "[BAD FLIGHT: ACTUALTIME ORDER]",
    [VALID_FLIGHT_ERR_CANCELLED_ACTUALTIME] = "[BAD FLIGHT: CANCELLED ACTUALTIME]",
    [VALID_FLIGHT_ERR_DELAYED_TIME_ORDER]   = "[BAD FLIGHT: DELAYED TIME ORDER]"
};

bool Validation_validFlight(char ** fields) {

    FlightStatus status;
    DateTime *   departure       = NULL;
    DateTime *   arrival         = NULL;
    DateTime *   actualDeparture = NULL;
    DateTime *   actualArrival   = NULL;
    const void * origin          = NULL;
    const void * destination     = NULL;
    const void * aircraft        = NULL;
    
    ValidationFlag_Flight flag = VALID_FLIGHT_OK;

    // 1. Id must follow format and be unique.
    // 2. Status must be recognised string value.
    // 3. Origin/Dest airports must exist and be different.
    // 4. Aircraft must exist.
    // 5. Scheduled depart/arrival must follow format, not be in the future, and be well ordered
    // 6. Flights of Cancelled status need "N/A" as actual depart/arrival.
    // 7. Actual depart/arrival must follow format, yadda yadda.
    // 8. Flights of Delayed status need actual depart/arrival to surpass scheduled depart/arrival.

    // 1
    if ((!validFlightId(fields[FLIGHT_ID]))
    ||  (FlightRepository_getFlight(flightRepository, fields[FLIGHT_ID]) != NULL)) {
        flag = VALID_FLIGHT_ERR_ID;
        goto error;
    }

    // 2    
    if (!FlightStatus_fromString(fields[FLIGHT_STATUS], &status)) {
        flag = VALID_FLIGHT_ERR_STATUS;
        goto error;
    }

    // 3a
    if ((origin      = AirportRepository_getAirport(airportRepository, fields[FLIGHT_ORIGIN]))      == NULL
    ||  (destination = AirportRepository_getAirport(airportRepository, fields[FLIGHT_DESTINATION])) == NULL) {
        flag = VALID_FLIGHT_ERR_AIRPORTS;
        goto error;
    }

    // 3b
    if (origin == destination) {
        flag = VALID_FLIGHT_ERR_AIRPORTS_SAME;
        goto error;
    }

    // 4
    if ((aircraft = AircraftRepository_getAircraft(aircraftRepository, fields[FLIGHT_AIRCRAFT])) == NULL) {
        flag = VALID_FLIGHT_ERR_AIRCRAFT;
        goto error;
    }

    // 5a
    if ((departure = DateTime_fromString(fields[FLIGHT_DEPARTURE])) == NULL 
    ||  (arrival   = DateTime_fromString(fields[FLIGHT_ARRIVAL]))   == NULL) {
        flag = VALID_FLIGHT_ERR_SCHEDTIME;
        goto error;
    }

    // 5b
    if (DateTime_compare(departure, arrival) >= 0
    ||  DateTime_compare(departure, today)    > 0    
    ||  DateTime_compare(arrival, today)      > 0) {
        flag = VALID_FLIGHT_ERR_SCHEDTIME_ORDER;
        goto error;
    }
    
    // 6
    if (status == FLIGHT_STATUS_CANCELLED) {
        if (memcmp("N/A", fields[FLIGHT_ACTUAL_DEPARTURE], sizeof("N/A")) != 0
        ||  memcmp("N/A", fields[FLIGHT_ACTUAL_ARRIVAL],   sizeof("N/A")) != 0) {
            flag = VALID_FLIGHT_ERR_CANCELLED_ACTUALTIME;
            goto error;
        }

    } else {

        // 7a
        if ((actualDeparture = DateTime_fromString(fields[FLIGHT_ACTUAL_DEPARTURE])) == NULL
        ||  (actualArrival   = DateTime_fromString(fields[FLIGHT_ACTUAL_ARRIVAL]))   == NULL) {
            flag = VALID_FLIGHT_ERR_ACTUALTIME;
            goto error;
        }
        
        // 7b
        if (DateTime_compare(actualDeparture, today)          > 0
        ||  DateTime_compare(actualArrival, today)            > 0
        ||  DateTime_compare(actualDeparture, actualArrival) >= 0) {
            flag = VALID_FLIGHT_ERR_ACTUALTIME_ORDER;
            goto error;
        } 

        // 8
        if (status == FLIGHT_STATUS_DELAYED) {
            if (DateTime_compare(actualDeparture,departure) <= 0
            ||  DateTime_compare(actualArrival,arrival)     <= 0) {
                flag = VALID_FLIGHT_ERR_DELAYED_TIME_ORDER;
                goto error;
            }
        }
    }

    return RepositoryManager_insertFlight(manager,
            fields[FLIGHT_ID],
            departure,
            actualDeparture,
            arrival,
            actualArrival,
            status,
            origin,
            destination,
            aircraft,
            fields[FLIGHT_AIRLINE]);

error:
    DateTime_destroy(departure);
    DateTime_destroy(arrival);
    DateTime_destroy(actualDeparture);
    DateTime_destroy(actualArrival);
    
    if (!SILENT_ERRORS) {
        printf("%s ", validationErrorMessages_Flight[flag]);
        printf("id='%s', "
            "status='%s', "
            "origin='%s', "
            "destination='%s', "
            "aircraft='%s', "
            "departure='%s', "
            "arrival='%s', "
            "actual_departure='%s', "
            "actual_arrival='%s'\n",
            fields[FLIGHT_ID],
            fields[FLIGHT_STATUS],
            fields[FLIGHT_ORIGIN], 
            fields[FLIGHT_DESTINATION],
            fields[FLIGHT_AIRCRAFT],
            fields[FLIGHT_DEPARTURE],
            fields[FLIGHT_ARRIVAL],
            fields[FLIGHT_ACTUAL_DEPARTURE],
            fields[FLIGHT_ACTUAL_ARRIVAL]);
    }    

    return false;    
}


























static bool validDocumentNumber(char * field, int * out_docNr) {
    if (!field || strlen(field) != 9)
        return false;
    
    return UnsignedInt_fromString(field, out_docNr);
}

static bool validEmail(char *field) {
    if (!field) return false;
    
    char *at = strchr(field, '@');
    if (!at || at == field) return false; // no @ or @ at start
    
    // validate username (before @) //

    char * username = field;
    for (char *p = username; p < at; p++) {
        if (!islower(*p) && !isdigit(*p) && *p != '.') {
            return false;
        }
    }
    
    // validate domain (after @) //

    char * domain = at + 1;
    if (*domain == '\0') {
        return false; 
    }
    
    char * dot = strchr(domain, '.');
    if (!dot || dot == domain || *(dot + 1) == '\0') {
        return false;
    }
    
    // validate domain lstring (between @ and .) //
    
    for (char * p = domain; p < dot; p++) {
        if (!islower(*p)) return false;
    }
    
    // validate domain rstring (after .) //

    char *rstring = dot + 1;
    size_t rlen = strlen(rstring);
    if (rlen<2 || rlen>3) return false;
    
    for (char * p = rstring; *p != '\0' ; p++) {
        if (!islower(*p)) return false;
    }
    
    return true;
}

typedef enum {
    VALID_PASSENGER_OK,
    VALID_PASSENGER_ERR_DOCNUMBER,
    VALID_PASSENGER_ERR_DATE_OF_BIRTH,
    VALID_PASSENGER_ERR_GENDER,
    VALID_PASSENGER_ERR_EMAIL
} ValidationFlag_Passenger;

const char * validationErrorMessages_Passenger[] = {
    [VALID_PASSENGER_ERR_DOCNUMBER]     = "[BAD PASSENGER: DOCNUMBER]",
    [VALID_PASSENGER_ERR_DATE_OF_BIRTH] = "[BAD PASSENGER: DATE OF BIRTH]",
    [VALID_PASSENGER_ERR_GENDER]        = "[BAD PASSENGER: GENDER]",
    [VALID_PASSENGER_ERR_EMAIL]         = "[BAD PASSENGER: EMAIL]",
};

bool Validation_validPassenger(char ** fields) {
    
    Date *   dateOfBirth = NULL;
    int      documentNumber;
    Gender   gender;

    ValidationFlag_Passenger flag = VALID_PASSENGER_OK;
    
    // 1. Document number must be unique 9-digit string.
    // 2. Date of birth must follow date format.
    // 3. Gender must be M/F/O.
    // 4. Email must follow specified format.

    // 1a
    if ((!validDocumentNumber(fields[PASSENGER_DOCUMENT_NR], &documentNumber))) {
        flag = VALID_PASSENGER_ERR_DOCNUMBER;
        goto error;
    }

    // 1b
    if (PassengerRepository_getPassenger(passengerRepository, documentNumber) != NULL) {
        flag = VALID_PASSENGER_ERR_DOCNUMBER;
        goto error;
    }

    // 2
    if ((dateOfBirth = Date_fromString(fields[PASSENGER_DATE_OF_BIRTH])) == NULL) {
        flag = VALID_PASSENGER_ERR_DATE_OF_BIRTH;
        goto error;
    }

    // 3
    if (!Gender_fromString(fields[PASSENGER_GENDER], &gender)) {
        flag = VALID_PASSENGER_ERR_GENDER;
        goto error;
    }

    // 4
    if (!validEmail(fields[PASSENGER_EMAIL])) {
        flag = VALID_PASSENGER_ERR_EMAIL;
        goto error;
    }
    
    return RepositoryManager_insertPassenger(manager,
        documentNumber,
        fields[PASSENGER_FIRST_NAME],
        fields[PASSENGER_LAST_NAME],
        dateOfBirth,
        fields[PASSENGER_NATIONALITY]);

error:
    if (dateOfBirth) Date_destroy(dateOfBirth);

    if (!SILENT_ERRORS) {
        printf("%s ", validationErrorMessages_Passenger[flag]);
        printf("docNr='%s', "
            "first_name='%s', "
            "last_name='%s', "
            "dob='%s', "
            "nationality='%s', "
            "gender='%s', "
            "email='%s', "
            "phone='%s', "
            "address='%s'\n",
            fields[PASSENGER_DOCUMENT_NR],
            fields[PASSENGER_FIRST_NAME],
            fields[PASSENGER_LAST_NAME],
            fields[PASSENGER_DATE_OF_BIRTH],
            fields[PASSENGER_NATIONALITY],
            fields[PASSENGER_GENDER],
            fields[PASSENGER_EMAIL],
            fields[PASSENGER_PHONE],
            fields[PASSENGER_ADDRESS]);
    }

    return false;    
}






















static bool parseList(char * field, int maxElems, char ** out_elems, int * out_elemCount) {
    if (!field || maxElems <= 0 || !out_elems) {
        return false;
    }
    
    // initialize output array
    for (int i = 0; i < maxElems; i++) {
        out_elems[i] = NULL;
    }
    
    char * ptr = field;
    int elemCount = 0;
    
    // skip opening bracket and whitespace
    while (*ptr && (*ptr == '[' || *ptr == ' ')) {
        ptr++;
    }
    
    // parse elements
    while (*ptr && *ptr != ']' && elemCount < maxElems) {
        
        // skip whitespace and commas
        while (*ptr && (*ptr == ' ' || *ptr == ',')) {
            ptr++;
        }
        
        // check for closing bracket
        if (*ptr == ']' || !*ptr) {
            break;
        }
        
        // expect opening quote
        if (*ptr != '\'') {
            return false;
        }
        ptr++;
        
        // save start of element content
        char * start = ptr;
        
        // find end of element (rquote)
        while (*ptr && *ptr != '\'' && *ptr != ']') {
            ptr++;
        }
        
        // ensure we found rquote before list end
        if (*ptr != '\'') {
            return false;
        }
        
        // point to element starting position
        int elemLen = ptr - start;
        out_elems[elemCount] = start;
        out_elems[elemCount][elemLen] = '\0';
        elemCount++;
        
        // skip rquote
        ptr++; 
        
        // skip whitespace after element
        while (*ptr && *ptr == ' ') {
            ptr++;
        }
    }
    
    // check for closing bracket
    if (*ptr != ']') {
        return false;
    }
    
    // skip whitespace beyond closing bracket
    ptr++;
    while (*ptr && *ptr == ' ') {
        ptr++;
    }

    // found non-whitespace beyond closing bracket  
    if (*ptr) {
        return false;
    }
    
    *out_elemCount = elemCount;

    return true;
}

static bool validReservationFlights(char * field, void ** out_flightA, void ** out_flightB) {
    if (!field || !out_flightA || !out_flightB) {
        return false;
    }

    char * flightIds[2] = {0};
    int flightCount = -1;
    if (!parseList(field, 2, flightIds, &flightCount)) {
        return false;
    }

    if (flightCount < 1) {
        return false;
    }

    if ((*out_flightA = FlightRepository_getFlight(flightRepository, flightIds[0])) == NULL) {
        return false;
    }

    if (flightCount > 1
    && (*out_flightB = FlightRepository_getFlight(flightRepository, flightIds[1])) == NULL) {
            return false;
    }

    return true;
}

static bool validReservationPassenger(char * field, void ** out_passenger) {
    if (!field || !out_passenger) {
        return false;
    }

    int documentNumber;
    if (!UnsignedInt_fromString(field, &documentNumber)) {
        return false;
    }

    if ((*out_passenger = PassengerRepository_getPassenger(passengerRepository, documentNumber)) == NULL) {
        return false;
    }

    return true;
}

static bool validReservationId(char * field, int * out_identifier) {
    if (strlen(field) != LITERAL_strlen("RDDDDDDDDD")) {
        return false;
    }

    return UnsignedInt_fromString(field+1, out_identifier);
}

typedef enum {
    VALID_RESERVATION_OK,
    VALID_RESERVATION_ERR_ID,
    VALID_RESERVATION_ERR_DOCNUMBER,
    VALID_RESERVATION_ERR_FLIGHTS,
    VALID_RESERVATION_ERR_FLIGHTS_DISCONNECTED,
    VALID_RESERVATION_ERR_PRICE,
} ValidationFlag_Reservation;

const char * validationErrorMessages_Reservation[] = {
    [VALID_RESERVATION_ERR_ID]                   = "[BAD RESERVATION: ID]", 
    [VALID_RESERVATION_ERR_DOCNUMBER]            = "[BAD RESERVATION: DOCNUMBER]", 
    [VALID_RESERVATION_ERR_FLIGHTS]              = "[BAD RESERVATION: FLIGHTS]", 
    [VALID_RESERVATION_ERR_FLIGHTS_DISCONNECTED] = "[BAD RESERVATION: FLIGHTS DISCONNECTED]", 
    [VALID_RESERVATION_ERR_PRICE]                = "[BAD RESERVATION: PRICE]", 
};

bool Validation_validReservation(char ** fields) {

    void * flightA   = NULL;
    void * flightB   = NULL;
    void * passenger = NULL;
    int    identifier = -1;
    float  price;

    ValidationFlag_Reservation flag = VALID_RESERVATION_OK;

    // 1. Identifier must be formatted as 'R[0-9]{9}' and unique.
    // 2. One or two (existing) flight ids must be listed.
    // 3. If two flights, then they must be connected: destinationA == originB.
    // 4. Document number must be of existing passenger.
    // 5. Price must be a valid quantity.

    // 1a
    if (!validReservationId(fields[RESERVATION_ID], &identifier)) {
        flag = VALID_RESERVATION_ERR_ID;
        goto error;
    }
    
    // 1b
    if (ReservationRepository_getReservation(reservationRepository, identifier) != NULL) {
        flag = VALID_RESERVATION_ERR_ID;
        goto error;
    }

    // 2
    if (!validReservationFlights(fields[RESERVATION_FLIGHT_IDS], &flightA, &flightB)) {
        flag = VALID_RESERVATION_ERR_FLIGHTS;
        goto error;
    }
    
    // 3
    if (flightB != NULL
    &&  FlightEntry_getDestination(flightA) != FlightEntry_getOrigin(flightB)) {
        flag = VALID_RESERVATION_ERR_FLIGHTS_DISCONNECTED;
        goto error;  
    }

    // 4
    if (!validReservationPassenger(fields[RESERVATION_DOCUMENT_NR], &passenger)) {
        flag = VALID_RESERVATION_ERR_DOCNUMBER;
        goto error;
    }
    
    // 5
    if (!UnsignedFloat_fromString(fields[RESERVATION_PRICE], &price)) {
        flag = VALID_RESERVATION_ERR_PRICE;
        goto error; 
    }

    return RepositoryManager_insertReservation(
        manager,
        identifier,
        flightA,
        flightB,
        passenger,
        price
    );
    return true;

error:
    if (!SILENT_ERRORS) {
        printf("%s", validationErrorMessages_Reservation[flag]);
        printf(" id='%s', flight_ids='%s', docnr='%s', seat='%s', "
            "price='%s', extra_luggage='%s', priority_boarding='%s', qr_code='%.5s'\n",
            fields[RESERVATION_ID],
            fields[RESERVATION_FLIGHT_IDS],
            fields[RESERVATION_DOCUMENT_NR],
            fields[RESERVATION_SEAT],
            fields[RESERVATION_PRICE],
            fields[RESERVATION_EXTRA_LUGGAGE],
            fields[RESERVATION_PRIORITY_BOARDING],
            fields[RESERVATION_QRCODE]);
    }

    return false;    
}
