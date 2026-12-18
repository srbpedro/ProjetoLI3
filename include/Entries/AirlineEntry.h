/**
 * @file AirlineEntry.h
 * @brief Definition and interface for the AirlineEntry structure.
 */
#ifndef AIRLINE_ENTRY_H
#define AIRLINE_ENTRY_H

/**
 * @brief Opaque structure representing an airline entry
 */
typedef struct AirlineEntry AirlineEntry;

/**
 * @brief Creates a new AirlineEntry object
 * 
 * Allocates memory for a new airline entry and initializes it with the provided name.
 * Initial delay statistics are set to zero.
 * 
 * @param name Airline name (will be duplicated internally)
 * @return Pointer to newly created AirlineEntry object
 * @warning The caller is responsible for destroying the returned object with AirlineEntry_destroy()
 */
AirlineEntry * AirlineEntry_new(const char * name);

/**
 * @brief Destroys an AirlineEntry object and frees all associated resources
 * 
 * Frees the airline name string and the AirlineEntry structure itself.
 * 
 * @param self Pointer to AirlineEntry object to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void AirlineEntry_destroy(AirlineEntry * self);

/**
 * @brief Adds a delay measurement to the airline's statistics
 * 
 * Increments the delay count and adds the delay value to the running sum.
 * Does NOT automatically update the average delay - call AirlineEntry_updateAvgDelay()
 * after adding all delays to recalculate the average.
 * 
 * @param self Pointer to AirlineEntry object
 * @param delay Delay in minutes to add to the statistics
 */
void AirlineEntry_addDelay(AirlineEntry * const self, int delay);

/**
 * @brief Updates the average delay calculation
 * 
 * Recalculates the average delay based on the current sum and count,
 * rounding to 3 decimal places using floor-based rounding.
 * 
 * @param self Pointer to AirlineEntry object
 * @note Must be called after adding delays to get an updated average
 */
void AirlineEntry_updateAvgDelay(AirlineEntry * const self);

/**
 * @brief Gets the airline name
 * 
 * @param self Pointer to AirlineEntry object
 * @return Airline name string
 */
const char * AirlineEntry_getName(const AirlineEntry * const self);

/**
 * @brief Gets the calculated average delay
 * 
 * Returns the average delay rounded to 3 decimal places as calculated
 * by the last call to AirlineEntry_updateAvgDelay().
 * 
 * @param self Pointer to AirlineEntry object
 * @return Average delay in minutes (rounded to 3 decimal places)
 * @see AirlineEntry_updateAvgDelay()
 */
float AirlineEntry_getAvgDelay(const AirlineEntry * const self);

/**
 * @brief Gets the number of delay measurements
 * 
 * @param self Pointer to AirlineEntry object
 * @return Count of delay measurements added via AirlineEntry_addDelay()
 */
int AirlineEntry_getDelayCount(const AirlineEntry * const self);

/**
 * @brief Sorts an array of AirlineEntry pointers in-place
 * 
 * Sorts the array in descending order by average delay using insertion sort.
 * When average delays are equal, sorts alphabetically by airline name in ascending order.
 * 
 * @param arr Array of AirlineEntry pointers to sort
 * @param n Number of elements in the array
 * @note Modifies the input array in-place
 * @note Uses insertion sort algorithm (O(n²) worst-case)
 */
void  AirlineEntry_sorted(const AirlineEntry ** arr, unsigned int n);

#endif
