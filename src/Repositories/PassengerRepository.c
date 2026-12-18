#include "PassengerRepository.h"
#include "Datatypes.h"
#include "PassengerEntry.h"
#include <glib.h>
#include <stdio.h>

struct PassengerRepository {
    GHashTable * passengersMap;
};

PassengerRepository * PassengerRepository_new(unsigned int size) {
    
    PassengerRepository * self = malloc(sizeof(PassengerRepository));
    if (!self) return NULL;

    self->passengersMap = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)PassengerEntry_destroy);
    return self;
}

void PassengerRepository_destroy(PassengerRepository * self) {
    if (!self) return;
    if (self->passengersMap) g_hash_table_destroy(self->passengersMap);
    free(self);
    self = NULL;
}

bool PassengerRepository_insertPassenger(PassengerRepository * self, int documentNumber, const char * const firstName, const char * const lastName, void * dateOfBirth, const void * const nationality) {

    // Instantiate new entry
    PassengerEntry * entry = PassengerEntry_new(documentNumber, firstName, lastName, nationality, dateOfBirth);

    // Map the identifier to the entry
    g_hash_table_insert(self->passengersMap, GINT_TO_POINTER(documentNumber), entry);
    
    Date_destroy(dateOfBirth);

    return true;
}

const void * PassengerRepository_getPassenger(PassengerRepository * self, int documentNumber) {
    return g_hash_table_lookup(self->passengersMap, GINT_TO_POINTER(documentNumber)); 
}

void PassengerRepository_printAll(PassengerRepository * self){
    if (!self) return;    
}
