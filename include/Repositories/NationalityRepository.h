/**
 * @file NationalityRepository.h
 * @brief Nationality data repository with destination preference tracking
 */

#ifndef NATIONALITY_REPOSITORY_H
#define NATIONALITY_REPOSITORY_H

/**
 * @brief Opaque structure representing a nationality repository
 */
typedef struct NationalityRepository NationalityRepository;


/**
 * @brief Creates a new NationalityRepository
 * 
 * Initializes a new nationality repository with empty hash tables for
 * nationalities and their destination tracking.
 * 
 * @return Pointer to newly created NationalityRepository
 * @warning The caller is responsible for destroying the returned object with NationalityRepository_destroy()
 */
NationalityRepository * NationalityRepository_new();

/**
 * @brief Destroys a NationalityRepository and all associated resources
 * 
 * Frees all nationality entries, destination tracking structures, hash tables,
 * and the repository itself.
 * 
 * @param self Pointer to NationalityRepository to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void NationalityRepository_destroy(NationalityRepository * self);

/**
 * @brief Inserts or retrieves a nationality entry
 * 
 * If the nationality doesn't exist, creates a new entry and initializes
 * its destination tracking. If it already exists, returns the existing entry.
 * 
 * @param self Pointer to NationalityRepository
 * @param name Nationality/country name
 * @return Pointer to NationalityEntry (existing or newly created)
 * 
 * @note Automatically creates destination tracking for new nationalities
 * @note Returns a const pointer - the entry should not be modified
 * @note The repository takes ownership of created nationality entries
 */
const void * NationalityRepository_insertNationality(const NationalityRepository * const self, const char * const name);

/**
 * @brief Retrieves a nationality by name
 * 
 * Looks up a nationality entry using its name as the key.
 * 
 * @param self Pointer to NationalityRepository
 * @param name Nationality/country name to look up
 * @return Pointer to NationalityEntry if found, NULL otherwise
 */
const void * NationalityRepository_getNationality(const NationalityRepository * const self, const char * const name);

/**
 * @brief Records a destination visit for a nationality
 * 
 * Adds a destination to the travel history for the specified nationality,
 * updating frequency counts and tracking the most popular destination.
 * 
 * @param self Pointer to NationalityRepository
 * @param nationality Nationality entry pointer (from insertNationality or getNationality)
 * @param destination Airport entry pointer representing the destination
 * 
 * @note Automatically updates the most popular destination tracking
 * @note Ties in destination frequency are broken by airport code alphabetical order
 * @note The nationality must exist in the repository (use insertNationality first)
 */
void NationalityRepository_addDestination(const NationalityRepository * const self, const void * const nationality, const void * const destination);

/**
 * @brief Gets the most popular destination for a nationality
 * 
 * Returns the destination airport with the highest frequency for the
 * specified nationality, based on recorded destination visits.
 * 
 * @param self Pointer to NationalityRepository
 * @param nationality Nationality entry pointer
 * @param[out] out_count Pointer to store the frequency count of the top destination
 * @return Pointer to the most popular AirportEntry destination, or NULL if no destinations recorded
 * 
 * @note Ties are broken by airport code in ascending alphabetical order
 * @note Returns NULL and sets out_count to 0 if no destinations recorded for this nationality
 */
const void * NationalityRepository_getTopDestination(const NationalityRepository * const self, const void * const nationality, int * const out_count);

/**
 * @brief Prints all nationalities and their most popular destinations
 * 
 * Displays all nationality entries with their corresponding most popular
 * destinations and visit counts in formatted output.
 * 
 * @param self Pointer to NationalityRepository to print
 * @note Safe to call with NULL pointer (no output produced)
 */
void NationalityRepository_print(const NationalityRepository * const self);

/**
 * @brief Preprocessing placeholder (no-op)
 * 
 * This function exists for interface consistency with other repositories
 * but performs no operation as destination tracking is updated incrementally.
 * 
 * @param self Pointer to NationalityRepository
 */
void NationalityRepository_preprocess(const NationalityRepository * const self);

#endif

