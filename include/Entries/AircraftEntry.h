/**
 * @file AircraftEntry.h
 * @brief Definition and interface for the AircraftEntry structure.
 */

#ifndef AIRCRAFT_ENTRY_H
#define AIRCRAFT_ENTRY_H

/**
 * @brief Opaque structure representing an aircraft entry
 */
typedef struct AircraftEntry AircraftEntry;


/**
 * @brief Creates a new AircraftEntry instance.
 * 
 * Allocates memory for a new AircraftEntry and initializes its fields.
 * The identifier string is duplicated, while manufacturer and model
 * pointers are stored directly (caller retains ownership).
 * 
 * @param identifier Unique aircraft identifier (e.g., tail number).
 *                   Will be duplicated internally.
 * @param manufacturer Aircraft manufacturer name (e.g., "Boeing").
 *                     Stored as direct pointer - must remain valid.
 * @param model Aircraft model designation (e.g., "737-800").
 *              Stored as direct pointer - must remain valid.
 * @param year Year of manufacture.
 * @param capacity Passenger capacity.
 * @return Pointer to newly created AircraftEntry, or NULL if allocation fails.
 */
AircraftEntry * AircraftEntry_new(const char * const identifier, const char * const manufacturer, const char * const model, int year, int capacity);

/**
 * @brief Destroys an AircraftEntry instance.
 * 
 * Frees all memory associated with the AircraftEntry, including the
 * duplicated identifier string.
 * 
 * @param self Pointer to the AircraftEntry to destroy.
 *             Safe to pass NULL.
 */
void AircraftEntry_destroy(AircraftEntry * self);

/**
 * @brief Prints aircraft information to standard output.
 * @param self Pointer to the AircraftEntry to print.
 *             If NULL, function returns without output.
 */
void AircraftEntry_print(const AircraftEntry * const self);

/**
 * @brief Retrieves the aircraft identifier.
 * 
 * @param self Pointer to the AircraftEntry.
 * @return Const pointer to the identifier string, or NULL if self is NULL.
 * @note The returned string should not be modified or freed by the caller.
 */
const char * AircraftEntry_getIdentifier(const AircraftEntry * const self);

/**
 * @brief Retrieves the aircraft manufacturer.
 * 
 * @param self Pointer to the AircraftEntry.
 * @return Const pointer to the manufacturer string, or NULL if self is NULL.
 * @note The returned string should not be modified or freed by the caller.
 */
const char * AircraftEntry_getManufacturer(const AircraftEntry * const self);

/**
 * @brief Retrieves the aircraft model.
 * 
 * @param self Pointer to the AircraftEntry.
 * @return Const pointer to the model string, or NULL if self is NULL.
 * @note The returned string should not be modified or freed by the caller.
 */
const char * AircraftEntry_getModel(const AircraftEntry * const self);


/**
 * @brief Retrieves the current flight count.
 * 
 * @param self Pointer to the AircraftEntry.
 * @return Current flight count, or 0 if self is NULL.
 */
int AircraftEntry_getFlightCount(const AircraftEntry * const self);


/**
 * @brief Increments the flight count by one.
 * 
 * @param self Pointer to the AircraftEntry.
 *             If NULL, function returns without modification.
 */
void AircraftEntry_incrementFlightCount(AircraftEntry * const self);

/**
 * @brief Comparison function for sorting aircraft entries.
 * 
 * Designed for use with qsort() to sort an array of AircraftEntry pointers
 * in descending order by flight count. Ties are broken by ascending
 * lexicographical order of identifier.
 * 
 * @param self Pointer to first AircraftEntry pointer (void* for qsort compatibility).
 * @param other Pointer to second AircraftEntry pointer (void* for qsort compatibility).
 * @return Negative value if first should come before second,
 *         Positive value if first should come after second,
 *         Zero if entries are equal according to sort criteria.
 * 
 * @note This function expects pointers to AircraftEntry pointers, not
 *       direct AircraftEntry pointers. Typical usage with qsort:
 *       @code
 *       AircraftEntry *array[] = { ... };
 *       qsort(array, n, sizeof(AircraftEntry*), AircraftEntry_compareHighestFlightCount);
 *       @endcode
 */
int AircraftEntry_compareHighestFlightCount(const void * const self, const void * const other);

#endif
