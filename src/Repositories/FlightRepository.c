#include "FlightRepository.h"
#include "AirportEntry.h"
#include "FlightEntry.h"
#include "Datatypes.h"
#include <glib.h>
#include <stdio.h>


static int _AirportEntry_compareLowestCode(const void * a, const void * b) {
    const char * codeA = AirportEntry_getCode((const AirportEntry *)a);
    const char * codeB = AirportEntry_getCode((const AirportEntry *)b);
    return memcmp(codeA, codeB, 3);
}

typedef struct {
    const void * origin;
    int frequency;
} OriginFrequency;

OriginFrequency * OriginFrequency_new(const void * const origin) {
    OriginFrequency * self = malloc(sizeof *self);
    self->origin = origin;
    self->frequency = 0;
    return self;
}

void OriginFrequency_destroy(OriginFrequency * self) {
    if (!self) return;
    free(self);
}

void OriginFrequency_addOccurrence(OriginFrequency * const self) {
    self->frequency++;
}

void OriginFrequency_addOccurrencesN(OriginFrequency * const self, int n) {
    self->frequency += n;
}

int OriginFrequency_getFrequency(const OriginFrequency * const self) {
    return self->frequency;
}

const void * OriginFrequency_getOrigin(const OriginFrequency * const self) {
    return self->origin;
}

int OriginFrequency_compareHighestFrequency(const void * self, const void * other, void * tieBreakFn) {
    const OriginFrequency * const s = self; 
    const OriginFrequency * const o = other;
    const int result = o->frequency - s->frequency;
    return (result != 0) ? result
                         : ((int (*)(const void *, const void *))tieBreakFn)(s->origin, o->origin);
}

void OriginFrequency_print(const OriginFrequency * const self, void(*printValueFn)(const void * const)) {
    if (!self || !printValueFn) return;
    printf("(originFrequency=%d) ", self->frequency);
    printValueFn(self->origin);
}

























typedef struct {
    int date;
    GHashTable * originFrequenciesMap;
    GPtrArray  * originFrequenciesSorted;
} DateOrigins;

DateOrigins * DateOrigins_new(int date) {
    DateOrigins * self = malloc(sizeof *self);
    self->date = date;
    self->originFrequenciesMap = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)OriginFrequency_destroy);
    self->originFrequenciesSorted = NULL;
    return self;
}

void DateOrigins_destroy(DateOrigins * self) {
    if (!self) return;
    g_hash_table_destroy(self->originFrequenciesMap);
    if (self->originFrequenciesSorted) g_ptr_array_unref(self->originFrequenciesSorted);
    free(self);
}

int DateOrigins_getDate(const DateOrigins * const self) {
    return self->date;
}

void DateOrigins_addOccurrence(DateOrigins * const self, const void * const origin) {
    OriginFrequency * originFrequency = g_hash_table_lookup(self->originFrequenciesMap, origin);

    if (!originFrequency) {
        originFrequency = OriginFrequency_new(origin);
        g_hash_table_insert(self->originFrequenciesMap, origin, originFrequency);
    }

    OriginFrequency_addOccurrence(originFrequency);
}

void DateOrigins_addOccurrencesN(DateOrigins * const self, const void * const origin, int n) {
    OriginFrequency * originFrequency = g_hash_table_lookup(self->originFrequenciesMap, origin);

    if (!originFrequency) {
        originFrequency = OriginFrequency_new(origin);
        g_hash_table_insert(self->originFrequenciesMap, origin, originFrequency);
    }

    OriginFrequency_addOccurrencesN(originFrequency, n);
}

int DateOrigins_getFrequency(const DateOrigins * const self, const void * const origin) {
    const OriginFrequency * const originFrequency = g_hash_table_lookup(self->originFrequenciesMap, origin);
    return (originFrequency) ? OriginFrequency_getFrequency(originFrequency) : 0;
}

const void * DateOrigins_mostFrequent(const DateOrigins * const self, int * const out_frequency) {
    if (!self->originFrequenciesSorted) {
        *out_frequency = 0;
        return NULL;
    } else {
        const OriginFrequency * const oFreq = g_ptr_array_index(self->originFrequenciesSorted, 0);
        *out_frequency = OriginFrequency_getFrequency(oFreq);
        return OriginFrequency_getOrigin(oFreq);
    }
}

int DateOrigins_compareAscendingDate(const void * self, const void * other) {
    const int s = ((const DateOrigins * const)self)->date;
    const int o = ((const DateOrigins * const)other)->date;
    return s-o;
}

// should pass int (*tiebreakFn)(const void *, const void *)
void DateOrigins_preprocess(DateOrigins * const self, void * valueTieBreakFn) {
    if (self->originFrequenciesSorted != NULL) return;

    GPtrArray * ptarr = g_hash_table_get_values_as_ptr_array(self->originFrequenciesMap);
    if (ptarr->len == 0) return;

    g_ptr_array_sort_values_with_data(ptarr, OriginFrequency_compareHighestFrequency, valueTieBreakFn);
    self->originFrequenciesSorted = ptarr;
}

void DateOrigins_addInstance(DateOrigins * const self, const DateOrigins * const other) {
    GPtrArray * const otherOriginFrequencies = other->originFrequenciesSorted;
    if (!otherOriginFrequencies) return;

    for (uint i=0; i<other->originFrequenciesSorted->len; i++) {
        const OriginFrequency * const oFreq = g_ptr_array_index(otherOriginFrequencies, i);
        DateOrigins_addOccurrencesN(self, OriginFrequency_getOrigin(oFreq), OriginFrequency_getFrequency(oFreq)); 
    }
}

void DateOrigins_print(const DateOrigins * const self, void(*printValueFn)(const void * const)) {
    if (!self || !printValueFn) return;
    
    printf("// DateOrigins %d: data found...\n", self->date);
    
    if (self->originFrequenciesSorted) {
        // print sorted by frequencies
        for (guint i = 0; i < self->originFrequenciesSorted->len; i++) {
            OriginFrequency * freq = g_ptr_array_index(self->originFrequenciesSorted, i);
            printf("  [%d] ", i);
            OriginFrequency_print(freq, printValueFn);
            puts("");
        }
    } else {
        // print unsorted from hash table
        GHashTableIter iter;
        gpointer key, value;
        
        printf("  (Unsorted)\n");
        g_hash_table_iter_init(&iter, self->originFrequenciesMap);
        while (g_hash_table_iter_next(&iter, &key, &value)) {
            OriginFrequency * freq = value;
            OriginFrequency_print(freq, printValueFn);
            puts("");
        }
    }

    printf("// DateOrigins %d: that's all, folks\n", self->date);
}






















struct FlightRepository {

    // id -> flightEntry
    GHashTable * flightsMap;
    
    // date -> DateOrigins
    GHashTable * dateOriginsMap;

    // by ascending date
    GPtrArray * dateOriginsSorted;
};



FlightRepository * FlightRepository_new(unsigned int size) {
    FlightRepository * self = malloc(sizeof(FlightRepository));
    if (!self) return NULL;
    self->flightsMap        = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)FlightEntry_destroy);
    self->dateOriginsMap    = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)DateOrigins_destroy);
    self->dateOriginsSorted = NULL;   
    return self;
}

void FlightRepository_destroy(FlightRepository * self) {
    if (!self) return;
    if (self->flightsMap) g_hash_table_destroy(self->flightsMap);
    if (self->dateOriginsMap) g_hash_table_destroy(self->dateOriginsMap);
    if (self->dateOriginsSorted) g_ptr_array_unref(self->dateOriginsSorted);
    free(self);
}

bool FlightRepository_insertFlight(FlightRepository * self,
                                   char * identifier,
                                   void * departure,
                                   void * actualDeparture,
                                   void * arrival,  
                                   void * actualArrival,
                                   FlightStatus status,
                                   void * origin,
                                   void * destination,
                                   void * aircraft,
                                   char * airline) {

    FlightEntry * entry = FlightEntry_new(identifier, departure, arrival,
                                          actualDeparture, actualArrival,
                                          status, origin, destination, aircraft, NULL);
    
    // map the identifier to the entry's location
    g_hash_table_insert(self->flightsMap, FlightEntry_getIdentifier(entry), entry);
    if (status == FLIGHT_STATUS_CANCELLED) return true;

    // logic of adding origin occurrence to flight's actual date
    {
        int actualDate = DateTime_getDatePack(actualDeparture);
        DateOrigins * dateOrigins = g_hash_table_lookup(self->dateOriginsMap, GINT_TO_POINTER(actualDate));
        
        if (!dateOrigins) {
            dateOrigins = DateOrigins_new(actualDate);
            g_hash_table_insert(self->dateOriginsMap, GINT_TO_POINTER(actualDate), dateOrigins);
        }
        
        DateOrigins_addOccurrence(dateOrigins, origin);
    }

    return true;
}

const void * FlightRepository_getFlight(FlightRepository * self, char * identifier) {
    return g_hash_table_lookup(self->flightsMap, identifier);
}

void FlightRepository_print(FlightRepository * self) {
    if (!self) return;
    puts("// FlightRepository: data found...");
    
    GHashTableIter iter;
    void * k;
    void * v;
    g_hash_table_iter_init(&iter, self->flightsMap);
    
    while (g_hash_table_iter_next(&iter, &k, &v)) {
        FlightEntry_print(v);
        puts("");
    }

    puts("// FlightRepository: that's all, folks");
}


void FlightRepository_preprocess(FlightRepository * const self) {
    if (self->dateOriginsSorted) return;
    GPtrArray * ptarr = g_hash_table_get_values_as_ptr_array(self->dateOriginsMap);
    g_ptr_array_sort_values(ptarr, DateOrigins_compareAscendingDate);
    g_ptr_array_foreach(ptarr, (GFunc)DateOrigins_preprocess, (void *)_AirportEntry_compareLowestCode);    
    self->dateOriginsSorted = ptarr;
}

const void * FlightRepository_mostFrequentOrigin(const FlightRepository * const self, int minDate, int maxDate, int * out_frequency) {
    if (!self || !self->dateOriginsSorted) return NULL;
    
    const GPtrArray * dateOrigins = self->dateOriginsSorted;
    const int N = dateOrigins->len;
    
    int first = -1;
    int l = 0, r = N - 1;
    
    while (l <= r) {
        int mid = l + (r - l) / 2;
        int currentDate = DateOrigins_getDate(g_ptr_array_index(dateOrigins, mid));
        
        if (currentDate >= minDate) {
            first = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    
    // no dates in range
    if (first == -1) {
        if (out_frequency) *out_frequency = 0;
        return NULL;
    }
    
    // aggregate frequencies from first to last valid date
    DateOrigins * aggregate = DateOrigins_new(0);
    
    for (int i = first; i < N; i++) {
        DateOrigins * current = g_ptr_array_index(dateOrigins, i);
        if (DateOrigins_getDate(current) > maxDate) break;
        DateOrigins_addInstance(aggregate, current);
    }
    
    // if no dates <= maxDate (shouldn't happen with proper data)
    if (g_hash_table_size(aggregate->originFrequenciesMap) == 0) {
        DateOrigins_destroy(aggregate);
        if (out_frequency) *out_frequency = 0;
        return NULL;
    }
    
    DateOrigins_preprocess(aggregate, (void*)_AirportEntry_compareLowestCode);
    const void * result = DateOrigins_mostFrequent(aggregate, out_frequency);
    
    DateOrigins_destroy(aggregate);
    return result;
}
