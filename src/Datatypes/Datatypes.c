#include "Datatypes.h"
#include "glib.h"

#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MAX3(a, b, c) MAX2(MAX2(a, b), c)
#define MAX4(a, b, c, d) MAX2(MAX2(a, b), MAX2(c, d))
#define MAX5(a, b, c, d, e) MAX2(MAX3(a, b, c), MAX2(d, e))

#define MAX_AIRPORT_TYPE_STRING_SIZE  \
    MAX5(sizeof((strAirportType[0])), \
         sizeof((strAirportType[1])), \
         sizeof((strAirportType[2])), \
         sizeof((strAirportType[3])), \
         sizeof((strAirportType[4])))

#define MAX_FLIGHT_STATUS_STRING_SIZE  \
    MAX3(sizeof((strFlightStatus[0])), \
         sizeof((strFlightStatus[1])), \
         sizeof((strFlightStatus[2])))


#define DATETIME_LONGPACK(Y, M, D, h, m)  ((long)Y*100000000L + M*1000000L + D*10000L + h*100L + m)



bool Gender_fromString(char * str, Gender *out_result) {
    if (str == NULL || strlen(str)!=1) return false;
    switch (str[0]) {
        case 'F': { *out_result = GENDER_F; return true; }
        case 'M': { *out_result = GENDER_M; return true; }
        case 'O': { *out_result = GENDER_O; return true; }
        default:  { return false; }
    }
}

const char * Gender_toString(Gender self) {
    switch (self) {
        case GENDER_F: return "F";
        case GENDER_M: return "M";
        case GENDER_O: return "O";
        default: return NULL;
    }
}


bool AirportType_fromString(char * str, AirportType *out_result) {
    if (str == NULL) return false;
    
    for (int i=0; i<AIRPORT_TYPE_ENUMCOUNT; i++) {
        if (strncmp(strAirportType[i], str, MAX_AIRPORT_TYPE_STRING_SIZE) == 0) {
            *out_result = (AirportType)i;
            return true;
        }    
    }
    
    return false;
}

const char * AirportType_toString(AirportType self) {
    if (self >= 0 && self < AIRPORT_TYPE_ENUMCOUNT) return (const char * const)strAirportType[self];
    return NULL;
}

bool FlightStatus_fromString(char * str, FlightStatus *out_result) {
    if (str == NULL) return false;
    
    for (int i=0; i<FLIGHT_STATUS_ENUMCOUNT; i++) {
        if (strncmp(strFlightStatus[i], str, MAX_FLIGHT_STATUS_STRING_SIZE) == 0) {
            *out_result = (FlightStatus)i;
            return true;
        }    
    }
    
    return false;
}

const char * FlightStatus_toString(FlightStatus self) {
    if (self >= 0 && self < FLIGHT_STATUS_ENUMCOUNT) return (const char * const)strFlightStatus[self];
    return NULL;
}



bool UnsignedInt_fromString(const char * field, int * out_value) {
  int value = 0;
  
  for(int i=0; field[i] != '\0'; i++) {
    if (!isdigit(field[i]))
        return false;
    else value = (value*10)+(field[i]-'0');
  }
  
  *out_value = value; 

  return true;
}

bool UnsignedFloat_fromString(const char * field, float * out_value) {
    float value = 0.0f;
    float decimal_place = 0.1f;
    bool has_decimal_point = false;
    bool has_digits = false;
    
    for(int i = 0; field[i] != '\0'; i++) {
        
        if (field[i] == '.') {
            if (has_decimal_point) return false;
            has_decimal_point = true;
        } else if (isdigit(field[i])) {
            has_digits = true;
            if (!has_decimal_point) {
                // integer part
                value = (value * 10.0f) + (field[i]-'0');
            } else {
                // fractional part
                value += (field[i]-'0') * decimal_place;
                decimal_place *= 0.1f;
            }
        } else {
            return false;
        }
    }
    
    if (!has_digits) {
        return false;
    }
    
    *out_value = value;
    return true;
}















struct dateTime {
    GDateTime * dt;
};

struct date {
    GDate * d;
};


DateTime * DateTime_fromValues(int year, int month, int day, int hour, int minute) {
    DateTime * self = malloc(sizeof(*self));
    self->dt = g_date_time_new_utc(year, month, day, hour, minute, 0);
    if (self->dt) { return self; } else { free(self); return NULL; }   
}

DateTime * DateTime_fromDate(const Date * date, int hour, int minute) {
    if (!date || !date->d) {
        return NULL;
    }
    
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        return NULL;
    }
    
    DateTime * self = malloc(sizeof(DateTime));
    
    self->dt = g_date_time_new_utc(
        g_date_get_year(date->d),
        g_date_get_month(date->d),
        g_date_get_day(date->d),
        hour, minute, 0
    );
    
    if (!self->dt) {
        free(self);
        return NULL;
    }

    return self;
}

DateTime * DateTime_fromString(char * field) {
    if (!field || strlen(field) != strlen("DDDD-DD-DD DD:DD")) {
        return false;
    }
    
    if (!isdigit(field[0])  || !isdigit(field[1]) || !isdigit(field[2]) || !isdigit(field[3]) 
    ||  field[4] != '-' 
    ||  !isdigit(field[5])  || !isdigit(field[6]) 
    ||  field[7] != '-' 
    ||  !isdigit(field[8])  || !isdigit(field[9])
    ||  field[10] != ' ' 
    ||  !isdigit(field[11]) || !isdigit(field[12])
    ||  field[13] != ':' 
    ||  !isdigit(field[14]) || !isdigit(field[15])
    ){
        return NULL;
    }
    
    int year   = (field[0]-'0')  * 1000 + (field[1]-'0') * 100 + (field[2]-'0') * 10 + (field[3]-'0');
    int month  = (field[5]-'0')  * 10   + (field[6]-'0');
    int day    = (field[8]-'0')  * 10   + (field[9]-'0');
    int hour   = (field[11]-'0') * 10   + (field[12]-'0');
    int minute = (field[14]-'0') * 10   + (field[15]-'0');
    
    if (year < 1 || month < 1 || month > 12 || day < 1 || day > 31 ||
        hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        return NULL;
    }

    return DateTime_fromValues(year, month, day, hour, minute);
}

int DateTime_compare(const DateTime * dt1, const DateTime * dt2) {
    return g_date_time_compare(dt1->dt, dt2->dt);
}

bool DateTime_equal(const DateTime * dt1, const DateTime * dt2) {
    return g_date_time_equal(dt1->dt, dt2->dt);
}

bool DateTime_toString(const DateTime * self, char * buff, uint buffsize) {
    if (!buff || buffsize < sizeof("DDDD-DD-DD DD:DD")) {
        return false;
    }

    int written = 0;
    
    if (self) {
        // "YYYY-MM-DD hh:mm" + null terminator = 17 bytes
        int year   = g_date_time_get_year(self->dt);
        int month  = g_date_time_get_month(self->dt);
        int day    = g_date_time_get_day_of_month(self->dt);
        int hour   = g_date_time_get_hour(self->dt);
        int minute = g_date_time_get_minute(self->dt);
        
        written = snprintf(buff, buffsize, 
                               "%04d-%02d-%02d %02d:%02d (W=%d)",
                               year, month, day, hour, minute, DateTime_getWeek(self));
    } else {
    
        written = snprintf(buff, buffsize, "(null)");
    
    }
    
    return (written > 0 && (uint)written < buffsize);
}

void DateTime_destroy(DateTime * self) {
    if (self) {
        if (self->dt) g_date_time_unref(self->dt);
        free(self);
    }
}

int DateTime_getWeek(const DateTime * self) {
    if (!self || !self->dt) {
        return -1;
    }
    
    const int year = g_date_time_get_year(self->dt);
    const int month = g_date_time_get_month(self->dt);
    const int day = g_date_time_get_day_of_month(self->dt);
    
    GDate d;
    g_date_clear(&d, 1); 
    g_date_set_dmy(&d, day, month, year);
    int week = g_date_get_sunday_week_of_year(&d);
    
    // a week will be uniquely represented as a <year><week> integer.
    // the returned week number can be 0 for those first days of january whose week started last year. 
    // in that edge case, we actually return the week of last year's 31st of December to keep consistency

    if (week<1) {
        g_date_set_dmy(&d, 31, 12, year-1);
        week = g_date_get_sunday_week_of_year(&d);
    }
    
    return year*100 + week;
}

int DateTime_getDatePack(const DateTime * self) {
    const int year = g_date_time_get_year(self->dt);
    const int month = g_date_time_get_month(self->dt);
    const int day = g_date_time_get_day_of_month(self->dt);
    return day + month*100 + year*10000;
}

int DateTime_diffMinutes(const DateTime * self, const DateTime * other) {
    return (int) (g_date_time_difference(self->dt, other->dt) / (1000000*60));
}


void Date_destroy(Date * self) {
    g_date_free(self->d);
    free(self);
}

Date * Date_fromValues(int year, int month, int day) {
    Date * self = malloc(sizeof(Date));

    if (!g_date_valid_dmy(day, month, year)) {
        return NULL;
    }    

    self->d = g_date_new_dmy(day, month, year);
    return self;
}

Date * Date_fromString(char * field) {
    if (!field || strlen(field) != strlen("DDDD-DD-DD")) {
        return NULL;
    }

    if (!isdigit(field[0]) || !isdigit(field[1]) || !isdigit(field[2]) || !isdigit(field[3]) 
    ||  field[4] != '-' 
    ||  !isdigit(field[5]) || !isdigit(field[6]) 
    ||  field[7] != '-' 
    ||  !isdigit(field[8]) || !isdigit(field[9])
    ){
        return NULL;
    }

    int year   = (field[0]-'0') * 1000 + (field[1]-'0') * 100 + (field[2]-'0') * 10 + (field[3]-'0');
    int month  = (field[5]-'0') * 10   + (field[6]-'0');
    int day    = (field[8]-'0') * 10   + (field[9]-'0');

    return Date_fromValues(year, month, day);
}

bool Date_getYMD(const Date * const self, int * const out_year, int * const out_month, int * const out_day) {
    if (!self || !out_year || !out_month || !out_day) return false;
    
    *out_year = g_date_get_year(self->d);
    *out_month = g_date_get_month(self->d);
    *out_day = g_date_get_day(self->d);
    return true;
}

int Date_getWeek(const Date * self) {
    // a week will be uniquely represented as a <year><week> integer.
    // the returned week number can be 0 for those first days of january whose week started last year. 
    // in that edge case, we actually return the week of last year's 31st of December to keep consistency
    
    if (!self || !self->d) {
        return -1;
    }
    
    const int year = g_date_get_year(self->d);
    int week = g_date_get_sunday_week_of_year(self->d);

    if (week<1) {
        const GDate * lastNewYearsEve = g_date_new_dmy(31,12,year-1);
        week = g_date_get_sunday_week_of_year(lastNewYearsEve);
        g_date_free(lastNewYearsEve);
    }

    return year * 100 + week;
}

int Date_getDatePack(const Date * self) {
    const int year = g_date_get_year(self->d);
    const int month = g_date_get_month(self->d);
    const int day = g_date_get_day(self->d);
    return day + month*100 + year*10000;
}

int Date_compare(const Date * d1, const Date * d2) {
    return g_date_compare(d1->d, d2->d);
}

bool Date_equal(const Date * d1, const Date * d2) {
    return g_date_compare(d1->d, d2->d) == 0;
}

bool Date_toString(const Date * self, char * buff, uint buffsize) {
    if (!buff || buffsize < sizeof("DDDD-DD-DD")) {
        return false;
    }

    int written = 0;
    
    if (self) {
        // "YYYY-MM-DD hh:mm" + null terminator = 17 bytes
        int year   = g_date_get_year(self->d);
        int month  = g_date_get_month(self->d);
        int day    = g_date_get_day(self->d);
        int week   = Date_getWeek(self);

        written = snprintf(buff, buffsize, 
                           "%04d-%02d-%02d (W=%d)",
                           year, month, day, week);
    } else {
    
        written = snprintf(buff, buffsize, "(null)");
    
    }
    
    return (written > 0 && (uint)written < buffsize);
}











typedef struct StringPool StringPool;
struct StringPool {
    GHashTable * strings;
    uint count;
};

StringPool * StringPool_new() {
    StringPool * self = malloc(sizeof(*self));
    self->strings = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);
    return self;
}

void StringPool_destroy(StringPool * self) {
    if (!self) return;
    g_hash_table_destroy(self->strings);
    free(self);
}

const char * StringPool_getInserted(const StringPool * const self, const char * value) {
    if (!self || !value) return NULL;
    if (!g_hash_table_contains(self->strings, value)) { 
        g_hash_table_add(self->strings, strdup(value));
    }
    return g_hash_table_lookup(self->strings, value);
}

const char * StringPool_getIfExists(const StringPool * const self, const char * value) {
    if (!self || !value) return NULL;
    return g_hash_table_lookup(self->strings, value);    
}








// Dynamic array

typedef struct Vector Vector;
struct Vector {
    const void ** arr;
    ulong load;
    ulong capacity;
    double growthFactor;
};

Vector * Vector_newExtended(unsigned long initialSize, double growthFactor) {
    if (growthFactor<1.0) return NULL;

    Vector * self = malloc(sizeof *self);
    self->load = 0;
    self->capacity = (initialSize > 0) ? initialSize : 1;
    self->arr = malloc(self->capacity * sizeof(void *));
    self->growthFactor = growthFactor;
    return self; 
}

Vector * Vector_new(unsigned long initialSize) {

    Vector * self = malloc(sizeof *self);
    self->load = 0;
    self->capacity = (initialSize > 0) ? initialSize : 1;
    self->arr = malloc(self->capacity * sizeof(void *));
    self->growthFactor = 1.5;
    return self; 
}

void Vector_destroy(Vector * self) {
    if (!self) return;
    if (self->arr) free(self->arr);
    free(self);
}

void Vector_pushBack(Vector *const self, const void *value) {
    if (!self) return;
    
    if (self->load >= self->capacity) {
        self->capacity = (ulong)(self->capacity * self->growthFactor);
        self->arr = realloc(self->arr, self->capacity * sizeof(void *));
    }
    
    self->arr[self->load++] = value;
}

void Vector_sort(Vector * const self, int (*compareFn)(const void *, const void *)) {
    if (!self) return;
    qsort(self->arr, self->load, sizeof *self->arr, compareFn);
}

ulong Vector_getLoad(const Vector * const self) {
    return self->load;
}

ulong Vector_getCapacity(const Vector * const self) {
    return self->capacity;
}









// struct FrequencyMap {
//     GHashTable * counts;  // Maps a pointer to a counter of times its been inserted
// };

// FrequencyMap * FrequencyMap_new() {
//     FrequencyMap * self = malloc(sizeof(FrequencyMap));
//     self->counts = g_hash_table_new(g_direct_hash, g_direct_equal);
//     return self;
// }

// void FrequencyMap_destroy(FrequencyMap * self) {
//     if (!self) return;
//     g_hash_table_destroy(self->counts);
//     free(self);
// }

// void FrequencyMap_addOccurrence(FrequencyMap * self, void * value) {
//     int count = GPOINTER_TO_INT(g_hash_table_lookup(self->counts, value));
//     g_hash_table_insert(self->counts, value, GINT_TO_POINTER(count+1));
// }

// void FrequencyMap_addInstance(FrequencyMap * self, FrequencyMap * other) {

//     GHashTableIter iter;
//     void * k = NULL;
//     void * v = NULL;
//     g_hash_table_iter_init(&iter, other->counts);
    
//     while (g_hash_table_iter_next(&iter, &k, &v)) {
    
//         int otherCount = GPOINTER_TO_INT(v);
//         int thisCount = GPOINTER_TO_INT(g_hash_table_lookup(self->counts, k));
//         g_hash_table_insert(self->counts, k, GINT_TO_POINTER(thisCount + otherCount));
    
//     }
// }

// void * FrequencyMap_getMostFrequent(FrequencyMap * self, int * out_frequency, int (*tieBreakFn)(const void *, const void *, void *)) {
//     if (!self) return NULL;

//     int countChosen = 0;
//     void * valueChosen = NULL;
    
//     GHashTableIter iter;
//     void * k;
//     void * v;
//     g_hash_table_iter_init(&iter, self->counts);
    
//     while (g_hash_table_iter_next(&iter, &k, &v)) {
//         const int count = GPOINTER_TO_INT(v);

//         if (!valueChosen || count>=countChosen) {
//             if (count>countChosen || tieBreakFn(k, valueChosen, NULL) < 0) { 
//                 valueChosen = k;
//             }    
//             countChosen = count;
//         } 

//         // if (count < countChosen) { 
//         //     continue;
        
//         // } else if (count > countChosen) {
//         //     countChosen = count;
//         //     valueChosen = k;
        
//         // } else if (count == countChosen && tieBreakFn) {
            
//         //     if (!valueChosen) {
//         //         // case of first value
//         //         valueChosen = k;
//         //     } else if (tieBreakFn(k, valueChosen, NULL) < 0) {
//         //         valueChosen = k;
//         //     }
//         // }
//     }

//     if (out_frequency) *out_frequency = countChosen;
//     return valueChosen;
// }

// void FrequencyMap_print(const FrequencyMap *self, void (*printFn)(void *)) {
//     GHashTableIter iter;
//     void * k;
//     void * v;
//     g_hash_table_iter_init(&iter, self->counts);
    
//     while (g_hash_table_iter_next(&iter, &k, &v)) {
//         printf("    Value: ");
//         if (printFn) { printFn(k); } else { printf("%p", k); }
//         printf(" (%d times)\n", GPOINTER_TO_INT(v));
//     }
// }

struct FrequencyMap {
    GHashTable * counts;
};

FrequencyMap * FrequencyMap_new(void) {
    FrequencyMap * self = malloc(sizeof(FrequencyMap));
    self->counts = g_hash_table_new(g_direct_hash, g_direct_equal);
    return self;
}

void FrequencyMap_destroy(FrequencyMap * self) {
    if (!self) return;
    g_hash_table_destroy(self->counts);
    free(self);
}

void FrequencyMap_addOccurrence(FrequencyMap * self, const void * value) {
    int count = GPOINTER_TO_INT(g_hash_table_lookup(self->counts, value));
    g_hash_table_insert(self->counts, value, GINT_TO_POINTER(count + 1));
}

void FrequencyMap_addOccurrenceArray(FrequencyMap * const self, const void * const * values, unsigned int N) {
    for (unsigned int i = 0; i < N; i++) {
        const void * const value = values[i];
        int count = 1 + GPOINTER_TO_INT(g_hash_table_lookup(self->counts, value));
        g_hash_table_insert(self->counts, value, GINT_TO_POINTER(count));
    }
}

void FrequencyMap_addInstance(FrequencyMap * self, const FrequencyMap * other) {
    GHashTableIter iter;
    void * k = NULL;
    void * v = NULL;
    g_hash_table_iter_init(&iter, (GHashTable *)other->counts);
    
    while (g_hash_table_iter_next(&iter, &k, &v)) {
        int otherCount = GPOINTER_TO_INT(v);
        int thisCount = GPOINTER_TO_INT(g_hash_table_lookup(self->counts, k));
        g_hash_table_insert(self->counts, k, GINT_TO_POINTER(thisCount + otherCount));
    }
}

const void * FrequencyMap_getMostFrequent(const FrequencyMap * self, int * out_frequency, 
                                         int (*tieBreakFn)(const void *, const void *, void *)) {
    if (!self) return NULL;

    int countChosen = 0;
    const void * valueChosen = NULL;
    
    GHashTableIter iter;
    const void * k;
    const void * v;
    g_hash_table_iter_init(&iter, (GHashTable *)self->counts);
    
    while (g_hash_table_iter_next(&iter, &k, &v)) {
        const int count = GPOINTER_TO_INT(v);

        if (!valueChosen || count > countChosen || (count == countChosen && tieBreakFn(k, valueChosen, NULL) < 0)) {
            valueChosen = k;
            countChosen = count;
        }
    }

    if (out_frequency) *out_frequency = countChosen;
    return valueChosen;
}

void FrequencyMap_print(const FrequencyMap *self, void (*printFn)(const void *)) {
    GHashTableIter iter;
    void * k;
    void * v;
    g_hash_table_iter_init(&iter, (GHashTable *)self->counts);
    
    while (g_hash_table_iter_next(&iter, &k, &v)) {
        printf("    Value: ");
        if (printFn) { printFn(k); } else { printf("%p", k); }
        printf(" (%d times)\n", GPOINTER_TO_INT(v));
    }
}
