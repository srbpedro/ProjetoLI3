/**
 * @file NationalityEntry.h
 * @brief Definition and interface for the NationalityEntry structure.
 */

#ifndef NATIONALITY_ENTRY_H
#define NATIONALITY_ENTRY_H


/**
 * @brief Opaque structure representing a nationality entry
 */
typedef struct NationalityEntry NationalityEntry;

/**
 * @brief Creates a new NationalityEntry object
 * 
 * Allocates memory for a new nationality entry and initializes it with the provided name.
 * The name string is duplicated internally.
 * 
 * @param name Nationality/country name (will be duplicated internally)
 * @return Pointer to newly created NationalityEntry object
 * @warning The caller is responsible for destroying the returned object with NationalityEntry_destroy()
 */
NationalityEntry * NationalityEntry_new(const char * const name);

/**
 * @brief Destroys a NationalityEntry object and frees all associated resources
 * 
 * Frees the nationality name string and the NationalityEntry structure itself.
 * 
 * @param self Pointer to NationalityEntry object to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void NationalityEntry_destroy(NationalityEntry * self);

/**
 * @brief Gets the nationality/country name
 * 
 * @param self Pointer to NationalityEntry object
 * @return Nationality/country name string
 */
const char * NationalityEntry_getName(const NationalityEntry * const self);

/**
 * @brief Prints nationality information to stdout in a formatted manner
 * @param self Pointer to NationalityEntry object to print
 * @note Safe to call with NULL pointer (no output produced)
 */
void NationalityEntry_print(const NationalityEntry * const self);



#endif
