/**
 * @file DataFieldIndices.h
 * @brief CSV column indices for data parsing
 */


#ifndef DATA_FIELD_INDICES_H
#define DATA_FIELD_INDICES_H

/**
 * @brief Aircraft CSV file column indices
 */
enum {
    AIRCRAFT_IDENTIFIER       = 0,
    AIRCRAFT_MANUFACTURER     = 1,
    AIRCRAFT_MODEL            = 2,
    AIRCRAFT_YEAR             = 3,
    AIRCRAFT_CAPACITY         = 4,
    AIRCRAFT_RANGE            = 5,
};

/**
 * @brief Airport CSV file column indices
 */
enum {
    AIRPORT_CODE      = 0,
    AIRPORT_NAME      = 1,
    AIRPORT_CITY      = 2,
    AIRPORT_COUNTRY   = 3,
    AIRPORT_LATITUDE  = 4,
    AIRPORT_LONGITUDE = 5,
    AIRPORT_ICAO      = 6,
    AIRPORT_TYPE      = 7
};

/**
 * @brief Flight CSV file column indices
 */
enum {
    FLIGHT_ID               = 0,
    FLIGHT_DEPARTURE        = 1,
    FLIGHT_ACTUAL_DEPARTURE = 2,
    FLIGHT_ARRIVAL          = 3,
    FLIGHT_ACTUAL_ARRIVAL   = 4,
    FLIGHT_GATE             = 5,
    FLIGHT_STATUS           = 6,
    FLIGHT_ORIGIN           = 7,
    FLIGHT_DESTINATION      = 8,
    FLIGHT_AIRCRAFT         = 9,
    FLIGHT_AIRLINE          = 10,
    FLIGHT_TRACKING_URL     = 11
};

/**
 * @brief Passenger CSV file column indices
 */
enum {
    PASSENGER_DOCUMENT_NR   = 0,
    PASSENGER_FIRST_NAME    = 1,
    PASSENGER_LAST_NAME     = 2,
    PASSENGER_DATE_OF_BIRTH = 3,
    PASSENGER_NATIONALITY   = 4,
    PASSENGER_GENDER        = 5,
    PASSENGER_EMAIL         = 6,
    PASSENGER_PHONE         = 7,
    PASSENGER_ADDRESS       = 8,
    PASSENGER_PHOTO         = 9,
};

/**
 * @brief Reservation CSV file column indices
 */
enum {
    RESERVATION_ID                = 0,
    RESERVATION_FLIGHT_IDS        = 1,
    RESERVATION_DOCUMENT_NR       = 2,
    RESERVATION_SEAT              = 3,
    RESERVATION_PRICE             = 4,
    RESERVATION_EXTRA_LUGGAGE     = 5,
    RESERVATION_PRIORITY_BOARDING = 6,
    RESERVATION_QRCODE            = 7,
};

#endif
