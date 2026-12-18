/**
 * @file AircraftRepository.h
 * @brief Aircraft data repository with flight frequency tracking
 */

#ifndef AIRCRAFT_REPOSITORY_H
#define AIRCRAFT_REPOSITORY_H
#include <stdbool.h>
#include <sys/types.h>

/**
 * @brief Opaque structure representing an aircraft repository
 */
typedef struct AircraftRepository AircraftRepository;

/**
 * @brief Creates a new AircraftRepository
 * 
 * Initializes a new aircraft repository with empty hash tables for aircraft,
 * manufacturers, models, and manufacturer-specific aircraft groupings.
 * 
 * @param size Initial size hint for hash tables (currently unused in implementation)
 * @return Pointer to newly created AircraftRepository
 * @warning The caller is responsible for destroying the returned object with AircraftRepository_destroy()
 */
AircraftRepository * AircraftRepository_new(unsigned int size);

/**
 * @brief Destroys an AircraftRepository and all associated resources
 * 
 * Frees all aircraft entries, deduplicated strings, hash tables, arrays, and the repository itself.
 * 
 * @param self Pointer to AircraftRepository to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void AircraftRepository_destroy(AircraftRepository * self);                

/**
 * @brief Prints all aircraft in the repository grouped by manufacturer
 * 
 * Displays all aircraft entries organized by manufacturer with formatted output,
 * including counts for each manufacturer and total repository statistics.
 * 
 * @param self Pointer to AircraftRepository to print
 */
void AircraftRepository_printAll(AircraftRepository * self);

/**
 * @brief Inserts a new aircraft into the repository
 * 
 * Adds a new aircraft entry with automatic deduplication of manufacturer and model strings.
 * Manufacturer and model strings are shared between aircraft entries to save memory.
 * Aircraft are automatically added to manufacturer-specific groupings.
 * 
 * @param self Pointer to AircraftRepository
 * @param identifier Aircraft registration identifier (unique key, e.g., "N12345")
 * @param manufacturer Aircraft manufacturer
 * @param model Aircraft model
 * @param year Manufacturing year
 * @param capacity Passenger capacity
 * @return true if insertion was successful, false on failure
 * 
 * @note The identifier must be unique
 * @note Manufacturer and model strings are deduplicated and shared internally
 * @note Aircraft are automatically added to manufacturer-specific groupings
 */
bool AircraftRepository_insertAircraft(AircraftRepository * self, char * identifier, char * manufacturer, char * model, int year, int capacity);


/**
 * @brief Records a flight for a specific aircraft
 * 
 * Increments the flight count for the aircraft with the given identifier,
 * which affects its position in frequency-based rankings.
 * 
 * @param self Pointer to AircraftRepository
 * @param identifier Aircraft registration identifier
 * 
 * @note Must be called before AircraftRepository_preprocess() for flight counts to be considered
 * @note Has no effect if identifier doesn't exist in repository
 */
void AircraftRepository_addFlight(const AircraftRepository * const self, const char * const identifier);

/**
 * @brief Retrieves an aircraft by its identifier
 * 
 * Looks up an aircraft entry using its registration identifier as the key.
 * 
 * @param self Pointer to AircraftRepository
 * @param identifier Aircraft registration identifier to look up
 * @return Pointer to AircraftEntry if found, NULL otherwise
 */
void * AircraftRepository_getAircraft(const AircraftRepository * const self, const char * const identifier);



/**
 * @brief Prepares the repository for frequency-based queries
 * 
 * Sorts aircraft by flight count in descending order for efficient retrieval
 * of most frequently used aircraft. Must be called before using
 * AircraftRepository_mostFrequent().
 * 
 * @param self Pointer to AircraftRepository
 * 
 * @note This is a preprocessing step - call after all flights have been added
 * @note Sorts both the global aircraft list and manufacturer-specific groupings
 * @note Uses AircraftEntry_compareHighestFlightCount for sorting
 */
void AircraftRepository_preprocess(AircraftRepository * const self);

/**
 * @brief Retrieves the most frequently used aircraft
 * 
 * Returns an array of the N most frequently used aircraft, either globally
 * or filtered by a specific manufacturer. Aircraft are sorted by flight count
 * in descending order.
 * 
 * @param self Pointer to AircraftRepository
 * @param manufacturer Manufacturer name to filter by, or NULL/empty string for global query
 * @param out_N Input: maximum number of aircraft to return. Output: actual number returned
 * @return Array of const pointers to AircraftEntry objects, or NULL if no aircraft found
 * 
 * @note AircraftRepository_preprocess() must be called before using this function
 * @note The returned array is dynamically allocated and must be freed by the caller
 * @note out_N is updated to reflect the actual number of aircraft returned (may be less than requested)
 * @note If manufacturer is specified but doesn't exist, returns NULL with out_N set to 0
 * @note Returns const pointers - aircraft entries should not be modified
 */
const void ** AircraftRepository_mostFrequent(const AircraftRepository * const self, const char * const manufacturer, uint * const out_N);

#endif
