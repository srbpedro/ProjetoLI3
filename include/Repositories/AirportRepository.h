/**
 * @file AirportRepository.h
 * @brief Airport data repository
 */

#ifndef AIRPORT_REPOSITORY_H
#define AIRPORT_REPOSITORY_H
#include "Datatypes.h"
#include <stdbool.h>
#include <sys/types.h>

/**
 * @brief Opaque structure representing an airport repository
 */
typedef struct AirportRepository AirportRepository;

/**
 * @brief Creates a new AirportRepository
 * 
 * Initializes a new airport repository with empty hash tables for airports,
 * cities, and countries.
 * 
 * @param size Initial size hint for hash tables (currently unused in implementation)
 * @return Pointer to newly created AirportRepository, or NULL on allocation failure
 * @warning The caller is responsible for destroying the returned object with AirportRepository_destroy()
 */
AirportRepository * AirportRepository_new(unsigned int size);


/**
 * @brief Destroys an AirportRepository and all associated resources
 * 
 * Frees all airport entries, deduplicated strings, hash tables, and the repository itself.
 * 
 * @param self Pointer to AirportRepository to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void AirportRepository_destroy(AirportRepository * self);                

/**
 * @brief Prints all airports in the repository
 * 
 * Displays all airport entries in the repository with formatted output.
 * 
 * @param self Pointer to AirportRepository to print
 * @note Safe to call with NULL pointer (no output produced)
 */
void AirportRepository_print(AirportRepository * self);

/**
 * @brief Inserts a new airport into the repository
 * 
 * Adds a new airport entry with automatic deduplication of city and country strings.
 * City and country strings are shared between airport entries to save memory.
 * 
 * @param self Pointer to AirportRepository
 * @param code Airport IATA code (unique key, e.g., "JFK")
 * @param name Airport name
 * @param city Airport city
 * @param country Airport country
 * @param type Airport type
 * @return true if insertion was successful, false if airport with given code already exists
 * 
 * @note The code must be unique - duplicate codes will be rejected
 * @note City and country strings are deduplicated and shared internally
 */
bool AirportRepository_insertAirport(AirportRepository * self, char * code, char * name, char * city, char * country, AirportType type);

/**
 * @brief Retrieves an airport by its code
 * 
 * Looks up an airport entry using its IATA code as the key.
 * 
 * @param self Pointer to AirportRepository
 * @param code Airport IATA code to look up
 * @return Pointer to AirportEntry if found, NULL otherwise
 * @note The returned pointer should be treated as const - do not modify
 */
const void * AirportRepository_getAirport(const AirportRepository * self, char * code);

#endif
