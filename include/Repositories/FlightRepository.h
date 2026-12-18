/**
 * @file FlightRepository.h
 * @brief Flight data repository with analysis of origin frequency
 */

#ifndef FLIGHT_REPOSITORY_H
#define FLIGHT_REPOSITORY_H
#include "Datatypes.h"
#include <stdbool.h>
#include <sys/types.h>

/**
 * @brief Opaque structure representing a flight repository
 */
typedef struct FlightRepository FlightRepository;


/**
 * @brief Creates a new FlightRepository
 * 
 * Initializes a new flight repository with empty hash tables for flights
 * and date-based origin frequency tracking.
 * 
 * @param size Initial size hint for hash tables (currently unused in implementation)
 * @return Pointer to newly created FlightRepository, or NULL on allocation failure
 * @warning The caller is responsible for destroying the returned object with FlightRepository_destroy()
 */
FlightRepository * FlightRepository_new(unsigned int size);

/**
 * @brief Destroys a FlightRepository and all associated resources
 * 
 * Frees all flight entries, date-origin tracking structures, hash tables,
 * arrays, and the repository itself.
 * 
 * @param self Pointer to FlightRepository to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void FlightRepository_destroy(FlightRepository * self);

/**
 * @brief Prints all flights in the repository
 * 
 * Displays all flight entries with formatted output.
 * 
 * @param self Pointer to FlightRepository to print
 * @note Safe to call with NULL pointer (no output produced)
 */
void FlightRepository_print(FlightRepository * self);

/**
 * @brief Prepares the repository for frequency analysis queries
 * 
 * Sorts date-origin data by date in ascending order and preprocesses each
 * date's origin frequencies for efficient querying. Must be called before
 * using FlightRepository_mostFrequentOrigin().
 * 
 * @param self Pointer to FlightRepository
 * 
 * @note This is a preprocessing step, call it after all flights have been inserted
 * @note Sorts dates in ascending order using DateOrigins_compareAscendingDate
 * @note Preprocesses each date's origin frequencies sorted by frequency
 * @note Cancelled flights are not included in frequency analysis
 */
void FlightRepository_preprocess(FlightRepository * const self);       

/**
 * @brief Inserts a new flight into the repository
 * 
 * Adds a new flight entry and updates origin frequency tracking for the
 * flight's actual departure date. Cancelled flights are recorded but do not
 * affect frequency statistics.
 * 
 * @param self Pointer to FlightRepository
 * @param identifier Unique flight identifier (e.g., flight number)
 * @param departure Scheduled departure time (DateTime object)
 * @param actualDeparture Actual departure time (DateTime object)
 * @param arrival Scheduled arrival time (DateTime object)
 * @param actualArrival Actual arrival time (DateTime object)
 * @param status Flight status (ON_TIME, DELAYED, or CANCELLED)
 * @param origin Origin airport object
 * @param destination Destination airport object
 * @param aircraft Aircraft object
 * @param airline Airline name (currently unused, pass NULL)
 * @return true if insertion was successful
 * 
 * @note The identifier should be unique
 * @note Cancelled flights are stored but not included in frequency analysis
 * @note Origin frequencies are tracked by actual departure date
 * @note Airline parameter is currently unused (pass NULL)
 */
bool FlightRepository_insertFlight(FlightRepository * self, char * identifier, void * departure, void * actualDeparture, void * arrival, void * actualArrival, FlightStatus status, void * origin, void * destination, void * aircraft, char * airline);

/**
 * @brief Retrieves a flight by its identifier
 * 
 * Looks up a flight entry using its identifier as the key.
 * 
 * @param self Pointer to FlightRepository
 * @param identifier Flight identifier to look up
 * @return Pointer to FlightEntry if found, NULL otherwise
 */
const void * FlightRepository_getFlight(FlightRepository * self, char * identifier);

/**
 * @brief Finds the most frequent origin airport in a date range
 * 
 * Analyzes flights within the specified date range (inclusive) and returns
 * the airport with the highest number of departures (origin frequency).
 * Ties are broken by airport code in ascending alphabetical order.
 * 
 * @param self Pointer to FlightRepository
 * @param minDate Start date of range (inclusive, integer-packed date format)
 * @param maxDate End date of range (inclusive, integer-packed date format)
 * @param out_frequency Pointer to store the frequency count of the result
 * @return Pointer to the most frequent origin airport, or NULL if no flights in range
 * 
 * @note FlightRepository_preprocess() must be called before using this function
 * @note Uses binary search for date range lookup
 * @note Ties are broken by airport code using alphabetical order
 * @note Dates should be in integer-packed format (e.g., from DateTime_getDatePack)
 * @note Returns NULL and sets out_frequency to 0 if no flights in date range
 * @note Only non-cancelled flights are considered
 */
const void * FlightRepository_mostFrequentOrigin(const FlightRepository * const self, int minDate, int maxDate, int * out_frequency);

#endif
