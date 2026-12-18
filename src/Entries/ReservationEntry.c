#include "ReservationEntry.h"
#include <stdio.h>
#include <stdlib.h>

struct ReservationEntry {
    int    identifier;
};

ReservationEntry * ReservationEntry_new(int identifier, void * const flightA, void * const flightB, void * const passenger, float price) {
    ReservationEntry * self = malloc(sizeof(*self));
    self->identifier = identifier;
    return self;
}

void ReservationEntry_destroy(ReservationEntry * self) {
    if (!self) return;
    free(self);
} 

void ReservationEntry_print(const ReservationEntry * const self) {
    if (!self) return;
    
    printf("Reservation{"
        "id=\033[32m%d\033[0m"
        "}\n",
        self->identifier
    );    
}



