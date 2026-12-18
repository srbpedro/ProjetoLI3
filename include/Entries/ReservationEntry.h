/**
 * @file ReservationEntry.h
 * @brief Definition and interface for the ReservationEntry structure.
 */
#ifndef RESERVATION_ENTRY_H
#define RESERVATION_ENTRY_H


/**
 * @brief Opaque structure representing a reservation entry
 */
typedef struct ReservationEntry ReservationEntry;

/**
 * @brief Creates a new ReservationEntry object
 * 
 * Allocates memory for a new reservation entry and initializes it with the provided identifier.
 * Currently ignores all other parameters (flightA, flightB, passenger, price).
 * 
 * @param identifier Unique reservation identifier
 * @param flightA Pointer to first flight (currently ignored)
 * @param flightB Pointer to second flight (currently ignored)
 * @param passenger Pointer to passenger (currently ignored)
 * @param price Reservation price (currently ignored)
 * @return Pointer to newly created ReservationEntry object
 * @warning The caller is responsible for destroying the returned object with ReservationEntry_destroy()
 * @note This is currently a minimal implementation - most parameters are not stored
 */
ReservationEntry * ReservationEntry_new(int identifier, void * const flightA, void * const flightB, void * const passenger, float price);

/**
 * @brief Destroys a ReservationEntry object and frees all associated resources
 * 
 * Frees the ReservationEntry structure itself.
 * 
 * @param self Pointer to ReservationEntry object to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void ReservationEntry_destroy(ReservationEntry * self);


/**
 * @brief Prints reservation information to stdout in a formatted manner
 * @param self Pointer to ReservationEntry object to print
 */
void ReservationEntry_print(const ReservationEntry * const self);


#endif
