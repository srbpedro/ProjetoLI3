/**
 * @file AirlineRepository.h
 * @brief Airline repository with delay stats tracking
 */

#ifndef AIRLINE_REPOSITORY_H
#define AIRLINE_REPOSITORY_H

/**
 * @brief Opaque structure representing an airline repository
 */
typedef struct AirlineRepository AirlineRepository;

/**
 * @brief Creates a new AirlineRepository
 * 
 * Initializes a new airline repository with an empty hash table for storing airline entries.
 * 
 * @return Pointer to newly created AirlineRepository
 * @warning The caller is responsible for destroying the returned object with AirlineRepository_destroy()
 */
AirlineRepository * AirlineRepository_new();

/**
 * @brief Destroys an AirlineRepository and all associated resources
 * 
 * @param self Pointer to AirlineRepository to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void AirlineRepository_destroy(AirlineRepository * self);

/**
 * @brief Adds a delay measurement for an airline
 * 
 * Records a delay for the specified airline. If the airline doesn't exist in the repository,
 * a new entry is created automatically. Only positive delays are recorded.
 * 
 * @param self Pointer to AirlineRepository
 * @param name Airline name (used as key)
 * @param delay Delay in minutes to record (positive values only)
 * 
 * @note Creates a new airline entry if the airline doesn't exist
 * @note Only positive delay values are recorded (delay > 0)
 * @note Does not update average delay calculations - call AirlineRepository_preprocess() for that
 */
void AirlineRepository_addDelay(AirlineRepository * const self, const char * name, int delay);

/**
 * @brief Retrieves the most delayed airlines
 * 
 * Returns an array of the N most delayed airlines, sorted by average delay in descending order.
 * Airlines with equal average delays are sorted alphabetically by name in ascending order.
 * 
 * @param self Pointer to AirlineRepository
 * @param maxN Input: maximum number of airlines to return. Output: actual number returned
 * @return Array of const pointers to AirlineEntry objects, or NULL if no airlines or not preprocessed
 * 
 * @note AirlineRepository_preprocess() must be called before using this function
 * @note The returned array is dynamically allocated and must be freed by the caller
 * @note maxN is updated to reflect the actual number of airlines returned (may be less than requested)
 * @note Returns NULL if repository is empty or preprocess() hasn't been called
 * @note Sorting order: descending by average delay, ascending by name for ties
 */
const void ** AirlineRepository_mostDelayed(const AirlineRepository * const self, unsigned int * const maxN);

/**
 * @brief Prepares the repository for delay-based queries
 * 
 * Calculates average delays for all airlines and sorts them by average delay in descending order.
 * Must be called before using AirlineRepository_mostDelayed().
 * 
 * @param self Pointer to AirlineRepository
 * 
 * @note This is a preprocessing step - call after all delays have been added
 * @note Calculates average delays using AirlineEntry_updateAvgDelay()
 * @note Sorts airlines using AirlineEntry_sorted()
 * @note Average delays are rounded to 3 decimal places
 */
void AirlineRepository_preprocess(AirlineRepository * const self);

#endif
