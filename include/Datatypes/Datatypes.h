/**
 * @file datatypes.h
 * @brief Data type definitions and utility functions for the application
 * 
 * This header defines enums, structs, and utility functions for handling
 * various data types including dates, times, enums with string conversions,
 * and frequency counting structures.
*/

#ifndef DATATYPES_H
#define DATATYPES_H
#include <stdbool.h>
#include <sys/types.h>

#define CURR_YEAR 2025
#define CURR_MONTH 9
#define CURR_DAY 30

#define DATE_INTPACK(Y, M, D) (Y*10000 + M*100 + D)
#define TIME_INTPACK(h, m) (h*100 + m)
#define DATE_FORMAT "%d-%d-%d"

/**
 * @def DATE_INTUNPACK(value, outY, outM, outD)
 * @brief Unpacks a date integer into year, month, and day components
 * @param value Packed date integer
 * @param outY Output parameter for year
 * @param outM Output parameter for month
 * @param outD Output parameter for day
 * 
 * @note Uses '_v' to avoid multiple evaluation of 'value' parameter
 */ 
#define DATE_INTUNPACK(value, outY, outM, outD) \
    do {                                        \
        int _value = (value);                   \
        (outY)     = _value / 10000;            \
        int _rest  = _value - (outY) * 10000;   \
        (outM)     = _rest / 100;               \
        (outD)     = _rest - (outM) * 100;      \
    } while(0)



/**
 * @enum Gender
 * @brief Enumeration representing gender categories
 */
typedef enum gender {
    GENDER_F = 'F',
    GENDER_M = 'M',
    GENDER_O = 'O',
    GENDER_ENUMCOUNT
} Gender;

/**
 * @brief Converts a string to Gender enum
 * @param str Input string
 * @param out_result Output parameter for the converted Gender
 * @return true if conversion successful, false otherwise
 */
bool Gender_fromString(char * str, Gender * out_result);

/**
 * @brief Converts Gender enum to string representation
 * @param self Gender enum value
 * @return String representation of the gender
 */
const char * Gender_toString(Gender self);










/**
 * @enum AirportType
 * @brief Enumeration representing airport size categories
 */
typedef enum {
    AIRPORT_TYPE_SMALL,
    AIRPORT_TYPE_MEDIUM,
    AIRPORT_TYPE_LARGE,
    AIRPORT_TYPE_HELIPORT,
    AIRPORT_TYPE_SEABASE,
    AIRPORT_TYPE_ENUMCOUNT
} AirportType;

/**
 * @brief Array of string representations for AirportType enum
 */
static const char * strAirportType[] = {
    "small_airport",
    "medium_airport",
    "large_airport",
    "heliport",
    "seaplane_base"
};

/**
 * @brief Converts a string to AirportType enum
 * @param str Input string
 * @param out_result Output parameter for the converted AirportType
 * @return true if conversion successful, false otherwise
 */
bool AirportType_fromString(char * str, AirportType * out_result);

/**
 * @brief Converts AirportType enum to string representation
 * @param self AirportType enum value
 * @return String representation of the airport type
 */
const char * AirportType_toString(AirportType self);













/**
 * @enum FlightStatus
 * @brief Enumeration representing flight status categories
 */
typedef enum {
    FLIGHT_STATUS_CANCELLED,  /**< Flight cancelled */
    FLIGHT_STATUS_DELAYED,    /**< Flight delayed */
    FLIGHT_STATUS_ON_TIME,    /**< Flight on time */
    FLIGHT_STATUS_ENUMCOUNT   /**< Sentinel value for counting enum elements */
} FlightStatus;

/**
 * @brief Array of string representations for FlightStatus enum
 */
static const char * strFlightStatus[] = {
    "Cancelled",
    "Delayed",
    "On Time"
};

/**
 * @brief Converts a string to FlightStatus enum
 * @param str Input string
 * @param out_result Output parameter for the converted FlightStatus
 * @return true if conversion successful, false otherwise
 */
bool FlightStatus_fromString(char * str, FlightStatus * out_result);

/**
 * @brief Converts FlightStatus enum to string representation
 * @param self FlightStatus enum value
 * @return String representation of the flight status
 */
const char * FlightStatus_toString(FlightStatus self);














typedef struct dateTime DateTime;
typedef struct date Date;


/**
 * @brief Creates a DateTime from individual components
 * @param year Year component
 * @param month Month component (1-12)
 * @param day Day component (1-31)
 * @param hour Hour component (0-23)
 * @param minute Minute component (0-59)
 * @return Pointer to newly created DateTime, or NULL on failure
 */
DateTime * DateTime_fromValues(int year, int month, int day, int hour, int minute);

/**
 * @brief Creates a DateTime from a string representation
 * @param field String in format "YYYY-MM-DD hh:mm"
 * @return Pointer to newly created DateTime, or NULL on failure
 */
DateTime * DateTime_fromString(char * field);

/**
 * @brief Creates a DateTime from a Date and time components
 * @param date Date structure
 * @param hour Hour component (0-23)
 * @param minute Minute component (0-59)
 * @return Pointer to newly created DateTime, or NULL on failure
 */
DateTime * DateTime_fromDate(const Date * date, int hour, int minute);

/**
 * @brief Gets the packed yearweek (YYYYWW) from a DateTime
 * @param self DateTime object
 * @return Yearweek integer
 */
int DateTime_getWeek(const DateTime * self);

/**
 * @brief Compares two DateTime objects
 * @param dt1 First DateTime
 * @param dt2 Second DateTime
 * @return Negative if dt1 < dt2, 0 if equal, positive if dt1 > dt2
 */
int DateTime_compare(const DateTime * dt1, const DateTime * dt2);

/**
 * @brief Checks if two DateTime objects are equal
 * @param dt1 First DateTime
 * @param dt2 Second DateTime
 * @return true if equal, false otherwise
 */
bool DateTime_equal(const DateTime * dt1, const DateTime * dt2);

/**
 * @brief Converts DateTime to string representation
 * @param self DateTime object
 * @param buff Output buffer
 * @param buffsize Size of output buffer
 * @return true if conversion successful, false otherwise
 */
bool DateTime_toString(const DateTime * self, char * buff, uint buffsize);     


/**
 * @brief Destroys a DateTime object
 * @param self DateTime object to destroy
 */
void       DateTime_destroy(DateTime * self);

/**
 * @brief Gets the packed date representation (YYYYMMDD) from DateTime
 * @param self DateTime object
 * @return Packed date integer
 */
int DateTime_getDatePack(const DateTime * self);

/**
 * @brief Calculates time difference between two DateTime objects in minutes
 * @param self First DateTime
 * @param other Second DateTime
 * @return Difference in minutes (positive if self > other)
 */
int DateTime_diffMinutes(const DateTime * self, const DateTime * other);

/**
 * @brief Creates a Date from individual components
 * @param year Year component
 * @param month Month component (1-12)
 * @param day Day component (1-31)
 * @return Pointer to newly created Date, or NULL on failure
 */
Date * Date_fromValues(int year, int month, int day);

/**
 * @brief Creates a Date from a string representation
 * @param field String in format "YYYY-MM-DD"
 * @return Pointer to newly created Date, or NULL on failure
 */
Date * Date_fromString(char * field);

/**
 * @brief Gets year, month, and day components from a Date
 * @param self Date object
 * @param out_year Output parameter for year
 * @param out_month Output parameter for month
 * @param out_day Output parameter for day
 * @return true if successful, false otherwise
 */
bool Date_getYMD(const Date * const self, int * const out_year, int * const out_month, int * const out_day);

/**
 * @brief Gets the packed yearweek (YYYYWW) for a Date
 * @param self Date object
 * @return Yearweek integer
 */
int Date_getWeek(const Date * self);

/**
 * @brief Compares two Date objects
 * @param d1 First Date
 * @param d2 Second Date
 * @return Negative if d1 < d2, 0 if equal, positive if d1 > d2
 */
int Date_compare(const Date * d1, const Date * d2);


/**
 * @brief Checks if two Date objects are equal
 * @param d1 First Date
 * @param d2 Second Date
 * @return true if equal, false otherwise
 */
bool Date_equal(const Date * d1, const Date * d2);

/**
 * @brief Converts Date to string representation
 * @param self Date object
 * @param buff Output buffer
 * @param buffsize Size of output buffer
 * @return true if conversion successful, false otherwise
 */
bool Date_toString(const Date * self, char * buff, uint buffsize);

/**
 * @brief Destroys a Date object
 * @param self Date object to destroy
 */
void Date_destroy(Date * self);

/**
 * @brief Gets the packed date representation (YYYYMMDD) from Date
 * @param self Date object
 * @return Packed date integer
 */
int Date_getDatePack(const Date * self);















/**
 * @brief Converts string to unsigned integer
 * @param field Input string
 * @param out_value Output parameter for the converted value
 * @return true if conversion successful, false otherwise
 */
bool UnsignedInt_fromString(const char * field, int * out_value);

/**
 * @brief Converts string to unsigned float
 * @param field Input string
 * @param out_value Output parameter for the converted value
 * @return true if conversion successful, false otherwise
 */
bool UnsignedFloat_fromString(const char * field, float * out_value);

/**
 * @struct FrequencyMap
 * @brief Structure for counting frequency of values
 * 
 * Opaque structure used to count occurrences of arbitrary values.
 */
typedef struct FrequencyMap FrequencyMap;


/**
 * @brief Creates a new FrequencyMap
 * @return Pointer to newly created FrequencyMap, or NULL on failure
 */
FrequencyMap * FrequencyMap_new(void);

/**
 * @brief Destroys a FrequencyMap
 * @param self FrequencyMap to destroy
 */
void FrequencyMap_destroy(FrequencyMap * self);

/**
 * @brief Adds an occurrence of a value to the frequency map
 * @param self FrequencyMap
 * @param value Value to count (can be any pointer type)
 */
void FrequencyMap_addOccurrence(FrequencyMap * self, const void * value);

/**
 * @brief Adds multiple occurrences from an array to the frequency map
 * @param self FrequencyMap
 * @param values Array of values to count
 * @param N Number of values in the array
 */
void FrequencyMap_addOccurrenceArray(FrequencyMap * const self, const void * const * values, unsigned int N);

/**
 * @brief Merges another FrequencyMap into this one
 * @param self Target FrequencyMap
 * @param other Source FrequencyMap to merge
 */
void FrequencyMap_addInstance(FrequencyMap * self, const FrequencyMap * other);


/**
 * @brief Gets the most frequent value from the frequency map
 * @param self FrequencyMap
 * @param out_frequency Output parameter for the frequency count (optional)
 * @param tieBreakFn Function to break ties between values with same frequency
 * @return The most frequent value, or NULL if map is empty
 * 
 * @note tieBreakFn should return negative if first value is preferred,
 *       positive if second value is preferred, 0 if equal
 */
const void * FrequencyMap_getMostFrequent(const FrequencyMap * self, int * out_frequency, int (*tieBreakFn)(const void *, const void *, void *));

/**
 * @brief Prints the frequency map contents
 * @param self FrequencyMap
 * @param printFn Function to print individual values
 */
void FrequencyMap_print(const FrequencyMap *self, void (*printFn)(const void *));



#endif
