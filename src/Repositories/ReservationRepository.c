#include "ReservationRepository.h"
#include "Datatypes.h"
#include "FlightEntry.h"
#include "PassengerEntry.h"
#include "ReservationEntry.h"
#include <glib.h>
#include <stdio.h>
#include <stdlib.h>



typedef struct {
    const void * passenger;
    float value;
} PassengerExpenditure;

static PassengerExpenditure * PassengerExpenditure_new(const void * passenger) {
    PassengerExpenditure * self = malloc(sizeof *self);
    self->passenger = passenger;
    self->value = 0.0f;
    return self;
}

static int PassengerExpenditure_compareMostSpent(const void * self, const void * other) {
    const PassengerExpenditure * s = self, * o = other;
    const float result =  s->value - o->value;
    return (result != 0.0f) ? -result : PassengerEntry_getDocumentNumber(s->passenger) - PassengerEntry_getDocumentNumber(o->passenger);
}

static void PassengerExpenditure_addExpenditure(PassengerExpenditure * const self, const float value) {
    self->value += value;
}

static float PassengerExpenditure_getValue(const PassengerExpenditure * const self) {
    return self->value;
}

static const void * PassengerExpenditure_getPassenger(const PassengerExpenditure * const self) {
    return self->passenger;
}

static void PassengerExpenditure_print(const PassengerExpenditure * const self) {
    printf("[%s %s]->%f",
        PassengerEntry_getFirstName(self->passenger),
        PassengerEntry_getLastName(self->passenger),
        self->value
    );
}













typedef struct {

    // passenger -> passengerExpenditure
    GHashTable * expendituresMap;
    
    // by greatest expenditure (filled at preprocessing time)
    const PassengerEntry * majorSpendersSorted[10];
    uint                   majorSpendersSortedN;

    // key
    int week;

} WeekSpenders;


WeekSpenders * WeekSpenders_new(int week) {

    WeekSpenders * self = malloc(sizeof * self);
    self->week = week;
    self->expendituresMap = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, free);
    for (uint i=0; i<10; i++) self->majorSpendersSorted[i] = NULL;
    return self;
}


void WeekSpenders_destroy(WeekSpenders * self) {
    if (self) {
        g_hash_table_destroy(self->expendituresMap);
        free(self);
    }
}


int WeekSpenders_getWeek(const WeekSpenders * const self) {
    return self->week;
}


void WeekSpenders_addExpenditure(WeekSpenders * const self, const void * passenger, const float value) {
    PassengerExpenditure * expenditure = g_hash_table_lookup(self->expendituresMap, passenger);
    if (!expenditure) {
        expenditure = PassengerExpenditure_new(passenger);
        g_hash_table_insert(self->expendituresMap, passenger, expenditure);
    }
    
    PassengerExpenditure_addExpenditure(expenditure, value);
}

static int WeekSpenders_compareAscendingWeek(const void * self, const void * other) {
    const WeekSpenders * s = self;
    const WeekSpenders * o = other;
    return s->week - o->week;
}

void WeekSpenders_preprocess(WeekSpenders * const self) {

    GPtrArray * ptarr = g_hash_table_get_values_as_ptr_array(self->expendituresMap);
    g_ptr_array_sort_values(ptarr, PassengerExpenditure_compareMostSpent);
    
    self->majorSpendersSortedN = MIN(10, ptarr->len);
    
    for (uint i = 0; i < self->majorSpendersSortedN; i++) {
        const PassengerExpenditure * expenditure = ptarr->pdata[i];
        self->majorSpendersSorted[i] = PassengerExpenditure_getPassenger(expenditure);
    }
    
    g_ptr_array_free(ptarr, TRUE);
}

const void * const * WeekSpenders_getMajorSpenders(const WeekSpenders * const self, uint * const out_N) {
    *out_N = self->majorSpendersSortedN;
    return (const void * const *)self->majorSpendersSorted;
}


void WeekSpenders_print(const WeekSpenders * const self) {
    if (!self) return;    
    printf("// WeekSpenders %d: major passengers found...\n", self->week);

    for (uint i=0; i<self->majorSpendersSortedN; i++) {
        PassengerEntry_print(self->majorSpendersSorted[i]);
        printf(
            " (expenditure=%f)",
            PassengerExpenditure_getValue(
                g_hash_table_lookup(
                    self->expendituresMap,
                    self->majorSpendersSorted[i]
                )
            )    
        );
        printf("\n");
    }

    printf("// WeekSpenders %d: that's all, folks\n", self->week);
}





















struct ReservationRepository {

    // identifier -> entry
    GHashTable * reservationsMap;

    // week -> weekSpenders
    GHashTable * spendersMap;

    // Ascending order for binary range search
    const WeekSpenders ** weeksSorted;
    uint                  weeksSortedN;

    // Global result
    const void * mostFrequentMajorSpender;
    int          mostFrequentMajorSpenderCount;
};

ReservationRepository * ReservationRepository_new(unsigned int size) {
    ReservationRepository * self = malloc(sizeof(ReservationRepository));
    if (!self) return NULL;
    self->reservationsMap = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)ReservationEntry_destroy);
    
    // weekly expenditure analysis
    {
        self->spendersMap = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)WeekSpenders_destroy);
        self->weeksSorted = NULL;
        self->weeksSortedN = 0;
        self->mostFrequentMajorSpender = NULL;
        self->mostFrequentMajorSpenderCount = 0;
    }

    return self;
}

void ReservationRepository_destroy(ReservationRepository * self) {
    if (!self) return;
    if (self->reservationsMap)    g_hash_table_destroy(self->reservationsMap);
    
    if (self->spendersMap) g_hash_table_destroy(self->spendersMap);
    if (self->weeksSorted) free(self->weeksSorted);

    free(self);
}

bool ReservationRepository_insertReservation(ReservationRepository * const self, int identifier, const void * const flightA, const void * const flightB, const void * const passenger, float price) {
    
    ReservationEntry * entry = ReservationEntry_new(identifier, flightA, flightB, passenger, price);
    g_hash_table_insert(self->reservationsMap, GINT_TO_POINTER(identifier), entry);

    // weekly expenditure analysis
    int week = DateTime_getWeek(FlightEntry_getDeparture(flightA));
    
    WeekSpenders * weekPassengers = g_hash_table_lookup(self->spendersMap, GINT_TO_POINTER(week));

    if (!weekPassengers) {
        weekPassengers = WeekSpenders_new(week);
        g_hash_table_insert(self->spendersMap, GINT_TO_POINTER(week), weekPassengers);
    }

    WeekSpenders_addExpenditure(weekPassengers, passenger, price);

    return true;
}

const void * ReservationRepository_getReservation(const ReservationRepository * const self, int identifier) {
    return g_hash_table_lookup(self->reservationsMap, GINT_TO_POINTER(identifier));
}


static int _PassengerEntry_compareDocumentNumber(const void * a, const void * b, void * _) {
    const int dna = PassengerEntry_getDocumentNumber(a);
    const int dnb = PassengerEntry_getDocumentNumber(b);
    return (dna > dnb) - (dna < dnb); 
}



const void * ReservationRepository_mostFrequentMajorSpender(const ReservationRepository * const self, int minWeek, int maxWeek, int * out_frequency) {
    if (maxWeek-minWeek<0 || self->weeksSortedN < 1) return NULL;

    const WeekSpenders * const * const arr = self->weeksSorted;
    const int N = self->weeksSortedN;
    int first=-1, last=-1;
    int l, r;
    
    // find left bound: first idx where weeksSorted[idx] >= min
    l = 0, r = N-1;
    
    while (l <= r) {
        int mid = l + (r-l)/2;
        
        // is candidate, check earlier
        if (WeekSpenders_getWeek(arr[mid]) >= minWeek) {
            first = mid;  
            r     = mid-1;
        
        // too early, check later
        } else {
            l = mid+1;    
        }
    }

    FrequencyMap * freqMap = FrequencyMap_new(); 

    for (uint i=l; i<self->weeksSortedN && WeekSpenders_getWeek(arr[i])<=maxWeek; i++) {
        uint passengersN = 0;
        const void * const * const passengers = WeekSpenders_getMajorSpenders(arr[i], &passengersN);
        FrequencyMap_addOccurrenceArray(freqMap, passengers, passengersN);
    }

    const void * const result = FrequencyMap_getMostFrequent(freqMap, out_frequency, _PassengerEntry_compareDocumentNumber); 
    FrequencyMap_destroy(freqMap);

    return result;
}


const void * ReservationRepository_mostFrequentMajorSpenderGlobal(const ReservationRepository * const self, int * out_frequency) {
    *out_frequency = self->mostFrequentMajorSpenderCount;
    return self->mostFrequentMajorSpender;
}

void ReservationRepository_print(const ReservationRepository * const self) {
    
    printf(
        "// ReservationRepository: data found...\n"
        "Most frequent major spender: %s %s (count=%d)\n", 
        PassengerEntry_getFirstName(self->mostFrequentMajorSpender),
        PassengerEntry_getLastName(self->mostFrequentMajorSpender),
        self->mostFrequentMajorSpenderCount
    );

    for (uint i=0; i<self->weeksSortedN; i++) {
        WeekSpenders_print(self->weeksSorted[i]);
    }
    
    printf("// ReservationRepository: that's all, folks\n");
}



void ReservationRepository_preprocess(ReservationRepository * const self) {

    // 1. obtain and sort WeekSpenders instances by lowest week first
    // 2. preprocess each instance to calculate its major spenders
    // 3. add each instance's major spenders to the global frequency map
    // 4. find the all-time most frequent major spender

    FrequencyMap * freqMap = FrequencyMap_new();

    GPtrArray * ptarr = g_hash_table_get_values_as_ptr_array(self->spendersMap);
    g_ptr_array_sort_values(ptarr, WeekSpenders_compareAscendingWeek);
    self->weeksSortedN = ptarr->len;
    self->weeksSorted  = malloc(ptarr->len * sizeof *self->weeksSorted);

    for (uint i=0; i < ptarr->len; i++) {
        WeekSpenders * const week = g_ptr_array_index(ptarr, i);
        WeekSpenders_preprocess(week);
        self->weeksSorted[i] = week;

        uint topSpendersN = 0;
        const void * const * topSpenders = (const void * const *)WeekSpenders_getMajorSpenders(ptarr->pdata[i], &topSpendersN);
        if (topSpendersN>0) FrequencyMap_addOccurrenceArray(freqMap, topSpenders, topSpendersN);
    }

    self->mostFrequentMajorSpender = FrequencyMap_getMostFrequent(freqMap, &self->mostFrequentMajorSpenderCount, _PassengerEntry_compareDocumentNumber); 

    g_ptr_array_free(ptarr, TRUE);
    FrequencyMap_destroy(freqMap);
}
