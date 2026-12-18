/**
 * @file RepositoryManager.h
 * @brief Reservation data repository with passenger expenditure analysis
 */

#ifndef RESERVATION_REPOSITORY_H
#define RESERVATION_REPOSITORY_H
#include <stdbool.h>

/**
* @brief Opaque structure representing a reservation repository
*/
typedef struct ReservationRepository ReservationRepository;


/**
 * @brief Creates a new ReservationRepository
 * 
 * Initializes a new reservation repository with empty hash tables for
 * reservations and weekly expenditure analysis.
 * 
 * @param size Initial size hint for hash tables (currently unused in implementation)
 * @return Pointer to newly created ReservationRepository, or NULL on allocation failure
 * @warning The caller is responsible for destroying the returned object with ReservationRepository_destroy()
 */
ReservationRepository * ReservationRepository_new(unsigned int size);

/**
 * @brief Destroys a ReservationRepository and all associated resources
 * 
 * Frees all reservation entries, weekly expenditure tracking structures,
 * hash tables, arrays, and the repository itself.
 * 
 * @param self Pointer to ReservationRepository to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void ReservationRepository_destroy(ReservationRepository * self);                

/**
 * @brief Prints repository statistics and weekly spender analysis
 * 
 * Displays the global most frequent major spender and detailed weekly
 * expenditure analysis for all weeks in the repository.
 * 
 * @param self Pointer to ReservationRepository to print
 * @note Requires ReservationRepository_preprocess() to be called first
 */
void ReservationRepository_print(const ReservationRepository * const self);                

/**
 * @brief Inserts a new reservation into the repository
 * 
 * Creates a new reservation entry and updates weekly expenditure tracking
 * for the passenger based on the flight's departure week and reservation price.
 * 
 * @param self Pointer to ReservationRepository
 * @param identifier Unique reservation identifier
 * @param flightA First flight in reservation (used for week calculation)
 * @param flightB Second flight in reservation (currently unused)
 * @param passenger Passenger entry pointer
 * @param price Reservation price (contributes to passenger expenditure)
 * @return true if insertion was successful
 * 
 * @note Uses flightA's departure date to determine the week for expenditure tracking
 * @note FlightB parameter is currently unused
 * @note The repository takes ownership of the reservation entry
 * @note Automatically updates weekly expenditure statistics
 */
bool ReservationRepository_insertReservation(ReservationRepository * self, int identifier, const void * const flightA, const void * const flightB, const void * const passenger, float price);

/**
 * @brief Retrieves a reservation by identifier
 * 
 * Looks up a reservation entry using the identifier as the key.
 * 
 * @param self Pointer to ReservationRepository
 * @param identifier Reservation identifier to look up
 * @return Pointer to ReservationEntry if found, NULL otherwise
 */
const void * ReservationRepository_getReservation(const ReservationRepository * const self, int identifier);

/**
 * @brief Prepares the repository for spender analysis queries
 * 
 * Processes weekly expenditure data to identify major spenders for each week,
 * sorts weeks chronologically, and calculates the global most frequent major spender.
 * Must be called before using analysis functions.
 * 
 * @param self Pointer to ReservationRepository
 * 
 * @note This is a preprocessing step - call after all reservations have been inserted
 * @note Sorts weeks in ascending order for efficient range queries
 * @note Identifies top 10 spenders for each week based on total expenditure
 * @note Calculates global most frequent major spender across all weeks
 */
void ReservationRepository_preprocess(ReservationRepository * const self);

/**
 * @brief Finds the most frequent major spender in a week range
 * 
 * Analyzes major spenders across the specified week range (inclusive) and returns
 * the passenger who appears most frequently in weekly top spender lists.
 * Ties are broken by document number in ascending order.
 * 
 * @param self Pointer to ReservationRepository
 * @param minWeek Start week of range (inclusive)
 * @param maxWeek End week of range (inclusive)
 * @param out_frequency Pointer to store the frequency count of the result
 * @return Pointer to the most frequent major passenger, or NULL if no data in range
 * 
 * @note ReservationRepository_preprocess() must be called before using this function
 * @note Uses binary search for efficient week range lookup (O(log n))
 * @note Ties are broken by document number using ascending order
 * @note Only considers passengers in each week's top 10 spenders list
 * @note Returns NULL and sets out_frequency to 0 if no data in week range
 */
const void * ReservationRepository_mostFrequentMajorSpender(const ReservationRepository * const self, int minWeek, int maxWeek, int * out_frequency);

/**
 * @brief Gets the global most frequent major spender
 * 
 * Returns the passenger who appears most frequently in weekly top spender lists
 * across all weeks in the repository.
 * 
 * @param self Pointer to ReservationRepository
 * @param out_frequency Pointer to store the frequency count
 * @return Pointer to the global most frequent major passenger
 * 
 * @note ReservationRepository_preprocess() must be called before using this function
 * @note Calculated during preprocessing and cached for efficient access
 * @note Ties are broken by document number in ascending order
 */
const void * ReservationRepository_mostFrequentMajorSpenderGlobal(const ReservationRepository * const self, int * out_frequency);

#endif
