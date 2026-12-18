/**
 * @file PassengerRepository.h
 * @brief Passenger data repository with document number indexing
 */

#ifndef PASSENGER_REPOSITORY_H
#define PASSENGER_REPOSITORY_H
#include <stdbool.h>
#include <sys/types.h>


/**
 * @brief Opaque structure representing a passenger repository
 */
typedef struct PassengerRepository PassengerRepository;


/**
 * @brief Creates a new PassengerRepository
 * 
 * Initializes a new passenger repository with an empty hash table for
 * storing passenger entries indexed by document number.
 * 
 * @param size Initial size hint for hash tables (currently unused in implementation)
 * @return Pointer to newly created PassengerRepository, or NULL on allocation failure
 * @warning The caller is responsible for destroying the returned object with PassengerRepository_destroy()
 */
PassengerRepository * PassengerRepository_new(unsigned int size);

/**
 * @brief Destroys a PassengerRepository and all associated resources
 * 
 * Frees all passenger entries, the hash table, and the repository itself.
 * 
 * @param self Pointer to PassengerRepository to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void PassengerRepository_destroy(PassengerRepository * self);

/**
 * @brief Prints all passengers in the repository
 * 
 * Currently implemented as a no-op function that performs no output.
 * 
 * @param self Pointer to PassengerRepository to print
 * @note Safe to call with NULL pointer
 */
void PassengerRepository_printAll(PassengerRepository * self);

/**
 * @brief Inserts a new passenger into the repository
 * 
 * Creates a new passenger entry and adds it to the repository indexed by
 * document number. Takes ownership of the dateOfBirth object.
 * 
 * @param self Pointer to PassengerRepository
 * @param documentNumber Unique document/passport number (used as key)
 * @param firstName Passenger's first name
 * @param lastName Passenger's last name
 * @param dateOfBirth Date object representing birth date
 * @param nationality Nationality entry pointer
 * @return true if insertion was successful
 * 
 * @warning Takes ownership of the dateOfBirth object, destroys it internally (really bad practice)
 * @note The documentNumber must be unique
 * @note The nationality should be obtained from NationalityRepository
 * @note The repository takes ownership of the passenger entry
 * @note First and last names are duplicated internally
 */
bool PassengerRepository_insertPassenger(PassengerRepository * self, int documentNumber, const char * const firstName, const char * const lastName, void * dateOfBirth, const void * const nationality);

/**
 * @brief Retrieves a passenger by document number
 * 
 * Looks up a passenger entry using the document number as the key.
 * 
 * @param self Pointer to PassengerRepository
 * @param documentNumber Document number to look up
 * @return Pointer to PassengerEntry if found, NULL otherwise
 */
const void * PassengerRepository_getPassenger(PassengerRepository * self, int documentNumber);

#endif
