/**
 * @file FlightEntry.h
 * @brief Definition and interface for the FlightEntry structure.
 */
 
#ifndef FLIGHT_ENTRY_H
#define FLIGHT_ENTRY_H
#include "Datatypes.h"

/**
 * @brief Opaque structure representing a flight entry
 */
typedef struct FlightEntry FlightEntry;

/**
 * @brief Creates a new FlightEntry object
 * 
 * Allocates memory for a new flight entry and initializes it with the provided parameters.
 * The identifier string is duplicated internally.
 * 
 * @param identifier Unique flight identifier (e.g., flight number)
 * @param departure Scheduled departure time (DateTime object)
 * @param arrival Scheduled arrival time (DateTime object)
 * @param actualDeparture Actual departure time (DateTime object)
 * @param actualArrival Actual arrival time (DateTime object)
 * @param status Flight status (ON_TIME, DELAYED, or CANCELLED)
 * @param originAirport Pointer to origin airport object
 * @param destinationAirport Pointer to destination airport object
 * @param aircraft Pointer to aircraft object (not used in current implementation)
 * @param airline Airline name string
 * @return Pointer to newly created FlightEntry object
 * @warning The caller is responsible for destroying the returned object with FlightEntry_destroy()
 */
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
    char *             airline
);

/**
 * @brief Destroys a FlightEntry object and frees all associated resources
 * 
 * Frees the flight identifier string and all DateTime objects associated with the flight.
 * Also frees the FlightEntry structure itself.
 * 
 * @param self Pointer to FlightEntry object to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void FlightEntry_destroy(FlightEntry * self);

/**
 * @brief Prints flight information to stdout in a formatted manner
 * @param self Pointer to FlightEntry object to print
 */
void FlightEntry_print(const FlightEntry * const self);


/**
 * @brief Gets the flight identifier
 * 
 * @param self Pointer to FlightEntry object
 * @return Flight identifier string
 */
const char * FlightEntry_getIdentifier(const FlightEntry * const self);

/**
 * @brief Gets the scheduled departure time
 * 
 * @param self Pointer to FlightEntry object
 * @return Pointer to scheduled departure DateTime object
 */
const void * FlightEntry_getDeparture(const FlightEntry * const self);

/**
 * @brief Gets the scheduled arrival time
 * 
 * @param self Pointer to FlightEntry object
 * @return Pointer to scheduled arrival DateTime object
 */
const void * FlightEntry_getArrival(const FlightEntry * const self);

/**
 * @brief Gets the actual departure time
 * 
 * @param self Pointer to FlightEntry object
 * @return Pointer to actual departure DateTime object
 */
const void * FlightEntry_getActualDeparture(const FlightEntry * const self);

/**
 * @brief Gets the actual arrival time
 * 
 * @param self Pointer to FlightEntry object
 * @return Pointer to actual arrival DateTime object
 */
const void * FlightEntry_getActualArrival(const FlightEntry * const self);

/**
 * @brief Gets the origin airport
 * 
 * @param self Pointer to FlightEntry object
 * @return Pointer to origin airport object
 */
const void * FlightEntry_getOrigin(const FlightEntry * const self);

/**
 * @brief Gets the destination airport
 * 
 * @param self Pointer to FlightEntry object
 * @return Pointer to destination airport object
 */
const void * FlightEntry_getDestination(const FlightEntry * const self);

/**
 * @brief Gets the airline name
 * 
 * @param self Pointer to FlightEntry object
 * @return Airline name string
 */
const char * FlightEntry_getAirline(const FlightEntry * const self);

/**
 * @brief Gets the flight status
 * 
 * Determines the flight status based on the delayed and cancelled flags.
 * 
 * @param self Pointer to FlightEntry object
 * @return FlightStatus enum value (ON_TIME, DELAYED, or CANCELLED)
 */
FlightStatus FlightEntry_getStatus(const FlightEntry * const self);

/**
 * @brief Calculates the total delay in minutes
 * 
 * Sums the departure delay and arrival delay (if both exist) to get total delay.
 * Returns 0 if the flight is not delayed.
 * 
 * @param self Pointer to FlightEntry object
 * @return Total delay in minutes, or 0 if not delayed
 */
int FlightEntry_getDelayMinutes(const FlightEntry * const self);


/**
 * @brief Checks if the flight is cancelled
 * 
 * @param self Pointer to FlightEntry object
 * @return true if flight is cancelled, false otherwise
 */
bool FlightEntry_isCancelled(const FlightEntry * const self);

/**
 * @brief Checks if the flight is delayed
 * 
 * @param self Pointer to FlightEntry object
 * @return true if flight is delayed, false otherwise
 */
bool FlightEntry_isDelayed(const FlightEntry * const self);

#endif
