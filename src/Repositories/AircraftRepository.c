#include "AircraftRepository.h"
#include "AircraftEntry.h"
#include "glib.h"
#include <stdio.h>
#include <unistd.h>


struct AircraftRepository {

    // identifier -> entry
    GHashTable * aircraftsMap;

    // model (str) -> model (allocated str)
    GHashTable * modelsSet;

    // manufacturer (str) -> manufacturer (allocated str)
    GHashTable * manufacturersSet;

    // manufacturer (allocated str) -> aircraftsSorted[]
    GHashTable * manufacturerAircraftsMap;

    // by most flights
    GPtrArray * aircraftsSorted;
};

AircraftRepository * AircraftRepository_new(unsigned int size) {
    AircraftRepository * self = malloc(sizeof(AircraftRepository));
    
    self->aircraftsMap             = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)AircraftEntry_destroy);
    self->modelsSet                = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, free);             
    self->manufacturersSet         = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, free);
    self->manufacturerAircraftsMap = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)g_ptr_array_unref);
    self->aircraftsSorted          = NULL;

    return self;
}

void AircraftRepository_destroy(AircraftRepository * self) {
    if (!self) return;
    
    g_hash_table_destroy(self->aircraftsMap);
    g_hash_table_destroy(self->manufacturerAircraftsMap);
    g_hash_table_destroy(self->modelsSet);
    g_hash_table_destroy(self->manufacturersSet);
    if (self->aircraftsSorted) g_ptr_array_unref(self->aircraftsSorted);
    free(self);
} 

bool AircraftRepository_insertAircraft(AircraftRepository * self, char * identifier, char * manufacturer, char * model, int year, int capacity) {

    // deduplicate manufacturer
    const char * sharedManufacturer = g_hash_table_lookup(self->manufacturersSet, manufacturer);
    if (!sharedManufacturer) {
        sharedManufacturer = strdup(manufacturer);
        g_hash_table_insert(self->manufacturersSet, manufacturer, sharedManufacturer);
        g_hash_table_insert(self->manufacturerAircraftsMap, sharedManufacturer, g_ptr_array_new());
    }
    
    // deduplicate model
    const char * sharedModel = g_hash_table_lookup(self->modelsSet, model);
    if (!sharedModel) {
        sharedModel = strdup(model);
        g_hash_table_insert(self->modelsSet, model, sharedModel);
    }

    // instantiate entry
    AircraftEntry * const aircraft = AircraftEntry_new(identifier, sharedManufacturer, sharedModel, year, capacity);

    // insert into identifier mapping
    g_hash_table_insert(self->aircraftsMap, AircraftEntry_getIdentifier(aircraft), aircraft);

    // insert into manufacturer aggregate mapping
    GPtrArray * manufacturerAircrafts = g_hash_table_lookup(self->manufacturerAircraftsMap, sharedManufacturer);
    g_ptr_array_add(manufacturerAircrafts, aircraft);

    return true;
}

void * AircraftRepository_getAircraft(const AircraftRepository * const self, const char * identifier) {
    return g_hash_table_lookup(self->aircraftsMap, identifier);
}

void AircraftRepository_printAll(AircraftRepository * self) {
    if (g_hash_table_size(self->manufacturerAircraftsMap) == 0) {
        puts("No aircraft in repository :(");
        return;
    }
    
    // Iterate through all manufacturers
    GHashTableIter iter;
    const char * manufacturer;
    GPtrArray * aircrafts;
    
    g_hash_table_iter_init(&iter, self->manufacturerAircraftsMap);
    
    while (g_hash_table_iter_next(&iter, (void**)&manufacturer, (void**)&aircrafts)) {
        printf("\nManufacturer: %s\n", manufacturer);
        printf("Number of aircrafts: %d\n", (int)aircrafts->len);
        printf("----------------------------------------\n");
        
        // Print all aircrafts for this manufacturer
        for (guint i = 0; i < aircrafts->len; i++) {
            AircraftEntry * aircraft = g_ptr_array_index(aircrafts, i);
            AircraftEntry_print(aircraft);
            puts("");
        }
    }
    
    printf("\nTotal manufacturers: %d\n", (int)g_hash_table_size(self->manufacturerAircraftsMap));
    printf("Total aircrafts: %d\n", (int)g_hash_table_size(self->aircraftsMap));
}

void AircraftRepository_preprocess(AircraftRepository * const self) {
    
    // sort all aircrafts by highest flight count
    self->aircraftsSorted = g_hash_table_get_values_as_ptr_array(self->aircraftsMap);
    g_ptr_array_sort(self->aircraftsSorted, AircraftEntry_compareHighestFlightCount);

    // and also each individual manufacturer aggregate
    GHashTableIter iter;
    void * k;
    void * v;
    g_hash_table_iter_init(&iter, self->manufacturerAircraftsMap);

    while (g_hash_table_iter_next(&iter, &k, &v)) {
        GPtrArray * manufacturerAircrafts = v;
        g_ptr_array_sort(manufacturerAircrafts, AircraftEntry_compareHighestFlightCount);
    }
}

const void ** AircraftRepository_mostFrequent(const AircraftRepository * const self, const char * const manufacturer, uint * const out_N) {    

    uint N = *out_N;
    const AircraftEntry ** result = NULL;

    if (manufacturer && strlen(manufacturer) != 0 ) { // filtered path: use manufacturer-specific aggregate
        
        GPtrArray * aircrafts = g_hash_table_lookup(self->manufacturerAircraftsMap, manufacturer);
        if (!aircrafts) { *out_N=0; return NULL; }

        N = MIN(N, aircrafts->len);
        result = malloc(N * sizeof(*result));
        
        for (uint i=0; i<N; i++) {
            result[i] = g_ptr_array_index(aircrafts, i);
        }

    } else { // unfiltered path: use global collector

        result = malloc(N * sizeof(*result));
        N = MIN(N, self->aircraftsSorted->len);
        for (uint i=0; i<N; i++) {
            result[i] = g_ptr_array_index(self->aircraftsSorted, i);
        }

    }

    *out_N = N;
    return (const void **)result;
}
