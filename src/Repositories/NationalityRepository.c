#include "NationalityRepository.h"
#include "AirportEntry.h"
#include "NationalityEntry.h"
#include <glib.h>
#include <stdio.h>





typedef struct {
    
    // destination -> count
    GHashTable * countsMap;
    
    const void * topDestination;
    int          topCount;

} NationalityDestinations; 

NationalityDestinations * NationalityDestinations_new() {
    NationalityDestinations * self = malloc(sizeof *self);
    self->countsMap         = g_hash_table_new(g_direct_hash, g_direct_equal);
    self->topDestination = NULL;
    self->topCount       = 0;
    return self;
}

void NationalityDestinations_destroy(NationalityDestinations * self) {
    if (self) {
        g_hash_table_destroy(self->countsMap);
        free(self);
    }
}

void NationalityDestinations_addDestination(NationalityDestinations * const self, const void * const destination) {
    const int count = 1 + GPOINTER_TO_INT(g_hash_table_lookup(self->countsMap, destination));
    g_hash_table_insert(self->countsMap, destination, GINT_TO_POINTER(count));


    if (!self->topDestination || count > self->topCount) {
        self->topDestination = destination;  
        self->topCount       = count;
    } else if (count == self->topCount && AirportEntry_compareLowestCode(&destination, &self->topDestination) < 0) {
        self->topDestination = destination;  
    }
}

const void * NationalityDestinations_getTopDestination(const NationalityDestinations * const self, int * const out_topCount) {
    *out_topCount = self->topCount;
    return self->topDestination;
}




















struct NationalityRepository {

    // name -> entry
    GHashTable * nationalitiesMap;

    // entry -> nationalityDestinations
    GHashTable * destinationsMap;

};




NationalityRepository * NationalityRepository_new() {
    NationalityRepository * self = malloc(sizeof *self);
    self->nationalitiesMap      = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)NationalityEntry_destroy);
    self->destinationsMap = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)NationalityDestinations_destroy);
    return self;
}

void NationalityRepository_destroy(NationalityRepository * self) {
    if (self) {
        g_hash_table_destroy(self->nationalitiesMap);
        g_hash_table_destroy(self->destinationsMap);
        free(self);
    }
}

const void * NationalityRepository_insertNationality(const NationalityRepository * const self, const char * const name) {
    
    NationalityEntry * entry = g_hash_table_lookup(self->nationalitiesMap, name); 

    if (!entry) {
        entry = NationalityEntry_new(name);
        g_hash_table_insert(self->nationalitiesMap, NationalityEntry_getName(entry), entry);
        g_hash_table_insert(self->destinationsMap, entry, NationalityDestinations_new());    
    }

    return (const void *)entry;
}

void NationalityRepository_addDestination(const NationalityRepository * const self, const void * const nationality, const void * const destination) {
    NationalityDestinations * d = g_hash_table_lookup(self->destinationsMap, nationality);
    NationalityDestinations_addDestination(d, destination);
}

const void * NationalityRepository_getNationality(const NationalityRepository * const self, const char * const name) {
    return g_hash_table_lookup(self->nationalitiesMap, name);
}

const void * NationalityRepository_getTopDestination(const NationalityRepository * const self, const void * const nationality, int * const out_count) {
    NationalityDestinations * d = g_hash_table_lookup(self->destinationsMap, nationality);
    if (!d) return NULL;
    return NationalityDestinations_getTopDestination(d, out_count);
}

void NationalityRepository_print(const NationalityRepository * const self) {
    GHashTableIter iter;
    gpointer key, value;
    
    g_hash_table_iter_init(&iter, self->nationalitiesMap);
    
    printf("// NationalityRepository: entries found...\n");
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        NationalityEntry * entry = (NationalityEntry *)value;
        
        int          topCount       = 0;
        const void * topDestination = NationalityRepository_getTopDestination(self, entry, &topCount);
        
        NationalityEntry_print(entry);
        
        if (topDestination) {
            printf(
                " - top destination: %s (count=%d)"
                "\n",
                AirportEntry_getCode(topDestination), topCount
            );
        }
    }
    printf("// NationalityRepository: that's all, folks\n");
}

void NationalityRepository_preprocess(const NationalityRepository * const self) {
    return;
}
