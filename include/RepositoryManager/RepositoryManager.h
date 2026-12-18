/**
 * @file RepositoryManager.h
 * @brief Central manager for all data repositories and query operations
 */

#ifndef REPOSITORY_MANAGER_H
#define REPOSITORY_MANAGER_H
#include "Datatypes.h"
#include <stdbool.h>

/**
* @brief Opaque structure representing a repository manager
*/
typedef struct repositoryManager RepositoryManager;

/**
 * @brief Creates a new RepositoryManager
 * 
 * Initializes a new repository manager with all underlying repositories
 * (airport, aircraft, flight, passenger, reservation, airline, nationality).
 * 
 * @return Pointer to newly created RepositoryManager
 * @warning The caller is responsible for destroying the returned object with RepositoryManager_destroy()
 */
RepositoryManager * RepositoryManager_new();

/**
 * @brief Destroys a RepositoryManager and all associated resources
 * 
 * Frees all underlying repositories and the manager itself.
 * 
 * @param self Pointer to RepositoryManager to destroy
 * @note Safe to call with NULL pointer (no operation performed)
 */
void RepositoryManager_destroy(RepositoryManager * self);

/**
 * @brief Sets maximum capacity for airport repository (delayed initialization)
 * 
 * Initializes the airport repository with the specified size if not already initialized.
 * 
 * @param self Pointer to RepositoryManager
 * @param size Initial capacity hint for airport repository
 * @note Has no effect if airport repository is already initialized
 */
void RepositoryManager_setMaxAirports(RepositoryManager * const self, unsigned int size);

/**
 * @brief Sets maximum capacity for aircraft repository (delayed initialization)
 * 
 * Initializes the aircraft repository with the specified size if not already initialized.
 * 
 * @param self Pointer to RepositoryManager
 * @param size Initial capacity hint for aircraft repository
 * @note Has no effect if aircraft repository is already initialized
 */
void RepositoryManager_setMaxAircrafts(RepositoryManager * const self, unsigned int size);

/**
 * @brief Sets maximum capacity for flight repository (delayed initialization)
 * 
 * Initializes the flight and airline repositories with the specified size if not already initialized.
 * 
 * @param self Pointer to RepositoryManager
 * @param size Initial capacity hint for flight repository
 * @note Has no effect if flight repository is already initialized
 * @note Also initializes airline repository
 */
void RepositoryManager_setMaxFlights(RepositoryManager * const self, unsigned int size);

/**
 * @brief Sets maximum capacity for passenger repository (delayed initialization)
 * 
 * Initializes the passenger and nationality repositories with the specified size if not already initialized.
 * 
 * @param self Pointer to RepositoryManager
 * @param size Initial capacity hint for passenger repository
 * @note Has no effect if passenger repository is already initialized
 * @note Also initializes nationality repository
 */
void RepositoryManager_setMaxPassengers(RepositoryManager * const self, unsigned int size);

/**
 * @brief Sets maximum capacity for reservation repository (delayed initialization)
 * 
 * Initializes the reservation repository with the specified size if not already initialized.
 * 
 * @param self Pointer to RepositoryManager
 * @param size Initial capacity hint for reservation repository
 * @note Has no effect if reservation repository is already initialized
 */
void RepositoryManager_setMaxReservations(RepositoryManager * const self, unsigned int size);

/**
 * @brief Gets the airport repository
 * 
 * @param self Pointer to RepositoryManager
 * @return Pointer to AirportRepository
 */
const void * RepositoryManager_getAirportRepository(const RepositoryManager * const self);

/**
 * @brief Gets the aircraft repository
 * 
 * @param self Pointer to RepositoryManager
 * @return Pointer to AircraftRepository
 */
const void * RepositoryManager_getAircraftRepository(const RepositoryManager * const self);

/**
 * @brief Gets the flight repository
 * 
 * @param self Pointer to RepositoryManager
 * @return Pointer to FlightRepository
 */
const void * RepositoryManager_getFlightRepository(const RepositoryManager * const self);

/**
 * @brief Gets the airline repository
 * 
 * @param self Pointer to RepositoryManager
 * @return Pointer to AirlineRepository
 */
const void * RepositoryManager_getAirlineRepository(const RepositoryManager * const self);

/**
 * @brief Gets the passenger repository
 * 
 * @param self Pointer to RepositoryManager
 * @return Pointer to PassengerRepository
 */
const void * RepositoryManager_getPassengerRepository(const RepositoryManager * const self);

/**
 * @brief Gets the nationality repository
 * 
 * @param self Pointer to RepositoryManager
 * @return Pointer to NationalityRepository
 */
const void * RepositoryManager_getNationalityRepository(const RepositoryManager * const self);

/**
 * @brief Gets the reservation repository
 * 
 * @param self Pointer to RepositoryManager
 * @return Pointer to ReservationRepository
 */
const void * RepositoryManager_getReservationRepository(const RepositoryManager * const self);

/**
 * @brief Preprocesses all repositories for querying
 * 
 * Calls preprocessing functions on all underlying repositories to prepare
 * them for efficient query execution. Must be called before executing queries.
 * 
 * @param self Pointer to RepositoryManager
 * 
 * @note This is a comprehensive preprocessing step for all data
 * @note Includes flight, aircraft, airline, reservation, and nationality repositories
 * @note Must be called after all data insertion is complete
 */
void RepositoryManager_preprocess(const RepositoryManager * const self);


/**
 * @brief Inserts a flight with associated statistics updates
 * 
 * Inserts a flight into the flight repository and updates related statistics
 * in airline, aircraft, and airport repositories (delay counts, flight counts, etc.).
 * 
 * @param self Pointer to RepositoryManager
 * @param identifier Unique flight identifier
 * @param departure Scheduled departure time (DateTime object)
 * @param actualDeparture Actual departure time (DateTime object)
 * @param arrival Scheduled arrival time (DateTime object)
 * @param actualArrival Actual arrival time (DateTime object)
 * @param status Flight status (ON_TIME, DELAYED, or CANCELLED)
 * @param origin Origin airport entry
 * @param destination Destination airport entry
 * @param aircraft Aircraft entry
 * @param airline Airline name
 * @return true if insertion was successful
 * 
 * @note Updates airline delay statistics
 * @note Updates aircraft flight count
 * @note Updates airport departure/arrival counts
 * @note Cancelled flights don't affect statistics
 * @note The repository takes ownership of DateTime objects
 */
bool RepositoryManager_insertFlight(
    const RepositoryManager * self,
    const char * const identifier,
    void * const       departure,
    void * const       actualDeparture,
    void * const       arrival,  
    void * const       actualArrival,
    FlightStatus       status,
    void * const       origin,
    void * const       destination,
    void * const       aircraft,
    const char * const airline
);


/**
 * @brief Inserts a passenger with nationality association
 * 
 * Inserts a passenger into the passenger repository and ensures the nationality
 * exists in the nationality repository.
 * 
 * @param self Pointer to RepositoryManager
 * @param documentNumber Unique document/passport number
 * @param firstName Passenger's first name
 * @param lastName Passenger's last name
 * @param dateOfBirth Date object representing birth date
 * @param nationalityName Nationality/country name
 * @return true if insertion was successful
 * 
 * @warning Takes ownership of the dateOfBirth object (destroyed internally - bad practice!!!)
 * @note Creates nationality entry if it doesn't exist
 * @note The repository takes ownership of the passenger entry
 * @note First and last names are duplicated internally
 */
bool RepositoryManager_insertPassenger(
    const RepositoryManager * self,
    int                       documentNumber,
    const char * const        firstName,
    const char * const        lastName,
    const void * const        dateOfBirth,
    const char * const        nationalityName
);

/**
 * @brief Inserts a reservation with destination tracking
 * 
 * Inserts a reservation into the reservation repository and updates nationality
 * destination preferences based on flight destinations.
 * 
 * @param self Pointer to RepositoryManager
 * @param identifier Unique reservation identifier
 * @param flightA First flight in reservation
 * @param flightB Second flight in reservation (may be NULL)
 * @param passenger Passenger entry
 * @param price Reservation price
 * @return true if insertion was successful
 * 
 * @note Updates nationality destination preferences for both flights (if flightB provided)
 * @note Uses flight departure week for expenditure tracking
 * @note The repository takes ownership of the reservation entry
 */
bool RepositoryManager_insertReservation(
    const RepositoryManager * self,
    int                       identifier,
    const void * const        flightA,
    const void * const        flightB,
    const void *              passenger,
    float                     price
);

/**
 * @brief Query 1: Airport statistics
 * 
 * @param self Pointer to RepositoryManager
 * @param separator Field separator for output formatting
 * @param airportCode Airport IATA code to query
 * @return Formatted string with airport statistics (caller must free)
 * 
 * @note Returns empty string if airport not found
 * @note Output format: code|name|city|country|type|arrivalCount|departureCount
 */
char * RepositoryManager_query1(const RepositoryManager * const self, char separator, const char * const airportCode);

/**
 * @brief Query 2: Most frequent aircraft
 * 
 * @param self Pointer to RepositoryManager
 * @param separator Field separator for output formatting
 * @param maxN Maximum number of aircraft to return
 * @param manufacturerName Manufacturer name to filter by, or NULL for all manufacturers
 * @return Formatted string with aircraft list (caller must free)
 * 
 * @note Returns empty string if no aircraft found
 * @note Aircraft are sorted by flight count in descending order
 * @note Output format: identifier|manufacturer|model|flightCount
 */
char * RepositoryManager_query2(const RepositoryManager * const self, char separator, unsigned int maxN, const char * const manufacturerName);

/**
 * @brief Query 3: Most frequent origin in date range
 * 
 * @param self Pointer to RepositoryManager
 * @param separator Field separator for output formatting
 * @param minDate Start date of range (inclusive, integer-packed format)
 * @param maxDate End date of range (inclusive, integer-packed format)
 * @return Formatted string with airport and frequency (caller must free)
 * 
 * @note Returns empty string if no flights in date range
 * @note Dates should be in integer-packed format (e.g., from DateTime_getDatePack)
 * @note Output format: code|name|city|country|frequency
 */
char * RepositoryManager_query3(const RepositoryManager * const self, char separator, int minDate, int maxDate);

/**
 * @brief Query 4: Most frequent major spender
 * 
 * @param self Pointer to RepositoryManager
 * @param separator Field separator for output formatting
 * @param ranged true to search within week range, false for global search
 * @param minWeek Start week of range (used only if ranged=true)
 * @param maxWeek End week of range (used only if ranged=true)
 * @return Formatted string with passenger details and frequency (caller must free)
 * 
 * @note Returns empty string if no data found
 * @note Output includes document number, name, birth date, nationality, and frequency
 * @note Output format: documentNumber|firstName|lastName|dateOfBirth|nationality|frequency
 */
char * RepositoryManager_query4(const RepositoryManager * const self, char separator, bool ranged, int minWeek, int maxWeek);

/**
 * @brief Query 5: Most delayed airlines
 * 
 * @param self Pointer to RepositoryManager
 * @param separator Field separator for output formatting
 * @param maxN Maximum number of airlines to return
 * @return Formatted string with airline list (caller must free)
 * 
 * @note Returns empty string if no airlines found
 * @note Airlines with equal average delays are sorted alphabetically by name
 * @note Output format: name|delayedFlightsCount|averageDelay
 * @note Average delay rounded to 3 decimal places
 */
char * RepositoryManager_query5(const RepositoryManager * const self, char separator, int maxN);

/**
 * @brief Query 6: Most popular destination for nationality
 * 
 * @param self Pointer to RepositoryManager
 * @param separator Field separator for output formatting
 * @param nationalityName Nationality/country name to query
 * @return Formatted string with destination airport and frequency (caller must free)
 * 
 * @note Returns empty string if nationality not found or no destinations recorded
 * @note Output format: airportCode|frequency
 */
char * RepositoryManager_query6(const RepositoryManager * const self, char separator, const char * const nationalityName);

#endif
