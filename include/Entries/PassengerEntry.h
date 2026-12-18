/**
 * @file PassengerEntry.h
 * @brief Definition and interface for the PassengerEntry structure.
 */
 

#ifndef PASSENGER_ENTRY_H
#define PASSENGER_ENTRY_H

/**
 * @brief Opaque structure representing a passenger entry
 */
typedef struct PassengerEntry PassengerEntry;

/**
 * @brief Creates a new PassengerEntry object
 * 
 * Allocates memory for a new passenger entry and initializes it with the provided parameters.
 * The first and last names are stored in a single allocated buffer with two null-terminated strings.
 * The date of birth is converted from a Date object to an integer-packed format.
 * 
 * @param documentNumber Unique document identification number
 * @param firstName Passenger's first name (will be duplicated internally)
 * @param lastName Passenger's last name (will be duplicated internally)
 * @param nationality Pointer to nationality/country object
 * @param dateOfBirth Pointer to Date object representing birth date
 * @return Pointer to newly created PassengerEntry object
 * @warning The caller is responsible for destroying the returned object with PassengerEntry_destroy()
 */
PassengerEntry * PassengerEntry_new(int documentNumber, const char * const firstName, const char * const lastName, const void * nationality, const void * const dateOfBirth);


/**
 * @brief Destroys a PassengerEntry object and frees all associated resources
 * 
 * Frees the combined name buffer (containing both first and last names) and the PassengerEntry structure itself.
 * 
 * @param self Pointer to PassengerEntry object to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void PassengerEntry_destroy(PassengerEntry * self);


/**
 * @brief Prints passenger information to stdout in a formatted manner
 * @param self Pointer to PassengerEntry object to print
 */
void PassengerEntry_print(const PassengerEntry * const self);

/**
 * @brief Gets the passenger's document number
 * 
 * @param self Pointer to PassengerEntry object
 * @return Document number as integer
 */
int PassengerEntry_getDocumentNumber(const PassengerEntry * const self);


/**
 * @brief Gets the passenger's nationality object
 * 
 * @param self Pointer to PassengerEntry object
 * @return Pointer to nationality/country object
 */
const void * PassengerEntry_getNationality(const PassengerEntry * const self);

/**
 * @brief Gets the passenger's first name
 * 
 * @param self Pointer to PassengerEntry object
 * @return First name string
 * @note The string is part of a combined buffer with the last name
 */
const char * PassengerEntry_getFirstName(const PassengerEntry * const self);

/**
 * @brief Gets the passenger's last name
 * 
 * @param self Pointer to PassengerEntry object
 * @return Last name string
 * @note The string is part of a combined buffer with the first name
 */
const char * PassengerEntry_getLastName(const PassengerEntry * const self);

/**
 * @brief Extracts the date of birth components
 * 
 * Unpacks the integer-packed date of birth into separate year, month, and day components.
 * 
 * @param self Pointer to PassengerEntry object
 * @param out_year Pointer to store the birth year
 * @param out_month Pointer to store the birth month
 * @param out_day Pointer to store the birth day
 */
void PassengerEntry_getDateOfBirth(const PassengerEntry * const self, int * out_year, int * out_month, int * out_day);

/**
 * @brief Comparison function for document numbers
 * 
 * Compares two PassengerEntry objects by their document numbers.
 * Suitable for use with standard library sorting/searching functions like qsort() and bsearch().
 * 
 * @param self Pointer to first PassengerEntry object
 * @param other Pointer to second PassengerEntry object
 * @return Negative value if self < other, zero if equal, positive if self > other
 */
int PassengerEntry_compareDocumentNumber(const void * self, const void * other);

#endif
