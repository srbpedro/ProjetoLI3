#include "AirportRepository.h"
#include "AirportEntry.h"
#include "Datatypes.h"
#include "glib.h"
#include <stdio.h>
#include <stdlib.h>

struct AirportRepository {

    // code -> airportEntry
    GHashTable * airportsMap;

    // cityStr -> cityStr (allocated)
    GHashTable * citiesSet;

    // countryStr -> countryStr (allocated)
    GHashTable * countriesSet;

    uint numEntries;
};

AirportRepository * AirportRepository_new(unsigned int size) {
    AirportRepository * self = malloc(sizeof(AirportRepository));
    if (!self) return NULL;

    self->airportsMap      = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)AirportEntry_destroy);
    self->countriesSet     = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);
    self->citiesSet        = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);
    self->numEntries       = 0;

    return self;
}

void AirportRepository_destroy(AirportRepository * self) {
    if (!self) return;
    
    // Hash tables will free all the code strings they own
    if (self->airportsMap)      g_hash_table_destroy(self->airportsMap);
    if (self->countriesSet)    g_hash_table_destroy(self->countriesSet);
    if (self->citiesSet)       g_hash_table_destroy(self->citiesSet);
    
    free(self);
}

bool AirportRepository_insertAirport(AirportRepository * self, char * code, char * name, char * city, char * country, AirportType type) {
    if (g_hash_table_contains(self->airportsMap, code))
        return false;
    
    // Deduplicate non-unique string values
    if (!g_hash_table_contains(self->citiesSet, city))       g_hash_table_add(self->citiesSet, strdup(city));
    if (!g_hash_table_contains(self->countriesSet, country)) g_hash_table_add(self->countriesSet, strdup(country));
    
    // Gather string values not freed by the entry itself 
    const char * sharedCity    = g_hash_table_lookup(self->citiesSet, city);
    const char * sharedCountry = g_hash_table_lookup(self->countriesSet, country);
    
    // Instantiate new entry.
    AirportEntry * entry = AirportEntry_new(code, name, sharedCity, sharedCountry, type);
    
    // Map id to entry.
    g_hash_table_insert(self->airportsMap, AirportEntry_getCode(entry), entry);
    
    return true;
}

const void * AirportRepository_getAirport(const AirportRepository * self, char * code) {
    return g_hash_table_lookup(self->airportsMap, code);
}

void AirportRepository_print(AirportRepository *self) {
    if (!self) return;
    
    puts("// AirportRepository: data found...");

    GHashTableIter iter;
    void * k;
    void * v;
    g_hash_table_iter_init(&iter, self->airportsMap);

    while(g_hash_table_iter_next(&iter,&k,&v)) {
        AirportEntry_print(v);
        puts("");
    }
    
    puts("// AirportRepository: that's all, folks");
}
