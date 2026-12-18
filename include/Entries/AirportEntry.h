/**
 * @file AirportEntry.h
 * @brief Definition and interface for the AircraftEntry structure.
 */

#ifndef AIRPORT_ENTRY_H
#define AIRPORT_ENTRY_H
#include "Datatypes.h"

/**
 * @brief Opaque structure representing an airport entry
 */
typedef struct AirportEntry AirportEntry;

/**
 * @brief Creates a new AirportEntry with the specified data
 * 
 * Allocates memory for a new AirportEntry and initializes it with the
 * provided parameters. The code and name strings are duplicated internally,
 * while city and country are stored as references (not owned by the entry).
 * Arrival and departure counts are initialized to zero.
 * 
 * @param code Airport IATA code
 * @param name Full airport name
 * @param city City where airport is located
 * @param country Country where airport is located
 * @param type Airport type classification
 * @return Pointer to newly created AirportEntry, or NULL if allocation fails
 * 
 * @note The caller is responsible for freeing the returned AirportEntry
 *       using AirportEntry_destroy()
 * @warning The city and country parameters are stored as references, not copies.
 *          These strings must remain valid for the lifetime of the AirportEntry.
 */
AirportEntry * AirportEntry_new(const char * const code, const char * const name, const char * const city, const char * const country, AirportType type);

/**
 * @brief Destroys an AirportEntry and frees all associated resources
 * 
 * Deallocates the memory used by the AirportEntry structure and its
 * internally owned strings (code and name). Safe to call with NULL.
 * 
 * @param self AirportEntry to destroy
 */
void AirportEntry_destroy(AirportEntry * self);

/**
 * @brief Gets the airport code
 * 
 * @param self AirportEntry to query
 * @return Airport IATA code (3 character string)
 */
const char * AirportEntry_getCode(const AirportEntry * const self);

/**
 * @brief Gets the airport name
 * 
 * @param self AirportEntry to query
 * @return Full airport name
 */
const char * AirportEntry_getName(const AirportEntry * const self);

/**
 * @brief Gets the city where the airport is located
 * 
 * @param self AirportEntry to query
 * @return City name (reference, not owned by AirportEntry)
 */
const char * AirportEntry_getCity(const AirportEntry * const self);

/**
 * @brief Gets the country where the airport is located
 * 
 * @param self AirportEntry to query
 * @return Country name (reference, not owned by AirportEntry)
 */
const char * AirportEntry_getCountry(const AirportEntry * const self);

/**
 * @brief Gets the airport type classification
 * 
 * @param self AirportEntry to query
 * @return AirportType enumeration value
 */
AirportType AirportEntry_getType(const AirportEntry * const self);

/**
 * @brief Gets the arrival count
 * 
 * @param self AirportEntry to query
 * @return Number of arrivals recorded at this airport
 */
int AirportEntry_getArrivalCount(const AirportEntry * const self);

/**
 * @brief Gets the departure count
 * 
 * @param self AirportEntry to query
 * @return Number of departures recorded from this airport
 */
int AirportEntry_getDepartureCount(const AirportEntry * const self);

/**
 * @brief Increments the arrival count by one
 * 
 * Safe to call with NULL (no operation performed).
 * 
 * @param self AirportEntry to modify
 */
void AirportEntry_incrementArrivalCount(AirportEntry * const self);

/**
 * @brief Increments the departure count by one
 * 
 * Safe to call with NULL (no operation performed).
 * 
 * @param self AirportEntry to modify
 */
void AirportEntry_incrementDepartureCount(AirportEntry * const self);

/**
 * @brief Comparison function for sorting AirportEntry pointers by lowest airport code
 * 
 * Designed for use with qsort() and similar functions. Compares two AirportEntry
 * pointers based on their 3-character airport codes using memcmp().
 * 
 * @param self Pointer to first AirportEntry pointer (const void* for qsort compatibility)
 * @param other Pointer to second AirportEntry pointer (const void* for qsort compatibility)
 * @return <0 if self < other, 0 if equal, >0 if self > other
 * 
 * @note This function compares AirportEntry pointers, not AirportEntry objects directly.
 *       Usage: qsort(array, n, sizeof(AirportEntry*), AirportEntry_compareLowestCode);
 */
int AirportEntry_compareLowestCode(const void * self, const void * other);

/**
 * @brief Comparison function for sorting AirportEntry pointers by highest departure count
 * 
 * Designed for use with qsort() and similar functions. Primary sort is descending
 * by departure count; secondary sort is ascending by airport code for equal counts.
 * 
 * @param self Pointer to first AirportEntry pointer (const void* for qsort compatibility)
 * @param other Pointer to second AirportEntry pointer (const void* for qsort compatibility)
 * @return <0 if self should come before other, 0 if equal, >0 if self should come after other
 * 
 * @note This function compares AirportEntry pointers, not AirportEntry objects directly.
 *       Returns negative values when self has higher departure count than other.
 *       Usage: qsort(array, n, sizeof(AirportEntry*), AirportEntry_compareHighestDepartureCount);
 */
int AirportEntry_compareHighestDepartureCount(const void * self, const void * other);

/**
 * @brief Prints aircraft information to standard output.
 * @param self Pointer to the AircraftEntry to print.
 *             If NULL, function returns without output.
 */
void AirportEntry_print(const AirportEntry * const self);

#endif
