#include "AirlineRepository.h"
#include "AirlineEntry.h"
#include "glib.h"
#include <stdbool.h>
#include <stdio.h>

struct AirlineRepository {
    
    // name -> airlineEntry
    GHashTable * airlinesMap;

    // by highest avg delay
    AirlineEntry ** airlinesSorted;
    uint size;
};








AirlineRepository * AirlineRepository_new() {
    AirlineRepository * self = malloc(sizeof *self);
    self->airlinesMap    = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, NULL);
    self->airlinesSorted = NULL;
    self->size           = 0;
    return self;
}

void AirlineRepository_destroy(AirlineRepository * self) {
    if (!self) return;
    g_hash_table_destroy(self->airlinesMap);
    if (self->airlinesSorted) { 
        for (uint i=0; i < self->size; i++) {
            AirlineEntry_destroy(self->airlinesSorted[i]);
        }
        free(self->airlinesSorted);
    }    
    free(self);
}


void AirlineRepository_addDelay(AirlineRepository * const self, const char * name, int delay) {
    AirlineEntry * entry = g_hash_table_lookup(self->airlinesMap, name);
    
    if (!entry) {
        entry = AirlineEntry_new(name);
        g_hash_table_insert(self->airlinesMap, AirlineEntry_getName(entry), entry);    
    }
    
    if (delay > 0) { 
        AirlineEntry_addDelay(entry, delay);
    }    
}




const void * AirlineRepository_getAirline(const AirlineRepository * const self, const char * const name) {
    return g_hash_table_lookup(self->airlinesMap, name);
}





const void ** AirlineRepository_mostDelayed(const AirlineRepository * const self, unsigned int * const maxN) {
    if (!self->airlinesSorted || self->size == 0) {
        *maxN = 0; return NULL;
    }
    
    uint N = MIN(*maxN, self->size);
    *maxN = N;
    
    const AirlineEntry ** airlines = malloc(N * sizeof(*airlines));
    if (!airlines) return NULL;
    
    memcpy(airlines, self->airlinesSorted, N * sizeof(*airlines));    
    return (const void **)airlines;
}








void AirlineRepository_preprocess(AirlineRepository * const self) {

    // alternatively this could be a static function called by getNMostDelayed if !self->airlinesSorted.
    // i.e. only sort on the first time it's actually necessary.

    AirlineEntry ** airlines = malloc(g_hash_table_size(self->airlinesMap) * sizeof(AirlineEntry *));
    uint n = 0;

    GHashTableIter iter;
    void * k;
    void * v;
    g_hash_table_iter_init(&iter, self->airlinesMap);
    
    while (g_hash_table_iter_next(&iter, &k, &v)) {
        AirlineEntry_updateAvgDelay(v);
        airlines[n++] = (AirlineEntry *)v;
    }

    AirlineEntry_sorted(airlines, n);
    
    self->airlinesSorted = airlines;
    self->size = n;
}
